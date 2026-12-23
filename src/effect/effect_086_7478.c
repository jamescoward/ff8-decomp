/**
 * @file effect_086_7478.c
 * @brief Angelo Cannon
 */
#include "common.h"
#include "effect/effect_086_7478.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_086.h"
#include "effect/effect_086_1F10.h"
#include "effect/lib/func_801A520C.h"

#define FUNC_801A7B2C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A7B2C_arg1;

#define FUNC_801A7AC4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A7AC4_arg1;

s32 func_801A99E8(void);

s32 func_801A8D30(void);

static void func_801AB110(SVECTOR *arg0);

static s32 func_801AD89C(EffectEntity *entity);

void func_801ABE60(EffectEntity *entity);

void func_801ABD38(EffectEntity *entity);

void func_801ABCE0(EffectEntity *entity);

void func_801AC020(EffectEntity *entity);

void func_801ABF3C(EffectEntity *entity);

void func_801ABF10(EffectEntity *entity);

void func_801AD894(EffectEntity *entity);

void func_801AD86C(EffectEntity *entity);

void func_801AD82C(EffectEntity *entity);

void func_801AD750(EffectEntity *entity);

void func_801AD6D8(EffectEntity *entity);

void func_801A94D0(EffectEntity *entity);

void func_801A942C(EffectEntity *entity);

void func_801A923C(EffectEntity *entity);

void func_801A9194(EffectEntity *entity);

void func_801A90F0(EffectEntity *entity);

void func_801A8EB8(EffectEntity *entity);

void func_801A88F8(EffectEntity *entity);

void func_801A88B0(EffectEntity *entity);

void func_801A884C(EffectEntity *entity);

void func_801A87A4(EffectEntity *entity);

void func_801A875C(EffectEntity *entity);

void func_801A86F8(EffectEntity *entity);

void func_801A7478(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A757C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A7944);

static void func_801A7AC4(s32 arg0, func_801A7AC4_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A7AC4_END) {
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

static void func_801A7B2C(s32 arg0, func_801A7B2C_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A7B2C_END) {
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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A7B94);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A7DA0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A83C0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8438);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8568);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8694);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A86F8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A875C);

void func_801A87A4(EffectEntity *entity) {
}

static s32 func_801A87AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A86F8, func_801A875C, func_801A87A4 };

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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A884C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A88B0);

void func_801A88F8(EffectEntity *entity) {
}

static s32 func_801A8900(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A884C, func_801A88B0, func_801A88F8 };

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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A89A0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8A24);

void func_801A8A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8A74);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8B24);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8B90);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8BD8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8C0C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8C34);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8C7C);

void func_801A8CB0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8CC0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8CD0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8CE0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8CF0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8D00(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8D10(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8D20(void) {
    D_801E2820->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8D30);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8D84);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8E64);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8EB8);

void func_801A90F0(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2824->unk0 == 6) {
        if (D_801E2820->unk164 == 0 && D_801E2820->unk16A != 0) {
            D_801E2820->unk16A = 0;
            D_801E2824++;
            entity->pc--;
        }
    } else if (D_801E2820->unk164 == 0) {
        D_801E2824++;
        entity->pc--;
    }
}

void func_801A9194(EffectEntity *entity) {
}

static s32 func_801A919C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8EB8, func_801A90F0, func_801A9194 };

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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A923C);

void func_801A942C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2824->unk0 == 6) {
        if (D_801E2820->unk164 == 0 && D_801E2820->unk16A != 0) {
            D_801E2820->unk16A = 0;
            D_801E2824++;
            entity->pc--;
        }
    } else if (D_801E2820->unk164 == 0) {
        D_801E2824++;
        entity->pc--;
    }
}

void func_801A94D0(EffectEntity *entity) {
}

static s32 func_801A94D8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A923C, func_801A942C, func_801A94D0 };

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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A9578);

static void func_801A9628(SVECTOR *arg0) {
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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A97B8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A99E8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A9F04);

void func_801A9F2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A9F34);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA2F0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA38C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA484);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA514);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA5B4);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA63C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA7B0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA834);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA8CC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA964);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA994);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AAA1C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AAADC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AAB10);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AABAC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AAC0C);

static void func_801AAEB0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AAEC8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AAFD8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB0B8);

static void func_801AB110(SVECTOR *arg0) {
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

static void func_801AB2A0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AB110(&pos);
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB2D8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB3EC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB4CC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB504);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB560);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB5BC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB614);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB66C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB6C8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB720);

static void func_801AB778(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB7BC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB800);

void func_801AB840(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB848);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB904);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB958);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB9C0);

void func_801ABA40(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABA48);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABB0C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABB54);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABBC0);

void func_801ABC14(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABC1C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABCE0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABD38);

void func_801ABE60(EffectEntity *entity) {
}

static s32 func_801ABE68(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ABCE0, func_801ABD38, func_801ABE60 };

    handlers[entity->pc](entity);
    func_801A5AC0(entity);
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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABF10);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABF3C);

void func_801AC020(EffectEntity *entity) {
}

static s32 func_801AC028(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ABF10, func_801ABF3C, func_801AC020 };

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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC0D0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC4EC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC62C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC748);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC87C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC988);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACA34);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACAC4);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACB4C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACC98);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACD6C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACE34);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACEF0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACF40);

void func_801ACF94(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACF9C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD240);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD290);

static void func_801AD2D4(EffectEntity *entity) {
    if (func_801A8D30() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD318);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD350);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD394);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD3D8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD40C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD450);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD494);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD4D0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD508);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD54C);

void func_801AD598(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD5A0);

void func_801AD674(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD67C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD6D8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD750);

void func_801AD82C(EffectEntity *entity) {
    if (entity->wait == 0 || D_801ADEFC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AD86C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AD894(EffectEntity *entity) {
}

static s32 func_801AD89C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AD6D8, func_801AD750, func_801AD82C,
                                  func_801AD86C, func_801AD894 };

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

static void func_801AD95C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD970(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD984(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801AD9AC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E2EE4, func_801AD89C, 0x58, entity);
    entity->pc++;
}

static void func_801ADA04(EffectEntity *entity) {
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

static void func_801ADA64(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ADA78(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801ADAA0(EffectEntity *entity) {
    func_800B2FF8(D_801B2938, &entity->unk060[2]);
    entity->pc++;
}

static void func_801ADAE4(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801ADB0C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ADB28(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ADB30);
