/**
 * @file effect_088_ED4C.c
 * @brief Invincible Moon
 */
#include "common.h"
#include "effect/effect_088_ED4C.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_088_1E44.h"
#include "effect/effect_088_DBAC.h"
#include "effect/lib/func_801A520C.h"
#include "effect/effect_088_588C.h"

#define FUNC_801AF3F4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801AF3F4_arg1;

#define FUNC_801AF38C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801AF38C_arg1;

s32 func_801B119C(void);

s32 func_801B04D8(void);

void func_801B2A10(SVECTOR *arg0);

static s32 func_801B59B0(EffectEntity *entity);

void func_801B4258(EffectEntity *entity);

void func_801B41E0(EffectEntity *entity);

void func_801B40D4(EffectEntity *entity);

void func_801B3EB0(EffectEntity *entity);

void func_801B3DCC(EffectEntity *entity);

void func_801B3DA0(EffectEntity *entity);

void func_801B38D8(EffectEntity *entity);

void func_801B37F4(EffectEntity *entity);

void func_801B37C8(EffectEntity *entity);

void func_801B59A8(EffectEntity *entity);

void func_801B5980(EffectEntity *entity);

void func_801B5940(EffectEntity *entity);

void func_801B5864(EffectEntity *entity);

void func_801B57EC(EffectEntity *entity);

void func_801B352C(EffectEntity *entity);

static void func_801B34D0(EffectEntity *entity);

void func_801B34A4(EffectEntity *entity);

static void func_801B3448(EffectEntity *entity);

static void func_801B33FC(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801B1E94(EffectEntity *entity);

void func_801B1E4C(EffectEntity *entity);

static void func_801B1DF0(EffectEntity *entity);

void func_801B0C84(EffectEntity *entity);

void func_801B0BE0(EffectEntity *entity);

void func_801B09F0(EffectEntity *entity);

void func_801B0948(EffectEntity *entity);

void func_801B08A4(EffectEntity *entity);

void func_801B066C(EffectEntity *entity);

void func_801B0088(EffectEntity *entity);

void func_801B0040(EffectEntity *entity);

void func_801AFFC0(EffectEntity *entity);

void func_801AED4C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801AEE50);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801AF20C);

static void func_801AF38C(s32 arg0, func_801AF38C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF38C_END) {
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

static void func_801AF3F4(s32 arg0, func_801AF3F4_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF3F4_END) {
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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801AF45C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801AF668);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801AFC88);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801AFD00);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801AFE30);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801AFF5C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801AFFC0);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B0040);

void func_801B0088(EffectEntity *entity) {
}

static s32 func_801B0090(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFFC0, func_801B0040, func_801B0088 };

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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B0130);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B01B8);

void func_801B0214(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B021C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B02CC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B0338);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B0380);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B03B4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B03DC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B0424);

void func_801B0458(void) {
    D_801E8B80->unk164 = 0;
}

void func_801B0468(void) {
    D_801E8B80->unk164 = 0;
}

void func_801B0478(void) {
    D_801E8B80->unk164 = 0;
}

void func_801B0488(void) {
    D_801E8B80->unk164 = 0;
}

void func_801B0498(void) {
    D_801E8B80->unk164 = 0;
}

void func_801B04A8(void) {
    D_801E8B80->unk164 = 0;
}

void func_801B04B8(void) {
    D_801E8B80->unk164 = 0;
}

void func_801B04C8(void) {
    D_801E8B80->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B04D8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B052C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B0618);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B066C);

void func_801B08A4(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E8B84->unk0 == 6) {
        if (D_801E8B80->unk164 == 0 && D_801E8B80->unk16A != 0) {
            D_801E8B80->unk16A = 0;
            D_801E8B84++;
            entity->pc--;
        }
    } else if (D_801E8B80->unk164 == 0) {
        D_801E8B84++;
        entity->pc--;
    }
}

void func_801B0948(EffectEntity *entity) {
}

static s32 func_801B0950(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B066C, func_801B08A4, func_801B0948 };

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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B09F0);

void func_801B0BE0(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E8B84->unk0 == 6) {
        if (D_801E8B80->unk164 == 0 && D_801E8B80->unk16A != 0) {
            D_801E8B80->unk16A = 0;
            D_801E8B84++;
            entity->pc--;
        }
    } else if (D_801E8B80->unk164 == 0) {
        D_801E8B84++;
        entity->pc--;
    }
}

void func_801B0C84(EffectEntity *entity) {
}

static s32 func_801B0C8C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B09F0, func_801B0BE0, func_801B0C84 };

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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B0D2C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B0DDC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B0F6C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B119C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B16B8);

void func_801B16E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B16E8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B1AA4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B1B40);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B1C38);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B1CC8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B1D68);

static void func_801B1DF0(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801B1E4C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B1E94(EffectEntity *entity) {
}

static s32 func_801B1E9C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B1DF0, func_801B1E4C, func_801B1E94 };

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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B1F3C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B20B0);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2134);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B21CC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2264);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2294);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B231C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B23DC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2410);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B24AC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B250C);

static void func_801B27B0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B27C8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B28D8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B29B8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2A10);

static void func_801B2BA0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B2A10(&pos);
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2BD8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2CEC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2E30);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2E68);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2EC4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2F1C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2F94);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B2FEC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3044);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B30A0);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3104);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3164);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B31C0);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3218);

static void func_801B3270(EffectEntity *entity) {
    if (func_801B119C() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B32B4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B32F8);

void func_801B3338(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3340);

static void func_801B33FC(EffectEntity *entity) {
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

static void func_801B3448(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x180;
    if (entity->pos.vx >= 0xA00) {
        entity->pos.vx = 0xA00;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B34A4);

static void func_801B34D0(EffectEntity *entity) {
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

void func_801B352C(EffectEntity *entity) {
}

static s32 func_801B3534(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B33FC, func_801B3448, func_801B34A4,
                                  func_801B34D0, func_801B352C };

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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B35E4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B365C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3690);

void func_801B36DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B36E4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B37C8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B37F4);

void func_801B38D8(EffectEntity *entity) {
}

static s32 func_801B38E0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B37C8, func_801B37F4, func_801B38D8 };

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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3988);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3C2C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3DA0);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3DCC);

void func_801B3EB0(EffectEntity *entity) {
}

static s32 func_801B3EB8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B3DA0, func_801B3DCC, func_801B3EB0 };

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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3F60);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B40D4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B41E0);

void func_801B4258(EffectEntity *entity) {
}

static s32 func_801B4260(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B40D4, func_801B41E0, func_801B4258 };

    handlers[entity->pc](entity);
    func_801A59E4(entity);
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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4308);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4378);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B43D4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4424);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4478);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B44C4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4514);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4568);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B45B8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4610);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4654);

void func_801B46A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B46A8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4798);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4880);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4904);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B49A4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4A48);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4AC8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4B14);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4B90);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4BE4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4C40);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4CB8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4D20);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4D70);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4E30);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4E7C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4ECC);

void func_801B4F28(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4F30);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5164);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B51E4);

static void func_801B5230(EffectEntity *entity) {
    if (func_801B04D8() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5274);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B52A8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B52EC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5340);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B539C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B53F0);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B542C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5488);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B54D4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B550C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5550);

void func_801B559C(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B55A4);

void func_801B5680(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5688);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B57EC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5864);

void func_801B5940(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B614C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B5980(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B59A8(EffectEntity *entity) {
}

static s32 func_801B59B0(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B57EC, func_801B5864, func_801B5940,
                                  func_801B5980, func_801B59A8 };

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

static void func_801B5A70(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B5A84(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5A98);

static void func_801B5B08(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E9D04, func_801B59B0, 0x58, entity);
    entity->pc++;
}

static void func_801B5B60(EffectEntity *entity) {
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

static void func_801B5BC0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B5BD4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B5BFC(EffectEntity *entity) {
    func_800B2FF8(D_801B7148, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B5C40(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B5C68(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B5C84(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5C8C);
