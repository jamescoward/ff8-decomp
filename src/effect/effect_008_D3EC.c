/**
 * @file effect_008_D3EC.c
 * @brief Doom
 */
#include "common.h"
#include "effect/effect_008_D3EC.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_008_B7C8.h"

#define FUNC_801ADB30_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ADB30_arg1;

#define FUNC_801ADAC8_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801ADAC8_arg1;

s32 func_801AEFA8(void);

static void func_801B04C8(SVECTOR *arg0);

static s32 func_801B3070(EffectEntity *entity);

void func_801AEA6C(EffectEntity *entity);

void func_801AEA24(EffectEntity *entity);

void func_801AE9DC(EffectEntity *entity);

void func_801AE8D0(EffectEntity *entity);

void func_801AE850(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801B3068(EffectEntity *entity);

void func_801B3040(EffectEntity *entity);

void func_801B3000(EffectEntity *entity);

void func_801B2F80(EffectEntity *entity);

void func_801B2F08(EffectEntity *entity);

void func_801B2874(EffectEntity *entity);

void func_801B27CC(EffectEntity *entity);

void func_801B278C(EffectEntity *entity);

void func_801B245C(EffectEntity *entity);

void func_801B22B0(EffectEntity *entity);

void func_801B2270(EffectEntity *entity);

void func_801B0A88(EffectEntity *entity);

void func_801B0A2C(EffectEntity *entity);

void func_801B0A00(EffectEntity *entity);

void func_801B0958(EffectEntity *entity);

void func_801B08F0(EffectEntity *entity);

static void func_801B08A4(EffectEntity *entity);

void func_801AF94C(EffectEntity *entity);

void func_801AF904(EffectEntity *entity);

static void func_801AF8A8(EffectEntity *entity);

void func_801AF750(EffectEntity *entity);

void func_801AF6AC(EffectEntity *entity);

void func_801AF4BC(EffectEntity *entity);

void func_801AF414(EffectEntity *entity);

void func_801AF370(EffectEntity *entity);

void func_801AF138(EffectEntity *entity);

void func_801AECF4(EffectEntity *entity);

void func_801AEC48(EffectEntity *entity);

void func_801AEB24(EffectEntity *entity);

void func_801AE7A8(EffectEntity *entity);

void func_801AE760(EffectEntity *entity);

void func_801AE6FC(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AD3EC);

void func_801AD47C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AD580);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AD948);

static void func_801ADAC8(s32 arg0, func_801ADAC8_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801ADAC8_END) {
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

static void func_801ADB30(s32 arg0, func_801ADB30_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801ADB30_END) {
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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801ADB98);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801ADDA4);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AE3C4);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AE43C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AE56C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AE698);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AE6FC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AE760);

void func_801AE7A8(EffectEntity *entity) {
}

static s32 func_801AE7B0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE6FC, func_801AE760, func_801AE7A8 };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AE850);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AE8D0);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AE9DC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEA24);

void func_801AEA6C(EffectEntity *entity) {
}

static s32 func_801AEA74(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AE850, func_801AE8D0, func_801AE9DC,
                                  func_801AEA24, func_801AEA6C };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEB24);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEC48);

void func_801AECF4(EffectEntity *entity) {
}

static s32 func_801AECFC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AEB24, func_801AEC48, func_801AECF4 };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AED9C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEE08);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEE50);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEE84);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEEAC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEEF4);

void func_801AEF28(void) {
    D_801E2888->unk164 = 0;
}

void func_801AEF38(void) {
    D_801E2888->unk164 = 0;
}

void func_801AEF48(void) {
    D_801E2888->unk164 = 0;
}

void func_801AEF58(void) {
    D_801E2888->unk164 = 0;
}

void func_801AEF68(void) {
    D_801E2888->unk164 = 0;
}

void func_801AEF78(void) {
    D_801E2888->unk164 = 0;
}

void func_801AEF88(void) {
    D_801E2888->unk164 = 0;
}

void func_801AEF98(void) {
    D_801E2888->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEFA8);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AEFFC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AF0E4);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AF138);

void func_801AF370(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E288C->unk0 == 6) {
        if (D_801E2888->unk164 == 0 && D_801E2888->unk16A != 0) {
            D_801E2888->unk16A = 0;
            D_801E288C++;
            entity->pc--;
        }
    } else if (D_801E2888->unk164 == 0) {
        D_801E288C++;
        entity->pc--;
    }
}

void func_801AF414(EffectEntity *entity) {
}

static s32 func_801AF41C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF138, func_801AF370, func_801AF414 };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AF4BC);

void func_801AF6AC(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E288C->unk0 == 6) {
        if (D_801E2888->unk164 == 0 && D_801E2888->unk16A != 0) {
            D_801E2888->unk16A = 0;
            D_801E288C++;
            entity->pc--;
        }
    } else if (D_801E2888->unk164 == 0) {
        D_801E288C++;
        entity->pc--;
    }
}

void func_801AF750(EffectEntity *entity) {
}

static s32 func_801AF758(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF4BC, func_801AF6AC, func_801AF750 };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AF7F8);

static void func_801AF8A8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AF904);

void func_801AF94C(EffectEntity *entity) {
}

static s32 func_801AF954(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF8A8, func_801AF904, func_801AF94C };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AF9F4);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFB68);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFBEC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFC84);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFD1C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFD4C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFDD4);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFE94);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFEC8);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFF64);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801AFFC4);

static void func_801B0268(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B0280);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B0390);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B0470);

static void func_801B04C8(SVECTOR *arg0) {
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

static void func_801B0658(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B04C8(&pos);
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B0690);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B07A4);

static void func_801B08A4(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B08F0);

void func_801B0958(EffectEntity *entity) {
}

static s32 func_801B0960(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B08A4, func_801B08F0, func_801B0958 };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B0A00);

void func_801B0A2C(EffectEntity *entity) {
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

void func_801B0A88(EffectEntity *entity) {
}

static s32 func_801B0A90(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0A00, func_801B0A2C, func_801B0A88 };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B0B30);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B0BD0);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1814);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1A60);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1ACC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1B8C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1C20);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1C78);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1CD8);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1D30);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1D7C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1DC8);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1E68);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1EB8);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1EEC);

void func_801B1F6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B1F74);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2064);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2088);

void func_801B20D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B20D8);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2270);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B22B0);

void func_801B245C(EffectEntity *entity) {
}

static s32 func_801B2464(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B2270, func_801B22B0, func_801B245C };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2504);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2608);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2640);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2674);

void func_801B26BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B26C4);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B278C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B27CC);

void func_801B2874(EffectEntity *entity) {
}

static s32 func_801B287C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B278C, func_801B27CC, func_801B2874 };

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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B291C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B296C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B29B0);

static void func_801B2A04(EffectEntity *entity) {
    if (func_801AEFA8() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2A48);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2A8C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2AC0);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2B04);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2B48);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2B80);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2BC4);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2C08);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2C3C);

static void func_801B2C8C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2CA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2CB0);

void func_801B2D8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2D94);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2F08);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B2F80);

void func_801B3000(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B376C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B3040(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3068(EffectEntity *entity) {
}

static s32 func_801B3070(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B2F08, func_801B2F80, func_801B3000,
                                  func_801B3040, func_801B3068 };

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

static void func_801B3130(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3144(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B3158);

static void func_801B31C4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E322C, func_801B3070, 0x58, entity);
    entity->pc++;
}

static void func_801B321C(EffectEntity *entity) {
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

static void func_801B327C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3290(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B32B8(EffectEntity *entity) {
    func_800B2FF8(D_801B5610, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B32FC(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B3324(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3340(void) {
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B3348);
