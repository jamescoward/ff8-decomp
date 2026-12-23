/**
 * @file effect_121.c
 * @brief Blind
 */
#include "common.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "effect/effect_121.h"
#include "effect/effect_121_1A28.h"

/**
 * The list holds eight blocks, each a count followed by that many records.
 * These are the record sizes, in words, of the blocks that get skipped.
 */
#define FUNC_801A0708_REC0_WORDS 3
#define FUNC_801A0708_REC1_WORDS 3
#define FUNC_801A0708_REC2_WORDS 5
#define FUNC_801A0708_REC4_WORDS 5
#define FUNC_801A0708_REC5_WORDS 6
#define FUNC_801A0708_REC6_WORDS 7

#define FUNC_801A0020_FLAG_1 0x1
#define FUNC_801A0020_FLAG_2 0x2
#define FUNC_801A0020_FLAG_4 0x4
#define FUNC_801A0020_FLAG_8 0x8
#define FUNC_801A0020_FLAG_10 0x10
#define FUNC_801A0020_FLAG_20 0x20
#define FUNC_801A0020_FLAG_40 0x40
#define FUNC_801A0020_FLAG_80 0x80
#define FUNC_801A0020_GTE_FLAG_20000 0x20000
#define FUNC_801A0020_GTE_FLAG_40000 0x40000
#define FUNC_801A0020_SCREEN_WIDTH 320
#define FUNC_801A0020_SCREEN_HEIGHT 216

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A0020_rec;

// The packet has the shape of a POLY_FT4, but its colour and code and each texture word are
// written as one word, which the SDK's separate bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_801A0020_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801A0360_rec;

// The packet has the shape of a POLY_GT4, but each colour and texture word is written as one
// word, which the SDK's separate bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u32 unk30;
} func_801A0360_packet;

static s32 func_801A0020(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
static s32 func_801A0360(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A1DE8(arg0);
}

static s32 func_801A0020(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_801A0020_rec *rec;
    func_801A0020_packet *p;
    func_801A0020_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_801A0020_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_801A0020_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = rec->unk0;
        p->unkC = rec->unkC;
        p->unk14 = rec->unk10;
        uv = rec->unk14;
        p->unk1C = uv;
        p->unk24 = uv >> 16;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801A0020_GTE_FLAG_20000 | FUNC_801A0020_GTE_FLAG_40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 > FUNC_801A0020_SCREEN_WIDTH) {
                clip = FUNC_801A0020_FLAG_1;
            }
            if (p->unk10 > FUNC_801A0020_SCREEN_WIDTH) {
                clip |= FUNC_801A0020_FLAG_2;
            }
            if (p->unk18 > FUNC_801A0020_SCREEN_WIDTH) {
                clip |= FUNC_801A0020_FLAG_4;
            }
            if (p->unkA > FUNC_801A0020_SCREEN_HEIGHT) {
                clip |= FUNC_801A0020_FLAG_10;
            }
            if (p->unk12 > FUNC_801A0020_SCREEN_HEIGHT) {
                clip |= FUNC_801A0020_FLAG_20;
            }
            if (p->unk1A > FUNC_801A0020_SCREEN_HEIGHT) {
                clip |= FUNC_801A0020_FLAG_40;
            }
            gte_stsxy(&p->unk20);
            gte_avsz4();
            if (p->unk20 > FUNC_801A0020_SCREEN_WIDTH) {
                clip |= FUNC_801A0020_FLAG_8;
            }
            if (p->unk22 > FUNC_801A0020_SCREEN_HEIGHT) {
                clip |= FUNC_801A0020_FLAG_80;
            }
            if ((clip & (FUNC_801A0020_FLAG_1 | FUNC_801A0020_FLAG_2 | FUNC_801A0020_FLAG_4 | FUNC_801A0020_FLAG_8)) !=
                    (FUNC_801A0020_FLAG_1 | FUNC_801A0020_FLAG_2 | FUNC_801A0020_FLAG_4 | FUNC_801A0020_FLAG_8) &&
                (clip & (FUNC_801A0020_FLAG_10 | FUNC_801A0020_FLAG_20 | FUNC_801A0020_FLAG_40 | FUNC_801A0020_FLAG_80)) !=
                    (FUNC_801A0020_FLAG_10 | FUNC_801A0020_FLAG_20 | FUNC_801A0020_FLAG_40 | FUNC_801A0020_FLAG_80)) {
                gte_stotz(&arg0->unk2C);
                if (arg0->depth != 0) {
                    gte_ldfcb(arg0->unk08.bytes.bgR, arg0->unk08.bytes.bgG, arg0->unk08.bytes.bgB);
                    gte_ldrgb(&p->unk4);
                    gte_lddp(arg0->depth);
                    gte_dpcs();
                    gte_strgb(&p->unk4);
                }
                poly = p;
                p++;
                tpage = (DR_TPAGE *)p;
                p = (func_801A0020_packet *)(tpage + 1);
                ot = &arg1[arg0->unk2C >> arg2];
                setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                addPrim(ot, tpage);
                addPrim(ot, poly);
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

static s32 func_801A0360(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_801A0360_rec *rec;
    func_801A0360_packet *p;
    func_801A0360_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_801A0360_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_801A0360_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 12);
        p->unk4 = rec->unk0;
        p->unkC = rec->unkC;
        p->unk18 = rec->unk10;
        uv = rec->unk14;
        p->unk24 = uv;
        p->unk30 = uv >> 16;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801A0020_GTE_FLAG_20000 | FUNC_801A0020_GTE_FLAG_40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 > FUNC_801A0020_SCREEN_WIDTH) {
                clip = FUNC_801A0020_FLAG_1;
            }
            if (p->unk14 > FUNC_801A0020_SCREEN_WIDTH) {
                clip |= FUNC_801A0020_FLAG_2;
            }
            if (p->unk20 > FUNC_801A0020_SCREEN_WIDTH) {
                clip |= FUNC_801A0020_FLAG_4;
            }
            if (p->unkA > FUNC_801A0020_SCREEN_HEIGHT) {
                clip |= FUNC_801A0020_FLAG_10;
            }
            if (p->unk16 > FUNC_801A0020_SCREEN_HEIGHT) {
                clip |= FUNC_801A0020_FLAG_20;
            }
            if (p->unk22 > FUNC_801A0020_SCREEN_HEIGHT) {
                clip |= FUNC_801A0020_FLAG_40;
            }
            gte_stsxy(&p->unk2C);
            gte_avsz4();
            if (p->unk2C > FUNC_801A0020_SCREEN_WIDTH) {
                clip |= FUNC_801A0020_FLAG_8;
            }
            if (p->unk2E > FUNC_801A0020_SCREEN_HEIGHT) {
                clip |= FUNC_801A0020_FLAG_80;
            }
            if ((clip & (FUNC_801A0020_FLAG_1 | FUNC_801A0020_FLAG_2 | FUNC_801A0020_FLAG_4 | FUNC_801A0020_FLAG_8)) !=
                    (FUNC_801A0020_FLAG_1 | FUNC_801A0020_FLAG_2 | FUNC_801A0020_FLAG_4 | FUNC_801A0020_FLAG_8) &&
                (clip & (FUNC_801A0020_FLAG_10 | FUNC_801A0020_FLAG_20 | FUNC_801A0020_FLAG_40 | FUNC_801A0020_FLAG_80)) !=
                    (FUNC_801A0020_FLAG_10 | FUNC_801A0020_FLAG_20 | FUNC_801A0020_FLAG_40 | FUNC_801A0020_FLAG_80)) {
                gte_stotz(&arg0->unk2C);
                if (arg0->depth != 0) {
                    gte_ldfcb(arg0->unk08.bytes.bgR, arg0->unk08.bytes.bgG, arg0->unk08.bytes.bgB);
                    gte_ldrgb3(&rec->unk18, &rec->unk1C, &rec->unk20);
                    gte_lddp(arg0->depth);
                    gte_dpct();
                    gte_strgb3(&p->unk10, &p->unk1C, &p->unk28);
                    gte_ldrgb(&p->unk4);
                    gte_dpcs();
                    gte_strgb(&p->unk4);
                } else {
                    p->unk10 = rec->unk18;
                    p->unk1C = rec->unk1C;
                    p->unk28 = rec->unk20;
                }
                poly = p;
                p++;
                tpage = (DR_TPAGE *)p;
                p = (func_801A0360_packet *)(tpage + 1);
                ot = &arg1[arg0->unk2C >> arg2];
                setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                addPrim(ot, tpage);
                addPrim(ot, poly);
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

s32 func_801A0708(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    arg0->unk20 = (s32 *)((u8 *)arg0->dispatch + *arg0->dispatch);
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC0_WORDS + 1;
    }
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC1_WORDS + 1;
    }
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC2_WORDS + 1;
    }
    arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC4_WORDS + 1;
    }
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC5_WORDS + 1;
    }
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC6_WORDS + 1;
    }
    return func_801A0360(arg0, arg1, arg2, arg3);
}
