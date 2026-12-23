/**
 * @file effect_079_C6E4.c
 * @brief Griever Death
 */
#include "common.h"
#include "effect/effect_079_C6E4.h"
#include "effect.h"
#include "memcard_utils.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_079_B544.h"

#define FUNC_801ACD64_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ACD64_arg1;

#define FUNC_801ACCFC_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801ACCFC_arg1;

s32 func_801AE1F8(void);

static void func_801AF71C(SVECTOR *arg0);

static s32 func_801B2CD8(EffectEntity *entity);

void func_801B04FC(EffectEntity *entity);

void func_801B0498(EffectEntity *entity);

void func_801B0414(EffectEntity *entity);

void func_801B03B4(EffectEntity *entity);

void func_801B2CD0(EffectEntity *entity);

void func_801B2CA8(EffectEntity *entity);

void func_801B2C68(EffectEntity *entity);

void func_801B2BE8(EffectEntity *entity);

void func_801B2B70(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801B0B3C(EffectEntity *entity);

void func_801B0AE0(EffectEntity *entity);

void func_801B0AB4(EffectEntity *entity);

void func_801B0A0C(EffectEntity *entity);

void func_801B09A4(EffectEntity *entity);

static void func_801B0958(EffectEntity *entity);

void func_801B08B0(EffectEntity *entity);

void func_801B0854(EffectEntity *entity);

void func_801B083C(EffectEntity *entity);

void func_801AFF0C(EffectEntity *entity);

void func_801AFEB0(EffectEntity *entity);

void func_801AFE98(EffectEntity *entity);

void func_801AEBA0(EffectEntity *entity);

void func_801AEB58(EffectEntity *entity);

static void func_801AEAFC(EffectEntity *entity);

void func_801AE9A4(EffectEntity *entity);

void func_801AE900(EffectEntity *entity);

void func_801AE710(EffectEntity *entity);

void func_801AE668(EffectEntity *entity);

void func_801AE5C4(EffectEntity *entity);

void func_801AE38C(EffectEntity *entity);

void func_801ADF44(EffectEntity *entity);

void func_801ADED0(EffectEntity *entity);

void func_801ADE44(EffectEntity *entity);

void func_801ADD9C(EffectEntity *entity);

void func_801ADD54(EffectEntity *entity);

void func_801ADC98(EffectEntity *entity);

void func_801ADBF0(EffectEntity *entity);

void func_801ADB7C(EffectEntity *entity);

void func_801ADADC(EffectEntity *entity);

void func_801ADA34(EffectEntity *entity);

void func_801AD9EC(EffectEntity *entity);

void func_801AD930(EffectEntity *entity);

extern u8 D_801EA36C;

void func_801AC6E4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AC7E8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ACB7C);

static void func_801ACCFC(s32 arg0, func_801ACCFC_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801ACCFC_END) {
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

static void func_801ACD64(s32 arg0, func_801ACD64_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801ACD64_END) {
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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ACDCC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ACFD8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AD5F8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AD670);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AD7A0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AD8CC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AD930);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AD9EC);

void func_801ADA34(EffectEntity *entity) {
}

static s32 func_801ADA3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD930, func_801AD9EC, func_801ADA34 };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ADADC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ADB7C);

void func_801ADBF0(EffectEntity *entity) {
}

static s32 func_801ADBF8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADADC, func_801ADB7C, func_801ADBF0 };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ADC98);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ADD54);

void func_801ADD9C(EffectEntity *entity) {
}

static s32 func_801ADDA4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADC98, func_801ADD54, func_801ADD9C };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ADE44);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ADED0);

void func_801ADF44(EffectEntity *entity) {
}

static s32 func_801ADF4C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADE44, func_801ADED0, func_801ADF44 };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801ADFEC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE058);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE0A0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE0D4);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE0FC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE144);

void func_801AE178(void) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE188(void) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE198(void) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1A8(void) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1B8(void) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1C8(void) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1D8(void) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1E8(void) {
    D_801DE2D8->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE1F8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE24C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE338);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE38C);

void func_801AE5C4(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801DE2DC->unk0 == 6) {
        if (D_801DE2D8->unk164 == 0 && D_801DE2D8->unk16A != 0) {
            D_801DE2D8->unk16A = 0;
            D_801DE2DC++;
            entity->pc--;
        }
    } else if (D_801DE2D8->unk164 == 0) {
        D_801DE2DC++;
        entity->pc--;
    }
}

void func_801AE668(EffectEntity *entity) {
}

static s32 func_801AE670(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE38C, func_801AE5C4, func_801AE668 };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AE710);

void func_801AE900(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801DE2DC->unk0 == 6) {
        if (D_801DE2D8->unk164 == 0 && D_801DE2D8->unk16A != 0) {
            D_801DE2D8->unk16A = 0;
            D_801DE2DC++;
            entity->pc--;
        }
    } else if (D_801DE2D8->unk164 == 0) {
        D_801DE2DC++;
        entity->pc--;
    }
}

void func_801AE9A4(EffectEntity *entity) {
}

static s32 func_801AE9AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE710, func_801AE900, func_801AE9A4 };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AEA4C);

static void func_801AEAFC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AEB58(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AEBA0(EffectEntity *entity) {
}

static s32 func_801AEBA8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AEAFC, func_801AEB58, func_801AEBA0 };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AEC48);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AEDBC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AEE40);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AEED8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AEF70);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AEFA0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF028);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF0E8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF11C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF1B8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF218);

static void func_801AF4BC(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF4D4);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF5E4);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF6C4);

static void func_801AF71C(SVECTOR *arg0) {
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

static void func_801AF8AC(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AF71C(&pos);
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF8E4);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF9F8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AFAF8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AFB24);

void func_801AFB6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AFB74);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AFCD4);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AFE98);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AFEB0);

void func_801AFF0C(EffectEntity *entity) {
}

static s32 func_801AFF14(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFE98, func_801AFEB0, func_801AFF0C };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AFFB4);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AFFE0);

void func_801B0028(void) {
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B0030);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B01EC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B03B4);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B0414);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B0498);

void func_801B04FC(EffectEntity *entity) {
}

static s32 func_801B0504(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801B03B4, func_801B0414, func_801B0498,
                                  func_801B04FC };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B05B0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B05DC);

void func_801B0624(void) {
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B062C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B0714);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B083C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B0854);

void func_801B08B0(EffectEntity *entity) {
}

static s32 func_801B08B8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B083C, func_801B0854, func_801B08B0 };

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

static void func_801B0958(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B09A4);

void func_801B0A0C(EffectEntity *entity) {
}

static s32 func_801B0A14(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0958, func_801B09A4, func_801B0A0C };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B0AB4);

void func_801B0AE0(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= EFFECT_TINT_STEP;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801B0B3C(EffectEntity *entity) {
}

static s32 func_801B0B44(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0AB4, func_801B0AE0, func_801B0B3C };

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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B0BE4);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B0C90);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B0CF0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B17D8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B1A20);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B1B94);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B1C10);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B1D04);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B1E00);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B1F08);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B1FC4);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B204C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B20BC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2124);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B21EC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B22E0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B23E4);

void func_801B2464(void) {
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B246C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B25F8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2668);

static void func_801B26B4(EffectEntity *entity) {
    if (func_801AE1F8() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B26F8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2774);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B27AC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B27F0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2834);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2870);

static void func_801B28D4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B28F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B28F8);

void func_801B29D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B29DC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2B70);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2BE8);

void func_801B2C68(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B34CC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B2CA8(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2CD0(EffectEntity *entity) {
}

static s32 func_801B2CD8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B2B70, func_801B2BE8, func_801B2C68,
                                  func_801B2CA8, func_801B2CD0 };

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

void func_801B2D98(void) {
    D_801EA36C = VERSION_USA;
}

static void func_801B2DA8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B2DBC(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2DD0);

static void func_801B2E40(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DF1BC, func_801B2CD8, 0x58, entity);
    entity->pc++;
}

static void func_801B2E98(EffectEntity *entity) {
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

static void func_801B2EF8(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2F0C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2F70);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B2FC8);

static void func_801B3014(EffectEntity *entity) {
    func_800B2FF8(D_801B4C8C, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B3058(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B3080(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B309C(void) {
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801B30A4);
