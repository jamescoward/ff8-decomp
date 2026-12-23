/**
 * @file effect_100_CADC.c
 * @brief ChocoBocle
 */
#include "common.h"
#include "effect/effect_100_CADC.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/rot.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_100_B938.h"

#define FUNC_8019D230_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019D230_arg1;

#define FUNC_8019D1C8_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019D1C8_arg1;

s32 func_8019F3A4(void);

s32 func_8019E6D0(void);

static s32 func_801A3D30(EffectEntity *entity);

void func_801A3D28(EffectEntity *entity);

void func_801A3D00(EffectEntity *entity);

void func_801A3CC0(EffectEntity *entity);

void func_801A3BE4(EffectEntity *entity);

void func_801A3B6C(EffectEntity *entity);

void func_801A160C(EffectEntity *entity);

void func_801A15B0(EffectEntity *entity);

void func_801A1598(EffectEntity *entity);

void func_801A14F0(EffectEntity *entity);

void func_801A1488(EffectEntity *entity);

static void func_801A143C(EffectEntity *entity);

void func_801A009C(EffectEntity *entity);

void func_801A0054(EffectEntity *entity);

static void func_8019FFF8(EffectEntity *entity);

void func_8019EE8C(EffectEntity *entity);

void func_8019EDE8(EffectEntity *entity);

void func_8019EBF8(EffectEntity *entity);

void func_8019EB50(EffectEntity *entity);

void func_8019EAAC(EffectEntity *entity);

void func_8019E874(EffectEntity *entity);

void func_8019E41C(EffectEntity *entity);

void func_8019E3C4(EffectEntity *entity);

void func_8019E310(EffectEntity *entity);

void func_8019DEC4(EffectEntity *entity);

void func_8019DE7C(EffectEntity *entity);

void func_8019DDE4(EffectEntity *entity);

void func_8019CADC(SVECTOR *arg0, MATRIX *arg1) {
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

void func_8019CB6C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019CC70);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019D048);

static void func_8019D1C8(s32 arg0, func_8019D1C8_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019D1C8_END) {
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

static void func_8019D230(s32 arg0, func_8019D230_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019D230_END) {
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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019D298);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019D4A4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019DAC4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019DB3C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019DC60);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019DD80);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019DDE4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019DE7C);

void func_8019DEC4(EffectEntity *entity) {
}

static s32 func_8019DECC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019DDE4, func_8019DE7C, func_8019DEC4 };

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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019DF6C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019DFFC);

void func_8019E044(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E04C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E14C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E1E0);

void func_8019E238(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E240);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E310);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E3C4);

void func_8019E41C(EffectEntity *entity) {
}

static s32 func_8019E424(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019E310, func_8019E3C4, func_8019E41C };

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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E4C4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E530);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E578);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E5AC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E5D4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E61C);

void func_8019E650(void) {
    D_801CE26C->unk164 = 0;
}

void func_8019E660(void) {
    D_801CE26C->unk164 = 0;
}

void func_8019E670(void) {
    D_801CE26C->unk164 = 0;
}

void func_8019E680(void) {
    D_801CE26C->unk164 = 0;
}

void func_8019E690(void) {
    D_801CE26C->unk164 = 0;
}

void func_8019E6A0(void) {
    D_801CE26C->unk164 = 0;
}

void func_8019E6B0(void) {
    D_801CE26C->unk164 = 0;
}

void func_8019E6C0(void) {
    D_801CE26C->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E6D0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E724);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E820);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019E874);

void func_8019EAAC(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801CE270->unk0 == 6) {
        if (D_801CE26C->unk164 == 0 && D_801CE26C->unk16A != 0) {
            D_801CE26C->unk16A = 0;
            D_801CE270++;
            entity->pc--;
        }
    } else if (D_801CE26C->unk164 == 0) {
        D_801CE270++;
        entity->pc--;
    }
}

void func_8019EB50(EffectEntity *entity) {
}

static s32 func_8019EB58(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019E874, func_8019EAAC, func_8019EB50 };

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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019EBF8);

void func_8019EDE8(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801CE270->unk0 == 6) {
        if (D_801CE26C->unk164 == 0 && D_801CE26C->unk16A != 0) {
            D_801CE26C->unk16A = 0;
            D_801CE270++;
            entity->pc--;
        }
    } else if (D_801CE26C->unk164 == 0) {
        D_801CE270++;
        entity->pc--;
    }
}

void func_8019EE8C(EffectEntity *entity) {
}

static s32 func_8019EE94(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019EBF8, func_8019EDE8, func_8019EE8C };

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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019EF34);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019EFE4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019F174);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019F3A4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019F8C0);

void func_8019F8E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019F8F0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019FCAC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019FD48);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019FE40);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019FED0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_8019FF70);

static void func_8019FFF8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A0054(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A009C(EffectEntity *entity) {
}

static s32 func_801A00A4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019FFF8, func_801A0054, func_801A009C };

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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0144);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A02B8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A033C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A03D4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A046C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A049C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0524);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A05E4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0618);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A06B4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0714);

static void func_801A09B8(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A09D0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0AE0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0BC0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0C18);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0C80);

static void func_801A0CD0(EffectEntity *entity) {
    if (func_8019F3A4() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0D14);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0D6C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0DC8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0E28);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0E84);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0EE8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0F3C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0F84);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0FF8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A1054);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A109C);

void func_801A10DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A10E4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A11B0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A1234);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A1270);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A12BC);

static void func_801A1328(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1370(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A1378);

static void func_801A143C(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A1488);

void func_801A14F0(EffectEntity *entity) {
}

static s32 func_801A14F8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A143C, func_801A1488, func_801A14F0 };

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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A1598);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A15B0);

void func_801A160C(EffectEntity *entity) {
}

static s32 func_801A1614(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1598, func_801A15B0, func_801A160C };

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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A16B4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A1754);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A202C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2278);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2290);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A241C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2450);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A24DC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A251C);

void func_801A2598(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A25A0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2690);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2720);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A276C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A27D8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2848);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2890);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A28DC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A292C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2978);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A29C0);

void func_801A2A10(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2A18);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2B28);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2B54);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2BD0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2BF8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2C9C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2D04);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2D50);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2DA0);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2E38);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2EB8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2F08);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2F5C);

void func_801A2FDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A2FE4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A30EC);

static void func_801A31B8(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A31FC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A326C);

static void func_801A32E0(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3324);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A337C);

static void func_801A33C0(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3404);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3438);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A347C);

static void func_801A34C0(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3504);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3538);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A357C);

static void func_801A35D8(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A361C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3650);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3694);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A36C8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A370C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3754);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3788);

void func_801A37E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A37F0);

void func_801A38B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A38BC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3B6C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3BE4);

void func_801A3CC0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A44D0->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A3D00(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A3D28(EffectEntity *entity) {
}

static s32 func_801A3D30(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A3B6C, func_801A3BE4, func_801A3CC0,
                                  func_801A3D00, func_801A3D28 };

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

static void func_801A3DF0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3E04(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A3E18);

static void func_801A3E8C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801CF3F0, func_801A3D30, 0x58, entity);
    entity->pc++;
}

static void func_801A3EE4(EffectEntity *entity) {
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

static void func_801A3F44(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3F58(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A3F80(EffectEntity *entity) {
    func_800B2FF8(D_801A4EA8, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A3FC4(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A3FEC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A4008(void) {
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A4010);
