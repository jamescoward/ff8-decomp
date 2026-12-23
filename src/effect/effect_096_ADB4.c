/**
 * @file effect_096_ADB4.c
 * @brief Moogle Dance
 */
#include "common.h"
#include "effect/effect_096_ADB4.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_096_9C10.h"

#define FUNC_8019B4A4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019B4A4_arg1;

#define FUNC_8019B43C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019B43C_arg1;

s32 func_8019D174(void);

s32 func_8019C4CC(void);

static s32 func_801A01B8(EffectEntity *entity);

void func_801A01B0(EffectEntity *entity);

void func_801A0188(EffectEntity *entity);

void func_801A0148(EffectEntity *entity);

void func_801A006C(EffectEntity *entity);

void func_8019FFF4(EffectEntity *entity);

void func_8019F59C(EffectEntity *entity);

void func_8019F538(EffectEntity *entity);

void func_8019F4F4(EffectEntity *entity);

void func_8019F4A4(EffectEntity *entity);

void func_8019F460(EffectEntity *entity);

void func_8019F3B8(EffectEntity *entity);

void func_8019F35C(EffectEntity *entity);

void func_8019F320(EffectEntity *entity);

void func_8019F278(EffectEntity *entity);

void func_8019F204(EffectEntity *entity);

void func_8019F1F0(EffectEntity *entity);

void func_8019F148(EffectEntity *entity);

static void func_8019F0EC(EffectEntity *entity);

void func_8019F0B0(EffectEntity *entity);

void func_8019F008(EffectEntity *entity);

void func_8019EF78(EffectEntity *entity);

static void func_8019EF2C(EffectEntity *entity);

void func_8019DE6C(EffectEntity *entity);

void func_8019DE24(EffectEntity *entity);

static void func_8019DDC8(EffectEntity *entity);

void func_8019CC5C(EffectEntity *entity);

void func_8019CBB8(EffectEntity *entity);

void func_8019C9C8(EffectEntity *entity);

void func_8019C920(EffectEntity *entity);

void func_8019C87C(EffectEntity *entity);

void func_8019C644(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019ADB4);

void func_8019AE44(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019AF48);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019B2BC);

static void func_8019B43C(s32 arg0, func_8019B43C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019B43C_END) {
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

static void func_8019B4A4(s32 arg0, func_8019B4A4_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019B4A4_END) {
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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019B50C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019B718);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019BD38);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019BDB0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019BED4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019BFF4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C058);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C0E0);

void func_8019C128(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C130);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C2C0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C32C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C374);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C3A8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C3D0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C418);

void func_8019C44C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C45C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C46C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C47C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C48C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C49C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C4AC(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C4BC(void) {
    D_801D1774->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C4CC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C520);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C5F0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C644);

void func_8019C87C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801D1778->unk0 == 6) {
        if (D_801D1774->unk164 == 0 && D_801D1774->unk16A != 0) {
            D_801D1774->unk16A = 0;
            D_801D1778++;
            entity->pc--;
        }
    } else if (D_801D1774->unk164 == 0) {
        D_801D1778++;
        entity->pc--;
    }
}

void func_8019C920(EffectEntity *entity) {
}

static s32 func_8019C928(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C644, func_8019C87C, func_8019C920 };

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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C9C8);

void func_8019CBB8(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801D1778->unk0 == 6) {
        if (D_801D1774->unk164 == 0 && D_801D1774->unk16A != 0) {
            D_801D1774->unk16A = 0;
            D_801D1778++;
            entity->pc--;
        }
    } else if (D_801D1774->unk164 == 0) {
        D_801D1778++;
        entity->pc--;
    }
}

void func_8019CC5C(EffectEntity *entity) {
}

static s32 func_8019CC64(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C9C8, func_8019CBB8, func_8019CC5C };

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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019CD04);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019CDB4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019CF44);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019D174);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019D690);

void func_8019D6B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019D6C0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DA7C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DB18);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DC10);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DCA0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DD40);

static void func_8019DDC8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_8019DE24(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019DE6C(EffectEntity *entity) {
}

static s32 func_8019DE74(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019DDC8, func_8019DE24, func_8019DE6C };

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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DF14);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E088);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E10C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E1A4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E23C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E2FC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E330);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E3CC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E42C);

static void func_8019E6D0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E6E8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E7F8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E8D8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E930);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E97C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E9D0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EA2C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EA84);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EADC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EB34);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EB8C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EBE4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EC3C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EC94);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019ECEC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019ED44);

static void func_8019EDA0(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EDE4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EE28);

void func_8019EE68(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EE70);

static void func_8019EF2C(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EF78);

void func_8019F008(EffectEntity *entity) {
}

static s32 func_8019F010(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019EF2C, func_8019EF78, func_8019F008 };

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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F0B0);

static void func_8019F0EC(EffectEntity *entity) {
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

void func_8019F148(EffectEntity *entity) {
}

static s32 func_8019F150(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F0B0, func_8019F0EC, func_8019F148 };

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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F1F0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F204);

void func_8019F278(EffectEntity *entity) {
}

static s32 func_8019F280(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F1F0, func_8019F204, func_8019F278 };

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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F320);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F35C);

void func_8019F3B8(EffectEntity *entity) {
}

static s32 func_8019F3C0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F320, func_8019F35C, func_8019F3B8 };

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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F460);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F4A4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F4F4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F538);

void func_8019F59C(EffectEntity *entity) {
}

static s32 func_8019F5A4(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019F460, func_8019F4A4, func_8019F4F4,
                                  func_8019F538, func_8019F59C };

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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F654);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F6F8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F764);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F7B0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F810);

void func_8019F864(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F86C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F960);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F9A4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FA78);

static void func_8019FAE4(EffectEntity *entity) {
    if (func_8019C4CC() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FB28);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FB5C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FB90);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FBD4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FC18);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FC4C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FC90);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FD14);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FD48);

static void func_8019FDB4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019FDD0(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FDD8);

void func_8019FF00(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FF08);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FFF4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A006C);

void func_801A0148(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A088C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A0188(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A01B0(EffectEntity *entity) {
}

static s32 func_801A01B8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019FFF4, func_801A006C, func_801A0148,
                                  func_801A0188, func_801A01B0 };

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

static void func_801A0278(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A028C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A02A0);

static void func_801A0314(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D23C8, func_801A01B8, 0x58, entity);
    entity->pc++;
}

static void func_801A036C(EffectEntity *entity) {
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

static void func_801A03CC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A03E0(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A0408(EffectEntity *entity) {
    func_800B2FF8(D_801A0D64, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A044C(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A0474(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A0490(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A0498);
