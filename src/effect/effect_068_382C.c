#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_068_382C.h"
#include "effect/effect_068_34B8.h"
#include "peripherals/button_remap.h"
#include "effect/lib/step.h"
#include "battle/bc_object17.h"
#include "ui/dialog.h"
#include "effect/lib/particle.h"
#include "effect/lib/common.h"
#include "battle/bc_object9.h"
#include "peripherals/gamepad.h"
#include "psxsdk/libetc.h"

void func_801A9EDC(s32 arg0);

void func_801A9D44(s32 arg0);

void func_801A9AD0(s32 arg0);

u8 *func_801A9944(s32 arg0);

extern s32 D_801DE3D8;

s32 func_801A95DC(EffectEntity *entity);

void func_801A5C20(EffectEntity *entity);

void func_801A4038(EffectEntity *arg0, s16 arg1, s16 arg2, s16 arg3, SVECTOR *arg4);

// The shared EffectEntity has an unk048 byte array and padding at 0x64, while this task reads them as halfwords.
typedef struct {
    /** 0x00 */ u8 pad000[0x1C];
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ u8 pad024[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad02A[0x48 - 0x2A];
    /** 0x48 */ u16 unk048;
    /** 0x4A */ u16 unk04A;
    /** 0x4C */ u8 pad04C[0x64 - 0x4C];
    /** 0x64 */ u16 unk064;
    /** 0x66 */ s16 unk066;
} func_801A5820_arg0;

void func_801A541C(EffectEntity *arg0);

void func_801A53E8(EffectEntity *arg0);

void func_801A53B4(EffectEntity *arg0);

void func_801A536C(EffectEntity *arg0);

extern EffectPointSet D_801AC794;

extern EffectPointSet D_801AC28C;

extern EffectPointSet D_801AA69C;

extern EffectPointSet D_801AC104;

extern EffectPointSet D_801ABF7C;

extern EffectPointSet D_801AA2B4;

static s32 func_801A85B8(EffectEntity *entity);

void func_801A76A0(EffectEntity *entity);

void func_801A7FE8(void);

s32 func_801A7E44(void);

extern BattleEffectSlot *D_801DE344;

// EffectEntity has an SVECTOR at 0x30 and a sprite pointer at 0x70, while this task keeps a VECTOR at 0x30 and a halfword at 0x70.
typedef struct {
    /** 0x00 */ u8 pad000[0x30];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ u8 pad048[0x70 - 0x48];
    /** 0x70 */ s16 unk70;
} func_801A764C_arg0;

void func_801A6074(s16 arg0, u8 arg1);

extern BattleSpriteAnim D_801ABB3C;

extern BattleSpriteAnim D_801ABADC;

extern BattleSpriteAnim D_801ABA7C;

extern BattleSpriteAnim D_801AB844;

extern BattleSpriteAnim D_801AAEFC;

// EffectEntity has SVECTORs at 0x30 and 0x38, but this script uses 0x30 as a VECTOR.
typedef struct {
    /** 0x00 */ u8 pad000[0x1C];
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ u8 pad024[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad02A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ u8 pad040[0x46 - 0x40];
    /** 0x46 */ s16 unk46;
    /** 0x48 */ u8 pad048[0x4C - 0x48];
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad052[0x64 - 0x52];
    /** 0x64 */ s16 unk64;
} func_801A4FF0_arg0;

// The shared EffectEntity has SVECTORs at 0x30, 0x38 and 0x40, a byte array at 0x48, a sprite pointer at 0x4C and halfwords at 0x54 and 0x58, while these tasks use a VECTOR at 0x30, halfwords at 0x44, 0x46 and 0x48, and point-set pointers at 0x4C, 0x54 and 0x58.
typedef struct {
    /* 0x00 */ u8 pad000[0x1C];
    /* 0x1C */ SVECTOR pos;
    /* 0x24 */ u8 pad024[0x29 - 0x24];
    /* 0x29 */ u8 unk029;
    /* 0x2A */ u8 pad02A[0x30 - 0x2A];
    /* 0x30 */ VECTOR unk30;
    /* 0x40 */ u8 pad040[0x44 - 0x40];
    /* 0x44 */ u16 unk044;
    /* 0x46 */ u16 unk046;
    /* 0x48 */ u16 unk048;
    /* 0x4A */ u8 pad04A[0x4C - 0x4A];
    /* 0x4C */ EffectPointSet *unk04C;
    /* 0x50 */ s16 unk050;
    /* 0x52 */ u8 pad052[0x54 - 0x52];
    /* 0x54 */ EffectPointSet *unk054;
    /* 0x58 */ EffectPointSet *unk058;
    /* 0x5C */ u8 pad05C[0x66 - 0x5C];
    /* 0x66 */ s16 unk066;
    /* 0x68 */ u8 pad068[0x6A - 0x68];
    /* 0x6A */ s16 unk06A;
} func_801A4630_arg0;

static void func_801A382C(EffectEntity *entity);

extern BattleSpriteAnim D_801ACFC0;

extern BattleSpriteAnim D_801ACC9C;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 padC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 padF;
} D_801D6248_Struct;

extern D_801D6248_Struct D_801D6248[];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
} D_801AA2B0_Struct;

extern D_801AA2B0_Struct *D_801AA2B0;

s16 func_801A3940(u8 arg0);

// The shared EffectEntity has a halfword at 0x5C and bytes at 0x60, while this task reads both as words.
typedef struct {
    /* 0x00 */ u8 pad000[0x5C];
    /* 0x5C */ s32 unk05C;
    /* 0x60 */ s32 unk060;
} func_801A6FD8_arg0;

void func_801A6FD0(EffectEntity *arg0);

void func_801A6F74(EffectEntity *arg0);

void func_801A6EA4(EffectEntity *arg0);

void func_801A6E04(EffectEntity *entity);

void func_801A6DB8(EffectEntity *entity);

extern s16 D_801DE384;

static u8 func_801A9F58(u8 arg0);

extern s16 D_801DAC08;

void func_801A3E0C(EffectEntity *entity);

void func_801A52B0(EffectEntity *arg0);

void func_801A527C(EffectEntity *arg0);

void func_801A51EC(EffectEntity *arg0);

void func_801A51A8(EffectEntity *arg0);

void func_801A50EC(EffectEntity *arg0);

void func_801A50B8(EffectEntity *arg0);

void func_801A5034(EffectEntity *arg0);

void func_801A4FF0(EffectEntity *arg0);

extern u8 *D_801DE3B8[];

extern s16 D_801DABAE;

extern s16 D_801DABAC;

void func_801A8AC4(EffectEntity *arg0);

void func_801A8A5C(EffectEntity *arg0);

void func_801A8A08(EffectEntity *arg0);

void func_801A899C(EffectEntity *arg0);

void func_801A8950(EffectEntity *entity);

void func_801A87C4(EffectEntity *entity);

void func_801A5FB4(EffectEntity *arg0);

void func_801A5F80(EffectEntity *arg0);

static void func_801A5F30(EffectEntity *entity);

void func_801A5EBC(EffectEntity *arg0);

void func_801A5E14(EffectEntity *entity);

void func_801A5CD8(EffectEntity *entity);

void func_801A6A4C(EffectEntity *entity);

void func_801A6978(EffectEntity *entity);

void func_801A6864(EffectEntity *entity);

void func_801A6744(EffectEntity *entity);

void func_801A6690(EffectEntity *entity);

void func_801A65DC(EffectEntity *entity);

void func_801A64BC(EffectEntity *entity);

void func_801A63F0(EffectEntity *entity);

void func_801A6338(EffectEntity *entity);

void func_801A62D4(EffectEntity *entity);

void func_801A627C(EffectEntity *entity);

void func_801A621C(EffectEntity *entity);

static void func_801A6208(EffectEntity *entity);

void func_801A5B68(EffectEntity *entity);

void func_801A5AB0(EffectEntity *entity);

void func_801A5A1C(EffectEntity *entity);

void func_801A59B4(EffectEntity *entity);

void func_801A59A0(EffectEntity *entity);

void func_801A58E8(EffectEntity *entity);

void func_801A5894(EffectEntity *entity);

void func_801A5820(EffectEntity *entity);

void func_801A57A0(EffectEntity *entity);

void func_801A5690(EffectEntity *entity);

void func_801A871C(EffectEntity *entity);

void func_801A86E0(EffectEntity *entity);

void func_801A8658(EffectEntity *entity);

void func_801A85B0(EffectEntity *entity);

void func_801A855C(EffectEntity *entity);

void func_801A80F4(EffectEntity *entity);

void func_801A55E8(EffectEntity *entity);

void func_801A5594(EffectEntity *entity);

void func_801A54D8(EffectEntity *entity);

s32 func_801A5B70(EffectEntity *entity);

static void func_801A382C(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A385C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3940);

static D_801D6248_Struct *func_801A3A50(EffectEntity *entity) {
    s16 value = func_801A3940(entity->unk02D);

    D_801AA2B0->unk4C = value;
    return &D_801D6248[value];
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3A94);

void func_801A3C60(EffectEntity *entity) {
    entity->pos.vx = 400;
    entity->pos.vy = 192;
    entity->pos.vz = 2304;
    entity->unk04C = &D_801ACC9C;
    entity->unk052 = 31;
    entity->pc++;
}

void func_801A3C9C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->unk04C = &D_801ACFC0;
        entity->unk052 = 3;
        entity->unk050 = 0;
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A3CF8(EffectEntity *entity) {
    func_801A382C(entity);
    if (D_801DAC08 == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A3D4C(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3D54);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3E0C);

static void func_801A3FA4(SVECTOR *arg0, SVECTOR *arg1) {
    LINE_F2 *line = g_effectPrimCursor;
    u32 *ot = &D_800FA5E8->frontOT[0];

    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, arg0->vx, arg0->vy, arg1->vx, arg1->vy);
    addPrim(ot, line);
    line++;
    g_effectPrimCursor = line;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4038);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4268);

void func_801A429C(EffectEntity *entity) {
    if (entity->unk024 >= 3) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A42C8);

void func_801A43A4(EffectEntity *entity) {
    s16 value;

    entity->unk068 = (entity->unk068 + 0x200) & 0xFFF;
    value = rsin(entity->unk068) + 0x1000;
    entity->unk05E = value;
    entity->unk05E = value / 4;
    if (D_801DAC08 == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A4424(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A442C);

void func_801A4514(EffectEntity *arg0) {
    func_801A4630_arg0 *view = (func_801A4630_arg0 *)arg0;
    s16 value = -0x7F8; // The store through unk048 needs this signed temporary to load -0x7F8 instead of 0xF808.

    view->pos.vz = 0x480;
    view->unk30.vz = 0x3FF8;
    view->unk30.vy = 0x3FF8;
    view->unk30.vx = 0x3FF8;
    view->unk044 = 0x5DC;
    view->unk046 = 0x2A0;
    view->unk048 = value;
    view->unk04C = &D_801AA2B4;
    view->unk054 = &D_801ABF7C;
    view->unk058 = &D_801AC104;
    view->pos.vx = 0;
    view->pos.vy = 0;
    view->unk050 = 0x1000;
    view->unk029++;
}

void func_801A4588(EffectEntity *arg0) {
    func_801A4630_arg0 *view = (func_801A4630_arg0 *)arg0;

    view->unk050 -= 0x155;
    if (view->unk050 < 0) {
        view->unk050 = 0;
    }
    view->unk044 -= 0x7D;
    view->unk046 -= 0x38;
    view->unk044 &= 0xFFF;
    view->unk046 &= 0xFFF;
    view->unk048 = (view->unk048 + 0xAA) & 0xFFF;
    view->unk30.vx -= 0x4AA;
    if (view->unk30.vx < 0x801) {
        view->unk30.vx = 0x800;
        view->unk066 = 0xC;
        view->unk029++;
    }

    // Casting through arg0 instead of view keeps the pointer in one register for the match.
    ((func_801A4630_arg0 *)arg0)->unk30.vy = ((func_801A4630_arg0 *)arg0)->unk30.vz =
        ((func_801A4630_arg0 *)arg0)->unk30.vx;
}

void func_801A4630(EffectEntity *arg0) {
    func_801A4630_arg0 *view = (func_801A4630_arg0 *)arg0;

    view->unk048 = (view->unk048 + 0xAA) & 0xFFF;
    view->unk066--;
    if (view->unk066 <= 0) {
        view->unk029++;
    }
}

void func_801A466C(EffectEntity *arg0) {
    func_801A4630_arg0 *view = (func_801A4630_arg0 *)arg0;

    view->unk048 = (view->unk048 + 0xAA) & 0xFFF;
    view->unk06A += 0x200;
    if (view->unk06A >= 0x1000) {

        // The order of these stores is needed for the match.
        view->unk04C = &D_801AA69C;
        view->unk054 = &D_801AC28C;
        view->unk06A = 0;
        view->unk058 = &D_801AC794;
        view->unk029++;
    }
}

void func_801A46D4(EffectEntity *arg0) {
    arg0->unk06A += 0x400;
    if (arg0->unk06A >= 0x1000) {
        arg0->unk06A = 0x1000;
        arg0->pc++;
    }
}

void func_801A4710(EffectEntity *arg0) {
    func_801A4630_arg0 *view = (func_801A4630_arg0 *)arg0;

    if ((arg0->unk024 & 7) < 4) {
        view->unk048 = (view->unk048 + 0x2A) & 0xFFF;
    }
    if (D_801DAC08 == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4770(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4778);

void func_801A485C(EffectEntity *entity) {
    func_801A4FF0_arg0 *arg0 = (func_801A4FF0_arg0 *)entity;

    arg0->pos.vx = -0xF80;
    arg0->pos.vy = 0xF00;
    arg0->pos.vz = 0x7FFF;
    arg0->unk30.vx = 0x1200;
    arg0->unk30.vy = 0x1200;
    arg0->unk30.vz = 0x1200;
    arg0->unk4C = &D_801AAEFC;
    arg0->unk50 = 0x1000;
    arg0->pc++;
}

void func_801A48A8(EffectEntity *arg0) {
    arg0->unk050 -= 0x200;
    if (arg0->unk050 <= 0) {
        arg0->unk050 = 0;
        arg0->pc++;
    }
}

void func_801A48DC(EffectEntity *arg0) {
    if (D_801DABAC == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4910(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4918);

void func_801A49CC(EffectEntity *arg0) {
    func_801A4FF0_arg0 *spriteEntity = (func_801A4FF0_arg0 *)arg0;

    spriteEntity->pos.vx = -0x80;
    spriteEntity->pos.vy = -0xA0;
    spriteEntity->pos.vz = 0x480;
    spriteEntity->unk30.vx = 0x1000;
    spriteEntity->unk30.vy = 0x1000;
    spriteEntity->unk30.vz = 0x1000;
    spriteEntity->unk4C = &D_801AB844;
    spriteEntity->unk50 = 0x1000;
    spriteEntity->pc++;
}

void func_801A4A14(EffectEntity *arg0) {
    arg0->unk050 -= 0x100;
    if (arg0->unk050 <= 0) {
        arg0->unk050 = 0;
        arg0->pc++;
    }
}

void func_801A4A48(EffectEntity *arg0) {
    if (D_801DABAE == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4A7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4A84);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4B58);

void func_801A4E68(EffectEntity *entity) {
    entity->unk066--;
    if (entity->unk066 < 0) {
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A4EA4(EffectEntity *arg0) {
    func_801A4FF0_arg0 *spriteEntity = (func_801A4FF0_arg0 *)arg0;

    spriteEntity->unk30.vx += 0x300;
    if (spriteEntity->unk30.vx > spriteEntity->unk64) {
        spriteEntity->unk30.vx = spriteEntity->unk64;
    }
    if (D_801DABAE == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4EF4(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4EFC);

void func_801A4FF0(EffectEntity *entity) {
    func_801A4FF0_arg0 *arg0 = (func_801A4FF0_arg0 *)entity;

    arg0->pos.vx = -0x40;
    arg0->pos.vy = -0x58;
    arg0->pos.vz = 0x240;
    arg0->unk30.vx = 0x1000;
    arg0->unk30.vy = 0x1000;
    arg0->unk30.vz = 0x1000;
    arg0->unk4C = &D_801ABA7C;
    arg0->pc++;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5034);

void func_801A50B8(EffectEntity *arg0) {
    if (D_801DABAE == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A50EC(EffectEntity *arg0) {
}

static s32 func_801A50F4(EffectEntity *arg0) {
    EffectHandler handlers[4] = { func_801A4FF0, func_801A5034, func_801A50B8,
                                  func_801A50EC };

    handlers[arg0->pc](arg0);
    func_801A34B8(arg0);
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

void func_801A51A8(EffectEntity *entity) {
    func_801A4FF0_arg0 *arg0 = (func_801A4FF0_arg0 *)entity;

    arg0->pos.vx = -0x88;
    arg0->pos.vy = -0x3C;
    arg0->pos.vz = 0x240;
    arg0->unk30.vx = 0x1000;
    arg0->unk30.vy = 0x1000;
    arg0->unk30.vz = 0x1000;
    arg0->unk4C = &D_801ABADC;
    arg0->pc++;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A51EC);

void func_801A527C(EffectEntity *arg0) {
    if (D_801DABAE == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A52B0(EffectEntity *arg0) {
}

static s32 func_801A52B8(EffectEntity *arg0) {
    EffectHandler handlers[4] = { func_801A51A8, func_801A51EC, func_801A527C,
                                  func_801A52B0 };

    handlers[arg0->pc](arg0);
    func_801A34B8(arg0);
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

void func_801A536C(EffectEntity *arg0) {
    func_801A4FF0_arg0 *spriteEntity = (func_801A4FF0_arg0 *)arg0;

    spriteEntity->pos.vx = -0x200;
    spriteEntity->pos.vy = 0;
    spriteEntity->pos.vz = 0x6C0;
    spriteEntity->unk30.vx = 0x1000;
    spriteEntity->unk30.vy = 0x1000;
    spriteEntity->unk30.vz = 0x1000;
    spriteEntity->unk4C = &D_801ABB3C;
    spriteEntity->unk46 = 0x400;
    spriteEntity->pc++;
}

void func_801A53B4(EffectEntity *arg0) {
    arg0->unk040.pad -= 0x80;
    if (arg0->unk040.pad <= 0) {
        arg0->unk040.pad = 0;
        arg0->pc++;
    }
}

void func_801A53E8(EffectEntity *arg0) {
    if (D_801DABAE == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A541C(EffectEntity *arg0) {
}

static s32 func_801A5424(EffectEntity *arg0) {
    EffectHandler handlers[4] = { func_801A536C, func_801A53B4, func_801A53E8,
                                  func_801A541C };

    handlers[arg0->pc](arg0);
    func_801A35C0(arg0);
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

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A54D8);

void func_801A5594(EffectEntity *entity) {
    func_801A3E0C(entity);
    if (D_801DAC08 == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A55E8(EffectEntity *entity) {
}

static s32 func_801A55F0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A54D8, func_801A5594, func_801A55E8 };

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

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5690);

void func_801A57A0(EffectEntity *entity) {
    entity->pos = entity->unk018->pos;
    func_801A3E0C(entity);
    entity->unk066--;
    if (entity->unk066 < 0) {
        entity->unk066 = 4;
        entity->pc++;
    }
}

void func_801A5820(EffectEntity *entity) {
    func_801A5820_arg0 *view = (func_801A5820_arg0 *)entity;

    view->pos.vx += view->unk048;
    view->pos.vy += view->unk04A;
    view->unk064 += 0x400;
    view->unk066--;
    if (view->unk066 < 0) {
        view->pc++;
    }
    func_801A3E0C(entity);
}

void func_801A5894(EffectEntity *entity) {
    func_801A3E0C(entity);
    if (D_801DAC08 == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A58E8(EffectEntity *entity) {
}

static s32 func_801A58F0(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A5690, func_801A57A0, func_801A5820,
                                  func_801A5894, func_801A58E8 };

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

void func_801A59A0(EffectEntity *entity) {
    entity->pc++;
    entity->unk066 = 0;
}

void func_801A59B4(EffectEntity *entity) {
    SVECTOR point;

    entity->unk066 += 4;
    if (entity->unk066 >= 0x18) {
        entity->unk066 = 0x18;
        entity->pc++;
    }
    func_801A4038(entity, 0x30, 0x600, entity->unk066, &point);
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5A1C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5AB0);

void func_801A5B68(EffectEntity *entity) {
}

s32 func_801A5B70(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A59A0, func_801A59B4, func_801A5A1C,
                                  func_801A5AB0, func_801A5B68 };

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

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5C20);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5CD8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5E14);

void func_801A5EBC(EffectEntity *arg0) {
    arg0->unk066 -= 2;
    if (arg0->unk066 > 0) {
        SVECTOR point;

        func_801A4038(arg0, arg0->unk066, 0, 0x20, &point);
        func_801A5C20(arg0);
    } else {
        arg0->pc++;
    }
}

static void func_801A5F30(EffectEntity *entity) {
    effectSpawnTask(&D_801DB7F8, func_801A5B70, 0x78, entity);
    entity->pc++;
}

void func_801A5F80(EffectEntity *arg0) {
    if (D_801DAC08 == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A5FB4(EffectEntity *arg0) {
}

static s32 func_801A5FBC(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A5CD8, func_801A5E14, func_801A5EBC, func_801A5F30,
        func_801A5F80, func_801A5FB4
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

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6074);

static void func_801A6208(EffectEntity *entity) {
    entity->pc++;
}

void func_801A621C(EffectEntity *entity) {
    entity->unk06E += 8;
    if (entity->unk06E >= 0x80) {
        entity->unk06E = 0x80;
        entity->pc++;
    }
    func_801A6074(entity->unk024, entity->unk06E);
}

void func_801A627C(EffectEntity *entity) {
    func_801A6074(entity->unk024, entity->unk06E);
    if (D_801DABAC == 1) {
        entity->pc++;
    }
}

void func_801A62D4(EffectEntity *entity) {
    entity->unk06E -= 8;
    if (entity->unk06E <= 0) {
        entity->unk06E = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    func_801A6074(entity->unk024, entity->unk06E);
}

void func_801A6338(EffectEntity *entity) {
}

static s32 func_801A6340(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A6208, func_801A621C, func_801A627C,
                                  func_801A62D4, func_801A6338 };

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

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A63F0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A64BC);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A65DC);

void func_801A6690(EffectEntity *entity) {
}

static s32 func_801A6698(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A63F0, func_801A64BC, func_801A65DC,
                                  func_801A6690 };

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

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6744);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6864);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6978);

void func_801A6A4C(EffectEntity *entity) {
}

static s32 func_801A6A54(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A6744, func_801A6864, func_801A6978,
                                  func_801A6A4C };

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

void func_801A6B00(EffectEntity *entity) {
    D_801DE384 = 0;
    entity->unk06A = func_801A9F58(entity->unk02D);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6B4C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6BEC);

void func_801A6C84(EffectEntity *arg0) {
    closeDialogInstant(1);
    setDialogMessage(1, NULL);
    D_801DE384 = 1;
    arg0->flags |= EFFECT_FLAG_STOP;
    arg0->pc++;
}

void func_801A6CE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6CE8);

void func_801A6DB8(EffectEntity *entity) {
    D_801DE384 = 0;
    entity->unk06A = func_801A9F58(entity->unk02D);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6E04);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6EA4);

void func_801A6F74(EffectEntity *arg0) {
    closeDialogInstant(1);
    setDialogMessage(1, NULL);
    D_801DE384 = 1;
    arg0->flags |= EFFECT_FLAG_STOP;
    arg0->pc++;
}

void func_801A6FD0(EffectEntity *arg0) {
}

s32 func_801A6FD8(EffectEntity *arg0) {
    EffectHandler handlers[5] = { func_801A6DB8, func_801A6E04, func_801A6EA4,
                                  func_801A6F74, func_801A6FD0 };
    func_801A6FD8_arg0 *view = (func_801A6FD8_arg0 *)arg0;

    view->unk060 = view->unk05C;
    view->unk05C = applyButtonRemapTranslation(GetPressedButtons(0, 0));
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

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A70A8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A752C);

static void func_801A764C(EffectEntity *entity) {
    func_801A764C_arg0 *arg0 = (func_801A764C_arg0 *)entity;

    // The copy spans unkC, facing, unk10 and pad12 as one SVECTOR; the shared slot has four fields there.
    SVECTOR *angles = (SVECTOR *)&D_801DE344->unkC;

    arg0->unk70 = 0;
    *angles = D_801AA2B0->unk20;
    arg0->unk30.vx = 0x1000;
    arg0->unk30.vy = 0x1000;
    arg0->unk30.vz = 0x1000;
    arg0->unk40.vx = 0;
    arg0->unk40.vy = 0;
    arg0->unk40.vz = 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A76A0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A7DDC);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A7E44);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A7FE8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A80F4);

void func_801A855C(EffectEntity *entity) {
    if (func_801A7E44() == 1) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    func_801A7FE8();
}

void func_801A85B0(EffectEntity *entity) {
}

static s32 func_801A85B8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A80F4, func_801A855C, func_801A85B0 };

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

void func_801A8658(EffectEntity *entity) {
    D_800E3D78 = D_800E3D88;
    D_800E3D70 = D_800E3D80;
    D_800FA500 = D_800F02EA;
    entity->unk066 = 1;
    entity->pc++;
}

void func_801A86E0(EffectEntity *entity) {
    entity->unk066--;
    if (entity->unk066 <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A871C(EffectEntity *entity) {
}

static s32 func_801A8724(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8658, func_801A86E0, func_801A871C };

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

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A87C4);

void func_801A8950(EffectEntity *entity) {
    func_801A76A0(entity);
    if (D_801DE384 == 1) {
        entity->pc++;
    }
}

void func_801A899C(EffectEntity *arg0) {
    func_801A76A0(arg0);
    if (applyButtonRemapTranslation(GetPressedButtons(0, 0)) & PADRup) {
        D_801DABAC = 1;
        D_801DABAE = 1;
        arg0->unk066 = 18;
        arg0->pc++;
    }
}

void func_801A8A08(EffectEntity *arg0) {
    func_801A76A0(arg0);
    arg0->unk066--;
    if (arg0->unk066 <= 0) {
        arg0->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8A5C);

void func_801A8AC4(EffectEntity *arg0) {
}

static s32 func_801A8ACC(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A87C4, func_801A8950, func_801A899C, func_801A8A08,
        func_801A8A5C, func_801A8AC4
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

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8B84);

void func_801A8C3C(EffectEntity *arg0) {
    arg0->unk066--;
    if (arg0->unk066 < 0) {
        effectSpawnTask(&D_801DB7F8, func_801A6698, 0x78, arg0);
        arg0->unk066 = 0x10;
        arg0->pc++;
    }
}

void func_801A8CA8(EffectEntity *arg0) {
    arg0->unk066--;
    if (arg0->unk066 < 0) {
        effectSpawnTask(&D_801DB7F8, func_801A6340, 0x78, arg0);
        arg0->unk066 = 0x20;
        arg0->pc++;
    }
}

void func_801A8D14(EffectEntity *entity) {
    entity->unk066--;
    if (entity->unk066 < 0) {
        D_801DAC08 = 0;
        entity->pc++;
    }
}

void func_801A8D4C(EffectEntity *entity) {
    EffectEntity *task = effectSpawnTask(&D_801DB7F8, func_801A85B8, 0x78, entity);

    task->unk068 = 1;
    entity->unk066 = 8;
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8DA8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8E50);

void func_801A8F64(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A8F94(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8F9C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9064);

void func_801A9120(EffectEntity *arg0) {
    arg0->unk066--;
    if (arg0->unk066 < 0) {
        effectSpawnTask(&D_801DE2E8, func_801A5424, 0x6C, arg0);
        arg0->unk066 = 8;
        arg0->pc++;
    }
}

void func_801A918C(EffectEntity *arg0) {
    arg0->unk066--;
    if (arg0->unk066 < 0) {
        effectSpawnTask(&D_801DB7F8, func_801A6FD8, 0x78, arg0);
        effectSpawnTask(&D_801DE2E8, func_801A52B8, 0x6C, arg0);
        arg0->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9210);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A92F4);

void func_801A93EC(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A941C(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9424);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A94E8);

void func_801A9554(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->unk010->unk063 = 0;
        func_800BFE1C(arg0->animSet->anims[arg0->unk02A].parts);
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A95D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A95DC);

static void func_801A96C4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A96D8(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DAE88, func_801A95DC, 0x58, entity);
    func_800BD594();
    func_800D056C(0);
    entity->pc++;
}

static void func_801A9740(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

void func_801A9790(EffectEntity *arg0) {
    if (arg0->unk05E == 0) {
        func_800D056C(1);
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A97E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A97EC);

static s32 func_801A9938(s32 arg0, s32 arg1) {
    return (arg0 & 0xFFFF) + arg1;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9944);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9AD0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9C3C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9D44);

void func_801A9EDC(s32 arg0) {
    if (arg0 < 3) {
        return;
    }
    if (D_800EE9E8.subEntries[arg0 - 3].unk10 != 0) {
        D_801DE3B8[D_801DE3D8++] = &D_800EE9E8.subEntries[arg0 - 3].unk10;
    }
}

static u8 func_801A9F58(u8 arg0) {
    u8 *text;

    D_801DE3D8 = 0;
    text = func_801A9944(arg0);
    D_801DE3B8[D_801DE3D8++] = text;
    func_801A9AD0(arg0);
    func_801A9D44(arg0);
    func_801A9EDC(arg0);
    return D_801DE3D8;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9FD0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801AA00C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801AA040);

static u8 func_801AA054(s32 arg0) {
    return D_800ED148.entities[arg0 & 0xFF].comFileId;
}

u8 *func_801AA084(s32 arg0, s32 arg1) {
    return D_801DE3B8[arg1 & 0xFF];
}
