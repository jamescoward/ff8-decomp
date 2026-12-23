/**
 * @file effect_097_A944.c
 * @brief ChocoFire
 */
#include "common.h"
#include "effect/effect_097_A944.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/rot.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_097_97A0.h"

#define FUNC_8019B054_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019B054_arg1;

#define FUNC_8019AFEC_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019AFEC_arg1;

s32 func_8019D224(void);

s32 func_8019C564(void);

static s32 func_8019FE68(EffectEntity *entity);

void func_8019FE60(EffectEntity *entity);

void func_8019FE38(EffectEntity *entity);

void func_8019FDF8(EffectEntity *entity);

void func_8019FD1C(EffectEntity *entity);

void func_8019FCA4(EffectEntity *entity);

void func_8019EFBC(EffectEntity *entity);

void func_8019EF60(EffectEntity *entity);

void func_8019EF48(EffectEntity *entity);

void func_8019EEA0(EffectEntity *entity);

void func_8019EE38(EffectEntity *entity);

void func_8019EDE8(EffectEntity *entity);

void func_8019ED40(EffectEntity *entity);

void func_8019ECD8(EffectEntity *entity);

static void func_8019EC8C(EffectEntity *entity);

void func_8019DF1C(EffectEntity *entity);

void func_8019DED4(EffectEntity *entity);

static void func_8019DE78(EffectEntity *entity);

void func_8019CD0C(EffectEntity *entity);

void func_8019CC68(EffectEntity *entity);

void func_8019CA78(EffectEntity *entity);

void func_8019C9D0(EffectEntity *entity);

void func_8019C92C(EffectEntity *entity);

void func_8019C6F4(EffectEntity *entity);

void func_8019BCE8(EffectEntity *entity);

void func_8019BCA0(EffectEntity *entity);

void func_8019BC08(EffectEntity *entity);

void func_8019A944(SVECTOR *arg0, MATRIX *arg1) {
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

void func_8019A9D4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019AAD8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019AE6C);

static void func_8019AFEC(s32 arg0, func_8019AFEC_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019AFEC_END) {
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

static void func_8019B054(s32 arg0, func_8019B054_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019B054_END) {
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

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019B0BC);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019B2C8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019B8E8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019B960);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019BA84);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019BBA4);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019BC08);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019BCA0);

void func_8019BCE8(EffectEntity *entity) {
}

static s32 func_8019BCF0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019BC08, func_8019BCA0, func_8019BCE8 };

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

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019BD90);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019BE20);

void func_8019BE68(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019BE70);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019BF70);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C004);

void func_8019C04C(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C054);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C124);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C1A8);

void func_8019C1F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C1F8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C358);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C3C4);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C40C);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C440);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C468);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C4B0);

void func_8019C4E4(void) {
    D_801C9EF8->unk164 = 0;
}

void func_8019C4F4(void) {
    D_801C9EF8->unk164 = 0;
}

void func_8019C504(void) {
    D_801C9EF8->unk164 = 0;
}

void func_8019C514(void) {
    D_801C9EF8->unk164 = 0;
}

void func_8019C524(void) {
    D_801C9EF8->unk164 = 0;
}

void func_8019C534(void) {
    D_801C9EF8->unk164 = 0;
}

void func_8019C544(void) {
    D_801C9EF8->unk164 = 0;
}

void func_8019C554(void) {
    D_801C9EF8->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C564);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C5B8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C6A0);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019C6F4);

void func_8019C92C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801C9EFC->unk0 == 6) {
        if (D_801C9EF8->unk164 == 0 && D_801C9EF8->unk16A != 0) {
            D_801C9EF8->unk16A = 0;
            D_801C9EFC++;
            entity->pc--;
        }
    } else if (D_801C9EF8->unk164 == 0) {
        D_801C9EFC++;
        entity->pc--;
    }
}

void func_8019C9D0(EffectEntity *entity) {
}

static s32 func_8019C9D8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C6F4, func_8019C92C, func_8019C9D0 };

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

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019CA78);

void func_8019CC68(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801C9EFC->unk0 == 6) {
        if (D_801C9EF8->unk164 == 0 && D_801C9EF8->unk16A != 0) {
            D_801C9EF8->unk16A = 0;
            D_801C9EFC++;
            entity->pc--;
        }
    } else if (D_801C9EF8->unk164 == 0) {
        D_801C9EFC++;
        entity->pc--;
    }
}

void func_8019CD0C(EffectEntity *entity) {
}

static s32 func_8019CD14(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CA78, func_8019CC68, func_8019CD0C };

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

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019CDB4);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019CE64);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019CFF4);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019D224);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019D740);

void func_8019D768(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019D770);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019DB2C);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019DBC8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019DCC0);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019DD50);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019DDF0);

static void func_8019DE78(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_8019DED4(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019DF1C(EffectEntity *entity) {
}

static s32 func_8019DF24(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019DE78, func_8019DED4, func_8019DF1C };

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

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019DFC4);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E084);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E0B8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E154);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E1B4);

static void func_8019E458(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E470);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E580);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E660);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E6B8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E704);

static void func_8019E754(EffectEntity *entity) {
    if (func_8019D224() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E798);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E7F0);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E84C);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E8A8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E8F0);

void func_8019E930(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019E938);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019EA00);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019EA84);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019EAC0);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019EB0C);

static void func_8019EB78(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019EBC0(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019EBC8);

static void func_8019EC8C(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019ECD8);

void func_8019ED40(EffectEntity *entity) {
}

static s32 func_8019ED48(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019EC8C, func_8019ECD8, func_8019ED40 };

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

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019EDE8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019EE38);

void func_8019EEA0(EffectEntity *entity) {
}

static s32 func_8019EEA8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019EDE8, func_8019EE38, func_8019EEA0 };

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

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019EF48);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019EF60);

void func_8019EFBC(EffectEntity *entity) {
}

static s32 func_8019EFC4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019EF48, func_8019EF60, func_8019EFBC };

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

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F064);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F0F4);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F140);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F1AC);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F21C);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F264);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F2B0);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F314);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F360);

void func_8019F3B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F3B8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F4C0);

static void func_8019F58C(EffectEntity *entity) {
    if (func_8019C564() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F5D0);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F640);

static void func_8019F6B4(EffectEntity *entity) {
    if (func_8019C564() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F6F8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F750);

static void func_8019F794(EffectEntity *entity) {
    if (func_8019C564() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F7D8);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F80C);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F850);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F894);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F908);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F94C);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019F994);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019FA04);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019FA38);

void func_8019FA98(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019FAA0);

void func_8019FB74(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019FB7C);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019FCA4);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019FD1C);

void func_8019FDF8(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A053C->unk4C == 1) {
        entity->pc++;
    }
}

void func_8019FE38(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019FE60(EffectEntity *entity) {
}

static s32 func_8019FE68(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019FCA4, func_8019FD1C, func_8019FDF8,
                                  func_8019FE38, func_8019FE60 };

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

static void func_8019FF28(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019FF3C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_8019FF50);

static void func_8019FFC4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801CAB4C, func_8019FE68, 0x58, entity);
    entity->pc++;
}

static void func_801A001C(EffectEntity *entity) {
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

static void func_801A007C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A0090(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A00B8(EffectEntity *entity) {
    func_800B2FF8(D_801A0D00, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A00FC(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A0124(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A0140(void) {
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_A944", func_801A0148);
