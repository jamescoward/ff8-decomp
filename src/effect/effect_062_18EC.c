/**
 * @file effect_062_18EC.c
 * @brief Devour
 */
#include "common.h"
#include "character.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_062_18EC.h"
#include "battle/bc_object9.h"
#include "effect/lib/common.h"
#include "effect/lib/pose.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "snd_init.h"

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

void func_801A2C40(EffectEntity *entity);

static void func_801A2C24(EffectEntity *entity);

static void func_801A2C10(EffectEntity *entity);

static void func_801A2BFC(EffectEntity *entity);

static void func_801A2BD4(EffectEntity *entity);

static void func_801A2BC0(EffectEntity *entity);

static void func_801A2B60(EffectEntity *entity);

static void func_801A2B08(EffectEntity *entity);

static void func_801A2AE0(EffectEntity *entity);

static void func_801A2ACC(EffectEntity *entity);

static void func_801A2AB8(EffectEntity *entity);

void func_801A29F4(EffectEntity *entity);

static void func_801A296C(EffectEntity *entity);

static void func_801A2938(EffectEntity *entity);

static void func_801A28E8(EffectEntity *entity);

void func_801A23A8(EffectEntity *arg0);

static void func_801A22C8(EffectEntity *entity);

static void func_801A225C(EffectEntity *entity);

void func_801A2230(EffectEntity *arg0);

static void func_801A215C(EffectEntity *entity);

void func_801A2108(EffectEntity *entity);

void func_801A2834(EffectEntity *entity);

static void func_801A2784(EffectEntity *entity);

static void func_801A26F8(EffectEntity *entity);

static void func_801A262C(EffectEntity *entity);

void func_801A2054(EffectEntity *entity);

static void func_801A1FD8(EffectEntity *entity);

void func_801A1F74(EffectEntity *entity);

void func_801A1F44(EffectEntity *entity);

static void func_801A1E50(EffectEntity *entity);

static void func_801A1D90(EffectEntity *entity);

void func_801A2574(EffectEntity *entity);

static void func_801A2510(EffectEntity *entity);

void func_801A24E4(EffectEntity *entity);

static void func_801A2494(EffectEntity *entity);

void func_801A2468(EffectEntity *entity);

s32 func_801A283C(EffectEntity *entity);

s32 func_801A29FC(EffectEntity *entity);

void func_801A1A68(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

void func_801A1BDC(s16 arg0, s16 arg1);

// EffectEntity has a BattleSpriteAnim pointer at 0x4C, while this script uses 0x4C as a halfword.
typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ EffectAnimSet *animSet;
    /** 0x10 */ u8 pad010[0x24 - 0x10];
    /** 0x24 */ s16 unk024;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 unk028;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad02A[0x2D - 0x2A];
    /** 0x2D */ u8 unk02D;
    /** 0x2E */ u8 pad02E[0x30 - 0x2E];
    /** 0x30 */ s32 unk030[D_800EF2D0_COUNT];
    /** 0x4C */ s16 unk04C;
    /** 0x4E */ s16 unk04E;
} func_801A2230_arg0;

extern u8 *D_801A4020[9];
extern u8 D_801C4C14[];
extern u8 D_801C9434[];
extern u8 D_801DA454[];
extern u8 D_801EB474[];

#ifdef NON_MATCHING
void func_801A18EC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, s16 arg10, s16 arg11) {
    POLY_FT4 *prim = (POLY_FT4 *)g_effectPrimCursor;

    setPolyFT4(prim);
    if (arg11 == 1) {
        setSemiTrans(prim, 1);
    }
    setTPage(prim, 1, 1, arg2, arg3);
    setClut(prim, arg8, arg9);
    prim->u0 = prim->u2 = arg6;
    if (arg6 + arg4 >= 256) {
        prim->u1 = prim->u3 = 255;
    } else {
        prim->u1 = prim->u3 = arg6 + arg4;
    }
    prim->v0 = prim->v1 = arg7;
    if (arg7 + arg5 >= 256) {
        prim->v2 = prim->v3 = 255;
    } else {
        prim->v2 = prim->v3 = arg7 + arg5;
    }
    prim->x1 = prim->x3 = arg0 + arg4;
    prim->y2 = prim->y3 = arg1 + arg5;
    prim->y0 = prim->y1 = arg1;
    prim->x0 = prim->x2 = arg0;
    prim->r0 = prim->g0 = prim->b0 = arg10;
    AddPrim(D_800FA5E8->frontOT, prim++);
    g_effectPrimCursor = (u8 *)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_062/nonmatchings/effect_062_18EC", func_801A18EC);
#endif

void func_801A1A68(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    CVECTOR colour = D_800E3D10;

    if (arg1 == 0) {
        arg0->unk028.cv = D_800E3D10;
        arg0->unk028.cv.cd = 0;
        arg0->unk7 = 0;
        return;
    }
    switch (arg2) {
    case 0:
        break;
    case 3:
        arg0->unk028.cv.cd = 2;
        arg0->unk7 = 255 - (arg1 * 255) / 4096;
        arg0->unk7 = arg0->unk7 / 4;
        break;
    case 1:
        arg0->unk028.cv.cd = 2;
        colour.r >>= 1;
        colour.g >>= 1;
        colour.b >>= 1;
        break;
    case 2:
        arg0->unk028.cv.cd = 2;
        break;
    }
    arg0->unk028.cv.r = colour.r - (colour.r * arg1) / 4096;
    arg0->unk028.cv.g = colour.g - (colour.g * arg1) / 4096;
    arg0->unk028.cv.b = colour.b - (colour.b * arg1) / 4096;
}

void func_801A1BDC(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801A1A68(slot, arg0, arg1);
        }
    }
}

void func_801A1C60(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801A1A68(slot, arg0, arg1);
        }
    }
}

void func_801A1CF8(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801A1A68(slot, arg0, arg1);
        }
    }
}

static void func_801A1D90(EffectEntity *entity) {
    func_801A18EC(0, 0, 384, 256, 128, 216, 0, 0, 320, 240, entity->unk050, 0);
    func_801A18EC(128, 0, 448, 256, 192, 216, 0, 0, 320, 240, entity->unk050, 0);
}

static void func_801A1E50(EffectEntity *entity) {
    s16 x = entity->pos.vx;

    x += 96;
    func_801A18EC(x, 16, 384, 256, 256, 40, 0, 216, 320, 241, entity->unk050, 1);
    func_801A18EC(x + 256, 16, 512, 256, 192, 40, 0, 216, 320, 241, entity->unk050, 1);
}

void func_801A1F44(EffectEntity *entity) {
    if (entity->unk024 >= 15) {
        entity->pos.vx = 0;
        entity->unk050 = 0x80;
        entity->pc++;
    }
}

void func_801A1F74(EffectEntity *entity) {
    entity->pos.vx -= 4;
    func_801A1E50(entity);
    func_801A1D90(entity);
    if (entity->unk024 >= 75) {
        entity->pc++;
    }
}

static void func_801A1FD8(EffectEntity *entity) {
    entity->unk050 -= 16;
    if (entity->unk050 <= 0) {
        entity->unk050 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        return;
    }
    entity->pos.vx -= 4;
    func_801A1E50(entity);
    func_801A1D90(entity);
}

void func_801A2054(EffectEntity *entity) {
}

static s32 func_801A205C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A1F44, func_801A1F74, func_801A1FD8,
                                  func_801A2054 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A2108(EffectEntity *entity) {
    func_801A2230_arg0 *view = (func_801A2230_arg0 *)entity;
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    if (entity->unk024 >= 18) {
        for (i = 0; i < D_800EF2D0_COUNT; slot++, i++) {
            view->unk030[i] = slot->flags;
        }
        entity->pc++;
    }
}

static void func_801A215C(EffectEntity *entity) {
    func_801A2230_arg0 *view = (func_801A2230_arg0 *)entity;
    BattleTint *tint = D_800EF738;
    s32 i;

    view->unk04C = 0x1000;
    for (i = 0; i < 4; tint++, i++) {
        tint->r = tint->g = tint->b = 0;
        tint->level = view->unk04C;
    }
    func_801A1BDC(view->unk04C, 0);
    if (view->animSet->anims->parts->half[0].unk6 != 8) {
        D_800EF2D0[view->unk02D].flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    view->pc++;
}

void func_801A2230(EffectEntity *arg0) {
    func_801A2230_arg0 *view = (func_801A2230_arg0 *)arg0;

    if (view->unk024 >= 84) {
        view->unk04C = 0x1000;
        view->pc++;
    }
}

static void func_801A225C(EffectEntity *entity) {
    func_801A2230_arg0 *view = (func_801A2230_arg0 *)entity;
    BattleTint *tint = D_800EF738;
    s32 i;

    view->unk04C -= 0x200;
    if (view->unk04C <= 0) {
        view->unk04C = 0;
        view->pc++;
    }
    for (i = 0; i < 4; i++, tint++) {
        tint->level = view->unk04C;
    }
    func_801A1BDC(view->unk04C, 0);
}

static void func_801A22C8(EffectEntity *entity) {
    func_801A2230_arg0 *view = (func_801A2230_arg0 *)entity;
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; slot++, i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK800;
            slot->flags |= view->unk030[i] & BATTLE_SLOT_FLAG_UNK800;
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= view->unk030[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
    if (view->animSet->anims->parts->half[0].unk6 != 8) {
        D_800EF2D0[view->unk02D].flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    view->flags |= EFFECT_FLAG_STOP;
    view->pc++;
}

void func_801A23A8(EffectEntity *arg0) {
}

static s32 func_801A23B0(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A2108, func_801A215C, func_801A2230, func_801A225C,
        func_801A22C8, func_801A23A8
    };

    handlers[arg0->pc](arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A2468(EffectEntity *arg0) {
    func_801A2230_arg0 *view = (func_801A2230_arg0 *)arg0;

    if (view->unk024 >= 18) {
        view->unk04C = 0x7F;
        view->pc++;
    }
}

static void func_801A2494(EffectEntity *entity) {
    func_801A2230_arg0 *view = (func_801A2230_arg0 *)entity;

    view->unk04C -= 8;
    if (view->unk04C <= 0) {
        view->unk04C = 0;
        view->pc++;
    }
    sndCmdC0(0, ((func_801A2230_arg0 *)entity)->unk04C);
}

void func_801A24E4(EffectEntity *entity) {
    if (entity->unk024 >= 84) {
        entity->pc++;
    }
}

static void func_801A2510(EffectEntity *entity) {
    func_801A2230_arg0 *view = (func_801A2230_arg0 *)entity;

    view->unk04C += 8;
    if (view->unk04C >= 0x7F) {
        view->unk04C = 0x7F;
        view->flags |= EFFECT_FLAG_STOP;
        view->pc++;
    }
    sndCmdC0(0, ((func_801A2230_arg0 *)entity)->unk04C);
}

void func_801A2574(EffectEntity *entity) {
}

static s32 func_801A257C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A2468, func_801A2494, func_801A24E4,
                                  func_801A2510, func_801A2574 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A262C(EffectEntity *entity) {
    func_801A2230_arg0 *view = (func_801A2230_arg0 *)entity;

    func_800BB084(D_801C4C14);
    view->unk04E = rand() % 3;
    switch (view->unk04E) {
    case 0:
        func_800BB084(D_801C9434);
        break;
    case 1:
        func_800BB084(D_801DA454);
        break;
    case 2:
        func_800BB084(D_801EB474);
        break;
    }
    view->pc++;
}

static void func_801A26F8(EffectEntity *entity) {
    effectSpawnTask(&D_801FCA64, func_801A23B0, 84, entity);
    effectSpawnTask(&D_801FCA64, func_801A257C, 84, entity);
    effectSpawnTask(&D_801FCA64, func_801A205C, 84, entity);
    entity->pc++;
}

static void func_801A2784(EffectEntity *entity) {
    s16 index;

    if (entity->unk024 >= 35) {
        index = entity->animSet->anims->parts->half[0].unk6;
        if (index < 0) {
            index = 0;
        } else if (index >= 9) {
            index = 8;
        }
        func_800C4764(D_801A4020[index], 0, 128);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2834(EffectEntity *entity) {
}

s32 func_801A283C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A262C, func_801A26F8, func_801A2784,
                                  func_801A2834 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A28E8(EffectEntity *entity) {
    effectSpawnTask(&D_801FCA64, func_801A283C, 0x54, entity);
    entity->pc++;
}

static void func_801A2938(EffectEntity *entity) {
    if (entity->unk024 == 75) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A296C(EffectEntity *entity) {
    if (entity->unk024 >= 83) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A29F4(EffectEntity *entity) {
}

s32 func_801A29FC(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A28E8, func_801A2938, func_801A296C,
                                  func_801A29F4 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A2AB8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2ACC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2AE0(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A2B08(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801FC704, func_801A29FC, 0x58, entity);
    entity->pc++;
}

static void func_801A2B60(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->unk02E++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801A2BC0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2BD4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A2BFC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2C10(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2C24(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A2C40(EffectEntity *entity) {
}

s32 func_801A2C48(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A2AB8, func_801A2ACC, func_801A2AE0, func_801A2B08, func_801A2B60,
        func_801A2BC0, func_801A2BD4, func_801A2BFC, func_801A2C10, func_801A2C24,
        func_801A2C40
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    D_801FC4A0 = (u8 *)view;
    D_801FC49C = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801FC4B0;
        D_801FC4AC = (s32)D_801FC4B8;
    } else {
        g_effectPrimCursor = D_801FC4B4;
        D_801FC4AC = (s32)D_801FC4BC;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801FC704);
    entity->unk05E += func_800B2B68(&D_801FCA64);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait == 0) {
            effectReleaseWait(entity);
            return 2;
        }
    }
    return 0;
}
