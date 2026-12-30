/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The SPU on the New 3DS's second application core (docs/port-plan.md task D3).
 *
 * The game runs its sound driver on its own core, through port/sdk/spu.c, which calls the psx_spu_*
 * functions here. The emulated SPU (port/spu/, built with PORT_SPU_WORKER so that its own names start
 * with spuw_) runs on a thread on core 2, which also hands what it mixes to NDSP (audio.c). Everything
 * that changes the SPU goes to it through a ring, in the game's order: register writes, the driver's
 * ticks, SPU RAM transfers. After each tick the audio thread publishes what the game can read back: the
 * envelope levels, the voices' loop addresses and the ended voices. So what the driver reads is up to a
 * tick older than on the PS1. A voice it has just keyed on reads as on until a readback includes the
 * key-on: the driver takes a voice whose envelope reads 0 for free.
 *
 * Adapted from ff9-3ds port/3ds/spu_client.c and port/include/spu7.h (https://github.com/maurizi/ff9-3ds,
 * commit c38de6b), GPL-3.0-or-later.
 */
#include <3ds.h>
#include <string.h>

#include "../../spu/psx_spu.h"
#include "../runtime.h"
#include "ctr.h"

#define RING 1024u /* commands */
#define VOICES 24

enum { WRITE = 1, /* arg: offset, value */
       ADVANCE,   /* value: ticks, as psx_spu_advance takes them */
       RAM_AT,    /* arg: the next transfer's SPU RAM address */
       RAM_IN,    /* arg: bytes, value: source */
       RAM_OUT,   /* arg: bytes, value: destination */
       RAM_CLEAR, /* arg: bytes */
       RESET };

typedef struct {
    u32 type_arg; /* type << 24 | arg */
    u32 value;
} Command;

typedef struct {
    u16 voice[VOICES][2]; /* registers 6 and 7 */
    u16 ended[2];
} Readback;

/* Single words that one side writes and the other reads: the two cores' caches are coherent, so only the
 * order matters, and __sync_synchronize keeps it. */
static struct {
    volatile u32 head;         /* the game's: commands written */
    volatile u32 tail;         /* the audio thread's: commands done */
    volatile u32 transfers;    /* the audio thread's: RAM transfers done */
    volatile u32 published;    /* the audio thread's: readbacks published, odd while it writes one */
    volatile u32 published_at; /* the audio thread's: commands done at the last readback */
    Readback readback;
    Command ring[RING];
} shared;

unsigned short spuw_regs[0x200]; /* the emulated SPU's registers; psx_spu_regs is the game's side's */
extern unsigned short psx_spu_regs[0x200];
void spuw_set_rendering(int enabled);
void spuw_reset(void);
uint16_t spuw_read(unsigned offset);
void spuw_write(unsigned offset, uint16_t value);
void spuw_advance(unsigned ticks);
void spuw_ram_copy(unsigned at, uint8_t *out, const uint8_t *in, unsigned size);

static Thread thread;
static LightEvent kicked;
static volatile int quit;
static u32 seen, keyed_on[VOICES];

/* --- the audio thread ------------------------------------------------------------------------------- */

static void publish(u32 done) {
    int i;
    shared.published++;
    __sync_synchronize();
    for (i = 0; i < VOICES; i++) {
        shared.readback.voice[i][0] = spuw_read(i * 16 + 12);
        shared.readback.voice[i][1] = spuw_read(i * 16 + 14);
    }
    shared.readback.ended[0] = spuw_read(0x19C);
    shared.readback.ended[1] = spuw_read(0x19E);
    shared.published_at = done;
    __sync_synchronize();
    shared.published++;
}

static void service(void) {
    static u32 ram_at;
    u32 tail = shared.tail;
    while (tail != shared.head) {
        Command c;
        u32 arg;
        __sync_synchronize();
        c = shared.ring[tail % RING];
        arg = c.type_arg & 0xFFFFFF;
        switch (c.type_arg >> 24) {
        case WRITE:
            spuw_write(arg, (uint16_t)c.value);
            break;
        case ADVANCE:
            if (!quit) { /* closing: the ring is emptied and nothing more mixed */
                u64 start = svcGetSystemTick();
                spuw_advance(c.value);
                ctr_audio_mixed(svcGetSystemTick() - start);
            }
            publish(tail + 1);
            break;
        case RAM_AT:
            ram_at = arg;
            break;
        case RAM_IN:
            spuw_ram_copy(ram_at, NULL, (const uint8_t *)c.value, arg);
            shared.transfers++;
            break;
        case RAM_OUT:
            spuw_ram_copy(ram_at, (uint8_t *)c.value, NULL, arg);
            shared.transfers++;
            break;
        case RAM_CLEAR:
            spuw_ram_copy(ram_at, NULL, NULL, arg);
            shared.transfers++;
            break;
        case RESET:
            spuw_reset();
            publish(tail + 1);
            break;
        }
        __sync_synchronize();
        shared.tail = ++tail;
    }
}

static void audio_main(void *arg) {
    ctr_watch_thread("sound");
    while (!quit) {
        LightEvent_WaitTimeout(&kicked, 2000000); /* 2 ms at most, so a missed kick only delays */
        ctr_rest_wait();
        ctr_rest_ran(CTR_RAN_SOUND);
        service();
    }
    service();
}

/* --- the game's side, under port/sdk/spu.c's lock --------------------------------------------------- */

void psx_spu_set_rendering(int enabled) {
    s32 prio = 0x30;
    spuw_set_rendering(enabled);
    if (!enabled || thread) {
        return;
    }
    LightEvent_Init(&kicked, RESET_ONESHOT);
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    if (ctr_is_new3ds()) {
        thread = threadCreate(audio_main, NULL, 32 * 1024, prio - 3, 2, false);
    }
    /* with no thread, service() runs in line from kick() */
    port_log("sound: the SPU runs on %s\n", thread ? "core 2" : "the game's core");
}

void Psyz_3dsThreadLeft(void); /* PSY-Z's private 3ds_platform.h */

void ctr_spu_stop(void) {
    if (!thread) {
        return;
    }
    quit = 1;
    ctr_rest_over();
    LightEvent_Signal(&kicked);
    /* A second at most: closing must not hang. A timeout is a positive result, which R_SUCCEEDED takes for success. */
    if (threadJoin(thread, 1000000000ULL) == 0) {
        threadFree(thread);
    } else {
        port_log("closing: the sound's thread doesn't stop\n");
        Psyz_3dsThreadLeft(); /* its stack is in the heap */
    }
    thread = NULL;
}

static void kick(void) {
    if (thread) {
        LightEvent_Signal(&kicked);
    } else if (!quit) {
        service();
    }
}

static void put(u32 type, u32 arg, u32 value) {
    u32 head = shared.head;
    Command *c = &shared.ring[head % RING];
    while (head - shared.tail >= RING && !quit) {
        kick();
        if (thread) {
            svcSleepThread(100000);
        }
    }
    c->type_arg = type << 24 | (arg & 0xFFFFFF);
    c->value = value;
    __sync_synchronize();
    shared.head = head + 1;
}

/* The audio thread's latest readback, into the registers the game reads. */
static void take_readback(void) {
    Readback r;
    u32 seq = shared.published, at, ended;
    int i;
    if (seq == seen || (seq & 1)) {
        return;
    }
    __sync_synchronize();
    r = shared.readback;
    at = shared.published_at;
    __sync_synchronize();
    if (shared.published != seq) {
        return; /* written meanwhile: next time */
    }
    seen = seq;
    ended = r.ended[0] | (u32)r.ended[1] << 16;
    for (i = 0; i < VOICES; i++) {
        if ((s32)(at - keyed_on[i]) < 0) {
            ended &= ~(1u << i);
            continue;
        }
        psx_spu_regs[i * 8 + 6] = r.voice[i][0];
        psx_spu_regs[i * 8 + 7] = r.voice[i][1];
    }
    psx_spu_regs[0x19C / 2] = (u16)ended;
    psx_spu_regs[0x19E / 2] = (u16)(ended >> 16);
}

void psx_spu_reset(void) {
    memset(psx_spu_regs, 0, sizeof psx_spu_regs);
    psx_spu_regs[0x1AA / 2] = 0xC000; /* as spu_core.c's reset leaves it */
    put(RESET, 0, 0);
    kick();
}

uint16_t psx_spu_read(unsigned offset) {
    if ((offset & 1) || offset >= sizeof psx_spu_regs) {
        return 0xFFFF;
    }
    take_readback();
    return psx_spu_regs[offset / 2];
}

void psx_spu_write(unsigned offset, uint16_t value) {
    if ((offset & 1) || offset >= sizeof psx_spu_regs || offset == 0x19C || offset == 0x19E || offset == 0x1AE) {
        return;
    }
    psx_spu_regs[offset / 2] = value;
    if (offset == 0x1AA) {
        psx_spu_regs[0x1AE / 2] = (psx_spu_regs[0x1AE / 2] & ~0x3F) | (value & 0x3F);
    }
    put(WRITE, offset, value);
    if (offset == 0x188 || offset == 0x18A) {
        u32 bits = offset == 0x188 ? value : (u32)value << 16;
        int i;
        for (i = 0; i < VOICES; i++) {
            if (bits >> i & 1) {
                keyed_on[i] = shared.head;
                psx_spu_regs[i * 8 + 6] = 1;
                psx_spu_regs[0x19C / 2 + (i >> 4)] &= (u16)~(1u << (i & 15));
            }
        }
    }
}

/* On PSY-Z's interrupt thread, from the driver's timer. */
void psx_spu_advance(unsigned ticks) {
    ctr_watch_thread("interrupt");
    ctr_rest_ran(CTR_RAN_DRIVER);
    put(ADVANCE, 0, ticks);
    kick();
}

/* A transfer in is copied here first, since the game may change its source as soon as SpuWrite returns; one
 * too large for that, and every transfer out, waits for the audio thread. */
void psx_spu_ram_copy(unsigned at, uint8_t *out, const uint8_t *in, unsigned size) {
    static u8 copies[128 * 1024] __attribute__((aligned(4)));
    static u32 used, issued;
    int copied = in && size <= sizeof copies;
    if (copied) {
        while (shared.transfers != issued && used + size > sizeof copies) {
            kick();
            svcSleepThread(50000);
        }
        if (shared.transfers == issued) {
            used = 0;
        }
        memcpy(copies + used, in, size);
        in = copies + used;
        used += (size + 3) & ~3u;
    }
    issued++;
    put(RAM_AT, at, 0);
    put(in ? RAM_IN : out ? RAM_OUT : RAM_CLEAR, size, (u32)(in ? in : out));
    kick();
    while (!copied && shared.transfers != issued && !quit) {
        svcSleepThread(50000);
    }
}
