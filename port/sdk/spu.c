/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The SPU (docs/port-plan.md task D3): the registers as the game and PSY-Z's libspu reach them, in
 * front of the emulated SPU in port/spu/. It defines PSY-Z's Psyz_Spu* functions (psyz/spu.h), so the
 * link leaves PSY-Z's own software SPU out: that one has no noise, pitch modulation, volume sweeps or
 * SPU interrupt, and takes a voice's envelope settings only when its note starts.
 *
 * The game's sound driver stores to the registers through plain pointers (port_hw_addr gives it
 * places in game_regs), so nothing here runs at a store. Each register is looked at again when the
 * game next asks for its address, before any libspu call that touches the SPU, and at the end of each
 * tick of the driver's timer, and what was stored then goes on to the SPU. The SPU then makes the
 * tick's worth of sound, so everything the driver does in a tick takes effect at its start.
 */
#include <kernel.h>
#include <libapi.h>
#include <psyz/spu.h>

#include "../runtime/runtime.h"
#include "../spu/psx_spu.h"

/* PSY-Z's locks (psyz/src/psyz/os.h): its interrupt thread runs the driver's timer. */
void *Psyz_OsLockCreate(void);
void Psyz_OsLock(void *lock);
void Psyz_OsUnlock(void *lock);

#define SPU_REGS 0x100u
#define VOICE_REGS (24u * 8u)
#define KEY_ON (0x188u / 2)
#define KEY_OFF (0x18Cu / 2)
#define REV_WORK_ADDR (0x1A2u / 2)
#define TRANS_ADDR (0x1A6u / 2)
#define TRANS_FIFO (0x1A8u / 2)
#define SPUSTAT (0x1AEu / 2)

/* The driver's timer: root counter 2, which counts the system clock over 8, up to this (sndSpuInit in
 * src/snd_dma.c). That is 240 times a second, and 183.75 samples. */
#define DRIVER_TICK 0x44E8u

/* The emulated SPU's registers and RAM (port/spu/spu_core.c) */
unsigned short psx_spu_regs[0x200];
static unsigned char spu_ram[PSYZ_SPU_RAM_SIZE] __attribute__((aligned(16)));
unsigned char *psx_spu_ram = spu_ram;

static uint16_t game_regs[0x200], sent[SPU_REGS];
static unsigned int transfer_addr;
static void *lock;

/* What a register holds in game_regs until the game stores to it, for those whose every store counts,
 * the same value again included: a voice's volumes, pitch and addresses, which the driver never reads
 * and never sets to 0xFFFF, and the key registers. The others are compared with what was last sent. */
static int unwritten(unsigned int reg) {
    if (reg < VOICE_REGS && (reg & 7) != 4 && (reg & 7) != 5) {
        return 0xFFFF;
    }
    if (reg >= KEY_ON && reg < KEY_OFF + 2) {
        return 0;
    }
    return -1;
}

static void send_reg(unsigned int reg) {
    int idle = unwritten(reg);
    uint16_t value;
    if (idle >= 0) {
        /* the other thread may store here meanwhile: that store waits for the next look */
        value = __atomic_exchange_n(&game_regs[reg], (uint16_t)idle, __ATOMIC_SEQ_CST);
        if (value == idle) {
            return;
        }
    } else {
        value = __atomic_load_n(&game_regs[reg], __ATOMIC_SEQ_CST);
        if (value == sent[reg]) {
            return;
        }
        sent[reg] = value;
    }
    psx_spu_write(reg * 2, value);
}

/* Key-offs first and key-ons last, as the driver does them in a tick. */
static void send_all(void) {
    unsigned int i;
    send_reg(KEY_OFF);
    send_reg(KEY_OFF + 1);
    for (i = 0; i < SPU_REGS; i++) {
        if (i != KEY_ON && i != KEY_ON + 1) {
            send_reg(i);
        }
    }
    send_reg(KEY_ON);
    send_reg(KEY_ON + 1);
}

void *port_spu_reg(unsigned int offset) {
    unsigned int reg = (offset & 0x3FF) / 2, i;
    if (reg < SPU_REGS) {
        /* a voice's first register is where the driver writes several from */
        unsigned int count = reg < VOICE_REGS && (reg & 7) == 0 ? 8 : 1;
        Psyz_OsLock(lock);
        if (reg == KEY_OFF) {
            /* a second step of the driver in the same tick: what the first one keyed on comes before it */
            send_all();
        }
        for (i = 0; i < count; i++) {
            send_reg(reg + i);
        }
        Psyz_OsUnlock(lock);
    }
    return &game_regs[reg];
}

/* --- PSY-Z's SPU (psyz/spu.h) -------------------------------------------------------------------- */

void Psyz_SpuInit(void) {
}

void Psyz_SpuReset(int hot) {
    unsigned int i;
    Psyz_OsLock(lock);
    if (!hot) {
        psx_spu_ram_copy(0, NULL, NULL, sizeof spu_ram);
    }
    psx_spu_reset();
    for (i = 0; i < SPU_REGS; i++) {
        int idle = unwritten(i);
        sent[i] = psx_spu_regs[i];
        game_regs[i] = idle >= 0 ? (uint16_t)idle : sent[i];
    }
    Psyz_OsUnlock(lock);
}

void Psyz_SpuMemRead(unsigned int offset, void *dst, unsigned int size) {
    Psyz_OsLock(lock);
    psx_spu_ram_copy(offset, dst, NULL, size);
    Psyz_OsUnlock(lock);
}

void Psyz_SpuMemWrite(unsigned int offset, const void *src, unsigned int size) {
    Psyz_OsLock(lock);
    send_all();
    psx_spu_ram_copy(offset, NULL, src, size);
    Psyz_OsUnlock(lock);
}

void Psyz_SpuSetTransferAddr(unsigned int addr) {
    transfer_addr = addr & (PSYZ_SPU_RAM_SIZE - 1);
}

unsigned int Psyz_SpuGetTransferAddr(void) {
    return transfer_addr;
}

void Psyz_SpuFifoWriteBulk(const unsigned char *src, unsigned int size) {
    Psyz_SpuMemWrite(transfer_addr, src, size);
    Psyz_SpuSetTransferAddr(transfer_addr + size);
}

void Psyz_SpuFifoWrite(unsigned short word) {
    Psyz_SpuFifoWriteBulk((const unsigned char *)&word, sizeof word);
}

unsigned char *Psyz_SpuGetRam(void) {
    return spu_ram;
}

void Psyz_SpuWrite(unsigned int offset, unsigned short value) {
    unsigned int reg = offset / 2;
    if (reg >= SPU_REGS || reg == SPUSTAT) {
        return;
    }
    if (reg == TRANS_FIFO) {
        Psyz_SpuFifoWrite(value);
        return;
    }
    if (reg == TRANS_ADDR) {
        Psyz_SpuSetTransferAddr((unsigned int)value << 3);
        return;
    }
    Psyz_OsLock(lock);
    send_all();
    if (unwritten(reg) < 0) {
        game_regs[reg] = sent[reg] = value;
    }
    psx_spu_write(offset, value);
    Psyz_OsUnlock(lock);
}

unsigned short Psyz_SpuRead(unsigned int offset) {
    unsigned short value;
    if (offset / 2 == TRANS_ADDR) {
        return (unsigned short)(transfer_addr >> 3);
    }
    Psyz_OsLock(lock);
    send_all();
    value = psx_spu_read(offset);
    Psyz_OsUnlock(lock);
    return value;
}

/* PSY-Z's own audio output, which its libcd opens for CD audio, asks for samples here. The program
 * has its own (port_spu_output), and CD audio isn't mixed in yet. */
void Psyz_SpuPullSamples(short *out, int frames) {
    port_zero(out, (size_t)frames * 2 * sizeof *out);
}

/* --- the SPU interrupt ----------------------------------------------------------------------------- */

/* PSY-Z's: run fn on its interrupt thread, and libspu's interrupt callback (SpuSetIRQCallback) */
void Psyz_KernelPost(void (*fn)(void));
extern void (*volatile _spu_IRQCallback)();

static void on_spu_irq(void) {
    void (*callback)() = _spu_IRQCallback;
    if (callback) {
        callback();
    }
}

/* From the middle of psx_spu_advance, on the 3DS on the audio thread: the game's callback writes the
 * registers itself, so it runs once this is over. The game refills half of a sound stream's ring in it,
 * and has the other half's time for that. */
void port_spu_irq(void) {
    Psyz_KernelPost(on_spu_irq);
}

/* --- the driver's timer --------------------------------------------------------------------------- */

static long on_driver_tick(void) {
    Psyz_OsLock(lock);
    send_all();
    psx_spu_advance(DRIVER_TICK);
    Psyz_OsUnlock(lock);
    return 0;
}

/* The event goes in the kernel's last slot: the game keeps the ids its own events get, and the SPU advances
 * after the driver has run, whose event is in an earlier slot. */
static long open_last_event(long (*handler)(void)) {
    long events[64], last;
    int n = 0;
    while (n < 64 && (events[n] = OpenEvent(RCntCNT2, EvSpINT, EvMdINTR, handler)) != -1) {
        n++;
    }
    if (n == 0) {
        return -1;
    }
    last = events[--n];
    while (n > 0) {
        CloseEvent(events[--n]);
    }
    return last;
}

void port_spu_start(void) {
    long event;
    lock = Psyz_OsLockCreate();
    psx_spu_set_rendering(1);
    Psyz_SpuReset(0);
    event = open_last_event(on_driver_tick);
    if (!lock || event == -1) {
        port_fatal("can't start the SPU");
    }
    EnableEvent(event);
}
