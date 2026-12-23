/**
 * @file effect_087_ED38.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "effect/effect_087_ED38.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_087_1F20.h"
#include "effect/effect_087_DB98.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"

#define FUNC_801AF374_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801AF374_arg1;

#define FUNC_801AF30C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801AF30C_arg1;

s32 func_801B1190(void);

s32 func_801B04E0(void);

static void func_801B2A50(SVECTOR *arg0);

static s32 func_801B6230(EffectEntity *entity);

void func_801B3F48(EffectEntity *entity);

void func_801B3E64(EffectEntity *entity);

void func_801B3E38(EffectEntity *entity);

void func_801B3D98(EffectEntity *entity);

void func_801B3A7C(EffectEntity *entity);

void func_801B6228(EffectEntity *entity);

void func_801B6200(EffectEntity *entity);

void func_801B61C0(EffectEntity *entity);

void func_801B6140(EffectEntity *entity);

void func_801B60C8(EffectEntity *entity);

void func_801B1ED4(EffectEntity *entity);

void func_801B1E8C(EffectEntity *entity);

void func_801B1DE4(EffectEntity *entity);

void func_801B0C78(EffectEntity *entity);

void func_801B0BD4(EffectEntity *entity);

void func_801B09E4(EffectEntity *entity);

void func_801B093C(EffectEntity *entity);

void func_801B0898(EffectEntity *entity);

void func_801B0660(EffectEntity *entity);

void func_801B022C(EffectEntity *entity);

void func_801B01E4(EffectEntity *entity);

void func_801B0158(EffectEntity *entity);

void func_801B00B0(EffectEntity *entity);

void func_801B0068(EffectEntity *entity);

void func_801AFFD4(EffectEntity *entity);

void func_801AED38(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AEE3C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AF18C);

static void func_801AF30C(s32 arg0, func_801AF30C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF30C_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_801AF374(s32 arg0, func_801AF374_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF374_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AF3DC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AF5E8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AFC08);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AFC80);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AFDB0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AFEDC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AFF40);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AFFD4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0068);

void func_801B00B0(EffectEntity *entity) {
}

static s32 func_801B00B8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFFD4, func_801B0068, func_801B00B0 };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0158);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B01E4);

void func_801B022C(EffectEntity *entity) {
}

static s32 func_801B0234(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0158, func_801B01E4, func_801B022C };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B02D4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0340);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0388);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B03BC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B03E4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B042C);

void func_801B0460(void) {
    D_801E9928->unk164 = 0;
}

void func_801B0470(void) {
    D_801E9928->unk164 = 0;
}

void func_801B0480(void) {
    D_801E9928->unk164 = 0;
}

void func_801B0490(void) {
    D_801E9928->unk164 = 0;
}

void func_801B04A0(void) {
    D_801E9928->unk164 = 0;
}

void func_801B04B0(void) {
    D_801E9928->unk164 = 0;
}

void func_801B04C0(void) {
    D_801E9928->unk164 = 0;
}

void func_801B04D0(void) {
    D_801E9928->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B04E0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0534);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B060C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0660);

void func_801B0898(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E992C->unk0 == 6) {
        if (D_801E9928->unk164 == 0 && D_801E9928->unk16A != 0) {
            D_801E9928->unk16A = 0;
            D_801E992C++;
            entity->pc--;
        }
    } else if (D_801E9928->unk164 == 0) {
        D_801E992C++;
        entity->pc--;
    }
}

void func_801B093C(EffectEntity *entity) {
}

static s32 func_801B0944(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0660, func_801B0898, func_801B093C };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B09E4);

void func_801B0BD4(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E992C->unk0 == 6) {
        if (D_801E9928->unk164 == 0 && D_801E9928->unk16A != 0) {
            D_801E9928->unk16A = 0;
            D_801E992C++;
            entity->pc--;
        }
    } else if (D_801E9928->unk164 == 0) {
        D_801E992C++;
        entity->pc--;
    }
}

void func_801B0C78(EffectEntity *entity) {
}

static s32 func_801B0C80(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B09E4, func_801B0BD4, func_801B0C78 };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0D20);

static void func_801B0DD0(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    D_800FA5F0 = (s32)line;
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0F60);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1190);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B16AC);

void func_801B16D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B16DC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1A98);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1B34);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1C2C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1CBC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1D5C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1DE4);

void func_801B1E8C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B1ED4(EffectEntity *entity) {
}

static s32 func_801B1EDC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B1DE4, func_801B1E8C, func_801B1ED4 };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1F7C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B20F0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2174);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B220C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B22A4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B22D4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B235C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B241C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2450);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B24EC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B254C);

static void func_801B27F0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2808);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2918);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B29F8);

static void func_801B2A50(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    D_800FA5F0 = (s32)line;
}

static void func_801B2BE0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B2A50(&pos);
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2C18);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2D2C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2E60);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2ED0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2F2C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2F94);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B302C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B30A8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3124);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3194);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B323C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3294);

static void func_801B32EC(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3330);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3374);

void func_801B33B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B33BC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3488);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B34FC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3530);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B355C);

void func_801B35A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B35AC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3694);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B373C);

void func_801B3770(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3778);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3894);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3924);

void func_801B3958(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3960);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3A7C);

void func_801B3D98(EffectEntity *entity) {
}

static s32 func_801B3DA0(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801B3A7C, func_801B3D98 };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3E38);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3E64);

void func_801B3F48(EffectEntity *entity) {
}

static s32 func_801B3F50(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B3E38, func_801B3E64, func_801B3F48 };

    handlers[entity->pc](entity);
    func_801A5AD8(entity);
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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3FF8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B429C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B43DC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4460);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B45BC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B45CC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B46F0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4A20);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4A8C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4AF8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4C68);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4E60);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4EF4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4FC8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5114);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B51E0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B53A4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5404);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5594);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B56AC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5788);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5808);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5890);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B59B8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5A10);

void func_801B5A78(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5A80);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5CBC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5D30);

static void func_801B5D74(EffectEntity *entity) {
    if (func_801B04E0() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5DB8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5E34);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5E78);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5EBC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5EF8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5F3C);

void func_801B5F88(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5F90);

void func_801B6064(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B606C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B60C8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B6140);

void func_801B61C0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B6958->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B6200(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B6228(EffectEntity *entity) {
}

static s32 func_801B6230(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B60C8, func_801B6140, func_801B61C0,
                                  func_801B6200, func_801B6228 };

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

static void func_801B62F0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B6304(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B6318);

static void func_801B6388(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801EAAAC, func_801B6230, 0x58, entity);
    entity->pc++;
}

static void func_801B63E0(EffectEntity *entity) {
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

static void func_801B6440(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B6454(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B647C(EffectEntity *entity) {
    func_800B2FF8(D_801BA1A0, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B64C0(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B64E8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B6504(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B650C);
