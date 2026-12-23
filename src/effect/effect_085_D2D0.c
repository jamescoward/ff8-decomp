/**
 * @file effect_085_D2D0.c
 * @brief The End
 */
#include "common.h"
#include "effect/effect_085_D2D0.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/rot.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_085_C130.h"

#define FUNC_801ADB1C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ADB1C_arg1;

#define FUNC_801ADAB4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801ADAB4_arg1;

s32 func_801AFC14(void);

s32 func_801AEF5C(void);

static s32 func_801B356C(EffectEntity *entity);

void func_801B2484(EffectEntity *entity);

void func_801B234C(EffectEntity *entity);

void func_801AEC9C(EffectEntity *entity);

void func_801AEAE8(EffectEntity *entity);

void func_801AEA28(EffectEntity *entity);

void func_801AE9E0(EffectEntity *entity);

void func_801B1664(EffectEntity *entity);

void func_801B1600(EffectEntity *entity);

void func_801B15BC(EffectEntity *entity);

void func_801B1564(EffectEntity *entity);

void func_801B153C(EffectEntity *entity);

void func_801B1484(EffectEntity *entity);

void func_801B1428(EffectEntity *entity);

void func_801B13D8(EffectEntity *entity);

void func_801B136C(EffectEntity *entity);

void func_801B1344(EffectEntity *entity);

void func_801B128C(EffectEntity *entity);

static void func_801B1230(EffectEntity *entity);

void func_801B11E4(EffectEntity *entity);

void func_801B115C(EffectEntity *entity);

void func_801B1100(EffectEntity *entity);

void func_801B2728(EffectEntity *entity);

void func_801B26D0(EffectEntity *entity);

void func_801B267C(EffectEntity *entity);

void func_801B2628(EffectEntity *entity);

void func_801B3564(EffectEntity *entity);

void func_801B353C(EffectEntity *entity);

void func_801B34FC(EffectEntity *entity);

void func_801B3420(EffectEntity *entity);

void func_801B33A8(EffectEntity *entity);

void func_801B2A0C(EffectEntity *entity);

void func_801B29B0(EffectEntity *entity);

void func_801B2960(EffectEntity *entity);

void func_801B2910(EffectEntity *entity);

void func_801B28E4(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801B1D54(EffectEntity *entity);

void func_801B1C38(EffectEntity *entity);

void func_801B1C0C(EffectEntity *entity);

void func_801B090C(EffectEntity *entity);

void func_801B08C4(EffectEntity *entity);

static void func_801B0868(EffectEntity *entity);

void func_801AF6FC(EffectEntity *entity);

void func_801AF658(EffectEntity *entity);

void func_801AF468(EffectEntity *entity);

void func_801AF3C0(EffectEntity *entity);

void func_801AF31C(EffectEntity *entity);

void func_801AF0E4(EffectEntity *entity);

void func_801AE938(EffectEntity *entity);

void func_801AE8D4(EffectEntity *entity);

void func_801AE85C(EffectEntity *entity);

void func_801AE7B4(EffectEntity *entity);

void func_801AE758(EffectEntity *entity);

void func_801AE6E8(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AD2D0);

void func_801AD360(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801AD3F0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AD4F4);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AD934);

static void func_801ADAB4(s32 arg0, func_801ADAB4_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801ADAB4_END) {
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

static void func_801ADB1C(s32 arg0, func_801ADB1C_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801ADB1C_END) {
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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801ADB84);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801ADD90);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AE3B0);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AE428);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AE558);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AE684);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AE6E8);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AE758);

void func_801AE7B4(EffectEntity *entity) {
}

static s32 func_801AE7BC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE6E8, func_801AE758, func_801AE7B4 };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AE85C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AE8D4);

void func_801AE938(EffectEntity *entity) {
}

static s32 func_801AE940(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE85C, func_801AE8D4, func_801AE938 };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AE9E0);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AEA28);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AEAE8);

void func_801AEC9C(EffectEntity *entity) {
}

static s32 func_801AECA4(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AE9E0, func_801AEA28, func_801AEAE8,
                                  func_801AEC9C };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AED50);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AEDBC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AEE04);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AEE38);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AEE60);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AEEA8);

void func_801AEEDC(void) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEEEC(void) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEEFC(void) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF0C(void) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF1C(void) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF2C(void) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF3C(void) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF4C(void) {
    D_801E2CBC->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AEF5C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AEFB0);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AF090);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AF0E4);

void func_801AF31C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2CC0->unk0 == 6) {
        if (D_801E2CBC->unk164 == 0 && D_801E2CBC->unk16A != 0) {
            D_801E2CBC->unk16A = 0;
            D_801E2CC0++;
            entity->pc--;
        }
    } else if (D_801E2CBC->unk164 == 0) {
        D_801E2CC0++;
        entity->pc--;
    }
}

void func_801AF3C0(EffectEntity *entity) {
}

static s32 func_801AF3C8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF0E4, func_801AF31C, func_801AF3C0 };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AF468);

void func_801AF658(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2CC0->unk0 == 6) {
        if (D_801E2CBC->unk164 == 0 && D_801E2CBC->unk16A != 0) {
            D_801E2CBC->unk16A = 0;
            D_801E2CC0++;
            entity->pc--;
        }
    } else if (D_801E2CBC->unk164 == 0) {
        D_801E2CC0++;
        entity->pc--;
    }
}

void func_801AF6FC(EffectEntity *entity) {
}

static s32 func_801AF704(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF468, func_801AF658, func_801AF6FC };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AF7A4);

static void func_801AF854(SVECTOR *arg0) {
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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AF9E4);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801AFC14);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0130);

void func_801B0158(void) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0160);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B051C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B05B8);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B06B0);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0740);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B07E0);

static void func_801B0868(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801B08C4(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B090C(EffectEntity *entity) {
}

static s32 func_801B0914(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0868, func_801B08C4, func_801B090C };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B09B4);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0B28);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0BAC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0C44);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0CDC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0D74);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0DAC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0E0C);

static void func_801B0E68(EffectEntity *entity) {
    if (func_801AFC14() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0EAC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0F08);

static void func_801B0F64(EffectEntity *entity) {
    if (func_801AFC14() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0FA8);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B0FEC);

void func_801B102C(void) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1034);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1100);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B115C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B11E4);

static void func_801B1230(EffectEntity *entity) {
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

void func_801B128C(EffectEntity *entity) {
}

static s32 func_801B1294(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B1100, func_801B115C, func_801B11E4,
                                  func_801B1230, func_801B128C };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1344);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B136C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B13D8);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1428);

void func_801B1484(EffectEntity *entity) {
}

static s32 func_801B148C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B1344, func_801B136C, func_801B13D8,
                                  func_801B1428, func_801B1484 };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B153C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1564);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B15BC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1600);

void func_801B1664(EffectEntity *entity) {
}

static s32 func_801B166C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B153C, func_801B1564, func_801B15BC,
                                  func_801B1600, func_801B1664 };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B171C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1864);

void func_801B19BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B19C4);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1C0C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1C38);

void func_801B1D54(EffectEntity *entity) {
}

static s32 func_801B1D5C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B1C0C, func_801B1C38, func_801B1D54 };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1DFC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1E30);

void func_801B1EA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1EAC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1F58);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1F88);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B1FFC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2068);

void func_801B20F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B20F8);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B234C);

void func_801B2484(EffectEntity *entity) {
}

static s32 func_801B248C(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801B234C, func_801B2484 };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2524);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2628);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B267C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B26D0);

void func_801B2728(EffectEntity *entity) {
}

static s32 func_801B2730(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801B2628, func_801B267C, func_801B26D0,
                                  func_801B2728 };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B27DC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B28E4);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2910);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2960);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B29B0);

void func_801B2A0C(EffectEntity *entity) {
}

static s32 func_801B2A14(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B28E4, func_801B2910, func_801B2960,
                                  func_801B29B0, func_801B2A0C };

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

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2AC4);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2B10);

static void func_801B2B64(EffectEntity *entity) {
    if (func_801AEF5C() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2BA8);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2C24);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2C5C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2CA0);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2CE4);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2D64);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2D98);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2DDC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2E30);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2E68);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2EAC);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2EF0);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2F28);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2F6C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2FB0);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B2FE8);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B302C);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B3070);

static void func_801B30CC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B30E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B30F0);

void func_801B31CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B31D4);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B33A8);

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B3420);

void func_801B34FC(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B3CCC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B353C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3564(EffectEntity *entity) {
}

static s32 func_801B356C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B33A8, func_801B3420, func_801B34FC,
                                  func_801B353C, func_801B3564 };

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

static void func_801B362C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3640(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B3654);

static void func_801B36C4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E3BA0, func_801B356C, 0x58, entity);
    entity->pc++;
}

static void func_801B371C(EffectEntity *entity) {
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

static void func_801B377C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3790(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B37B8(EffectEntity *entity) {
    func_800B2FF8(D_801B96E4, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B37FC(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B3824(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3840(void) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B3848);
