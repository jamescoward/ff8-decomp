/**
 * @file effect_040_382C.c
 * @brief Scan
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object17.h"
#include "ui/dialog.h"
#include "effect/lib/entity.h"
#include "effect/lib/particle.h"
#include "effect/lib/step.h"
#include "effect/lib/common.h"
#include "effect/effect_040_382C.h"
#include "peripherals/button_remap.h"
#include "peripherals/gamepad.h"
#include "psxsdk/libetc.h"
#include "effect/effect_040_34B8.h"

#define D_801D7010_UNK0_7FFF 0x7FFF

void func_801A541C(EffectEntity *arg0);

void func_801A53E8(EffectEntity *arg0);

void func_801A53B4(EffectEntity *arg0);

void func_801A536C(EffectEntity *arg0);

void func_801A6FD0(EffectEntity *arg0);

void func_801A6F74(EffectEntity *arg0);

void func_801A6EA4(EffectEntity *arg0);

void func_801A6E04(EffectEntity *entity);

void func_801A6DB8(EffectEntity *entity);

void func_801A52B0(EffectEntity *arg0);

void func_801A527C(EffectEntity *arg0);

void func_801A50EC(EffectEntity *arg0);

void func_801A50B8(EffectEntity *arg0);

void func_801A5034(EffectEntity *arg0);

void func_801A4B58(EffectEntity *arg0);

extern s16 D_801DAC1E;

extern s16 D_801DAC78;

extern u8 *D_801DE428[];

extern s32 D_801DE448;

extern s32 D_801DE398[];

extern u32 D_801DE3B8[];

extern CVECTOR D_801DE3D8[];

extern s16 D_801DAC1C;

extern s16 D_801DE3F4;

extern BattleSpriteAnim D_801AAE74;

extern BattleSpriteAnim D_801AAEF0;

extern BattleSpriteAnim D_801AAF6C;

extern BattleSpriteAnim D_801ABAEC;

extern BattleSpriteAnim D_801ACD0C;

extern BattleSpriteAnim D_801AD030;

extern BattleSpriteAnim D_801ABB4C;

extern BattleSpriteAnim D_801ABBAC;

extern BattleSpriteAnim D_801AB8B4;

extern EffectPointSet D_801AA324;

extern EffectPointSet D_801AA70C;

extern EffectPointSet D_801ABFEC;

extern EffectPointSet D_801AC174;

extern EffectPointSet D_801AC2FC;

extern EffectPointSet D_801AC804;

extern u16 D_801D7068[];

extern u8 D_801D71A8[];

extern u8 D_801D6E90[];

extern u8 D_801D6EC0[];

extern u8 D_801D6EF0[];

extern u8 D_801D6F20[];

void func_801A3E0C(EffectEntity *entity);

void func_801A4268(EffectEntity *arg0);

void func_801A485C(EffectEntity *arg0);

void func_801A48A8(EffectEntity *arg0);

void func_801A49CC(EffectEntity *arg0);

void func_801A8F94(EffectEntity *arg0);

s32 func_801A8FCC(EffectEntity *arg0);

void func_801A8BB4(EffectEntity *arg0);

void func_801A8DD8(EffectEntity *entity);

void func_801A8E80(EffectEntity *entity);

void func_801A8AF4(EffectEntity *arg0);

void func_801A8A8C(EffectEntity *arg0);

void func_801A8A38(EffectEntity *arg0);

static void func_801A89CC(EffectEntity *arg0);

void func_801A87F4(EffectEntity *entity);

void func_801A7DDC(void);

void func_801A76A0(EffectEntity *entity);

void func_801A5FB4(EffectEntity *arg0);

void func_801A5F80(EffectEntity *arg0);

static void func_801A5F30(EffectEntity *entity);

void func_801A5EBC(EffectEntity *arg0);

void func_801A5E14(EffectEntity *arg0);

void func_801A5CD8(EffectEntity *entity);

void func_801A5C20(EffectEntity *entity);

void func_801A6A4C(EffectEntity *entity);

void func_801A6BEC(EffectEntity *arg0);

void func_801A6978(EffectEntity *entity);

void func_801A6864(EffectEntity *entity);

void func_801A6744(EffectEntity *entity);

void func_801A6690(EffectEntity *entity);

void func_801A65DC(EffectEntity *entity);

void func_801A64BC(EffectEntity *entity);

void func_801A63F0(EffectEntity *entity);

void func_801A6338(EffectEntity *entity);

void func_801A62D4(EffectEntity *entity);

static void func_801A627C(EffectEntity *entity);

static void func_801A621C(EffectEntity *entity);

void func_801A6074(s16 arg0, u8 arg1);

static void func_801A6208(EffectEntity *entity);

static void func_801A764C(EffectEntity *entity);

void func_801A5B68(EffectEntity *entity);

void func_801A5AB0(EffectEntity *entity);

void func_801A5A1C(EffectEntity *entity);

void func_801A59B4(EffectEntity *entity);

s32 func_801A3D54(EffectEntity *entity);

void func_801A385C(EffectEntity *entity, s16 arg1);

void func_801A4038(EffectEntity *arg0, s16 arg1, s16 arg2, s16 arg3, SVECTOR *arg4);

static void func_801A3FA4(SVECTOR *arg0, SVECTOR *arg1);

void func_801A59A0(EffectEntity *entity);

void func_801A58E8(EffectEntity *entity);

void func_801A5894(EffectEntity *entity);

void func_801A5820(EffectEntity *entity);

void func_801A57A0(EffectEntity *entity);

void func_801A5690(EffectEntity *entity);

void func_801A874C(EffectEntity *entity);

void func_801A8710(EffectEntity *entity);

void func_801A8688(EffectEntity *entity);

void func_801A85E0(EffectEntity *entity);

void func_801A858C(EffectEntity *entity);

s32 func_801A7E74(void);

void func_801A8018(void);

void func_801A8124(EffectEntity *entity);

void func_801A55E8(EffectEntity *entity);

void func_801A5594(EffectEntity *entity);

void func_801A54D8(EffectEntity *entity);

s32 func_801A5B70(EffectEntity *entity);

void func_801A9518(EffectEntity *entity);

s32 func_801A964C(EffectEntity *entity);

s32 func_801A4EFC(EffectEntity *arg0);

s32 func_801A52B8(EffectEntity *arg0);

s32 func_801A5424(EffectEntity *arg0);

s32 func_801A6FD8(EffectEntity *arg0);

s32 func_801A4A84(EffectEntity *arg0);

u8 *func_801A99B4(s32 arg0);

void func_801A9B40(s32 arg0);

void func_801A9DB4(s32 arg0);

void func_801A9F4C(s32 arg0);

static u8 func_801A9FC8(u8 arg0);

static u8 *func_801AA0F4(u8 arg0, u8 arg1);

static u8 *func_801A99A8(s32 arg0, u8 *arg1);

static u8 *func_801AA040(s32 arg0);

// The shared EffectEntity has a halfword at 0x5C and bytes at 0x60, while this task reads both as words.
typedef struct {
    /* 0x00 */ u8 pad000[0x5C];
    /* 0x5C */ s32 unk05C;
    /* 0x60 */ s32 unk060;
} func_801A6CE8_arg0;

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

// EffectEntity has an SVECTOR at 0x30 and a sprite pointer at 0x70, while this task keeps a VECTOR at 0x30 and a halfword at 0x70.
typedef struct {
    /** 0x00 */ u8 pad000[0x30];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ u8 pad048[0x70 - 0x48];
    /** 0x70 */ s16 unk70;
} func_801A764C_arg0;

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

// The spawned script uses 0x60 and 0x62 as halfwords where EffectEntity has a byte array.
typedef struct {
    /** 0x00 */ u8 pad000[0x60];
    /** 0x60 */ s16 unk060;
    /** 0x62 */ s16 unk062;
} func_801A5034_arg0;

// The shared EffectEntity has an SVECTOR at 0x30, while this task stores words at 0x30 and 0x34.
typedef struct {
    /* 0x00 */ u8 pad000[0x1C];
    /* 0x1C */ SVECTOR pos;
    /* 0x24 */ s16 unk024;
    /* 0x26 */ u16 flags;
    /* 0x28 */ u8 wait;
    /* 0x29 */ u8 pc;
    /* 0x2A */ u8 pad02A[0x30 - 0x2A];
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u8 pad038[0x5C - 0x38];
    /* 0x5C */ s16 unk05C;
    /* 0x5E */ s16 unk05E;
} func_801A42C8_arg0;

// The shared EffectEntity has halfwords at 0x50 and padding at 0x64, while this task keeps a pointer at 0x50 and a halfword at 0x64.
typedef struct {
    /** 0x00 */ u8 pad000[0x1C];
    /** 0x1C */ s16 unk01C;
    /** 0x1E */ s16 unk01E;
    /** 0x20 */ u8 pad020[0x29 - 0x20];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad02A[0x50 - 0x2A];
    /** 0x50 */ u8 *unk050;
    /** 0x54 */ u8 pad054[0x64 - 0x54];
    /** 0x64 */ s16 unk064;
    /** 0x66 */ u8 pad066[0x74 - 0x66];
    /** 0x74 */ s16 unk074;
} func_801A54D8_arg0;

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
} D_801AA320_Struct;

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
} D_801D62B8_Struct;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
} D_801D7010_Struct;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} D_801D6D60_Struct;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
} D_801D6DA8_Struct;

extern D_801AA320_Struct *D_801AA320;
extern BattleEffectSlot *D_801DE3B4;
extern D_801D62B8_Struct D_801D62B8[];
extern D_801D7010_Struct D_801D7010[];
extern D_801D6D60_Struct D_801D6D60[];
extern D_801D6DA8_Struct D_801D6DA8[];
extern u16 D_801D6D18[];
extern u16 D_801D6D3C[];

s16 func_801A3940(u8 arg0);

void func_801A3A94(u8 arg0);

void func_801A9454(EffectEntity *arg0);

static D_801D62B8_Struct *func_801A3A50(EffectEntity *entity);

static void func_801A382C(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

void func_801A385C(EffectEntity *arg0, s16 arg1) {
    MATRIX mtx;
    VECTOR scale;
    BattleSpritePrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    scale.vz = arg1;
    scale.vy = arg1;
    scale.vx = arg1;
    effectMatrixIdentity(&mtx);
    ScaleMatrix(&mtx, &scale);
    mtx.t[0] = arg0->pos.vx;
    mtx.t[1] = arg0->pos.vy;
    mtx.t[2] = arg0->pos.vz;
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->anim = arg0->unk04C;
    prim->frame = arg0->unk050;
    prim->flags = 0;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A3940);

static D_801D62B8_Struct *func_801A3A50(EffectEntity *entity) {
    s16 value = func_801A3940(entity->unk02D);

    D_801AA320->unk4C = value;
    return &D_801D62B8[value];
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A3A94);

void func_801A3C60(EffectEntity *entity) {
    entity->pos.vx = 400;
    entity->pos.vy = 192;
    entity->pos.vz = 2304;
    entity->unk04C = &D_801ACD0C;
    entity->unk052 = 31;
    entity->pc++;
}

void func_801A3C9C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->unk04C = &D_801AD030;
        entity->unk052 = 3;
        entity->unk050 = 0;
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A3CF8(EffectEntity *entity) {
    func_801A382C(entity);
    if (D_801DAC78 == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A3D4C(EffectEntity *entity) {
}

s32 func_801A3D54(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A3C60, func_801A3C9C, func_801A3CF8, func_801A3D4C };

    handlers[entity->pc](entity);
    func_801A385C(entity, 0x400);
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

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A3E0C);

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

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A4038);

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A4268);

void func_801A429C(EffectEntity *entity) {
    if (entity->unk024 >= 3) {
        entity->pc++;
    }
}

void func_801A42C8(EffectEntity *arg0) {
    func_801A42C8_arg0 *view = (func_801A42C8_arg0 *)arg0;

    view->flags &= ~EFFECT_FLAG_DONE;
    view->pos.vx = D_801D6D60[view->unk024].unk0 - 0x3C;
    view->pos.vy = D_801D6D60[view->unk024].unk2 + 0x3C;
    view->unk30 = D_801D6DA8[view->unk024].unk0;
    view->unk34 = D_801D6DA8[view->unk024].unk2;
    view->unk05C = D_801D6D18[view->unk024];
    view->unk05E = D_801D6D3C[view->unk024];
    if (view->unk024 >= 0x11) {
        view->pc++;
    }
}

void func_801A43A4(EffectEntity *entity) {
    s16 value;

    entity->unk068 = (entity->unk068 + 0x200) & 0xFFF;
    value = rsin(entity->unk068) + 0x1000;
    entity->unk05E = value;
    entity->unk05E = value / 4;
    if (D_801DAC78 == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A4424(EffectEntity *arg0) {
}

s32 func_801A442C(EffectEntity *arg0) {
    EffectHandler handlers[5] = { func_801A4268, func_801A429C, func_801A42C8,
                                  func_801A43A4, func_801A4424 };

    handlers[arg0->pc](arg0);
    arg0->unk04C = &D_801AAE74;
    arg0->unk050 = arg0->unk05C;
    func_801A34B8(arg0);
    arg0->unk04C = &D_801AAEF0;
    arg0->unk050 = arg0->unk05E;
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
    view->unk04C = &D_801AA324;
    view->unk054 = &D_801ABFEC;
    view->unk058 = &D_801AC174;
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
        view->unk04C = &D_801AA70C;
        view->unk054 = &D_801AC2FC;
        view->unk06A = 0;
        view->unk058 = &D_801AC804;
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
    if (D_801DAC78 == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4770(EffectEntity *arg0) {
}

s32 func_801A4778(EffectEntity *arg0) {
    func_801A4630_arg0 *view = (func_801A4630_arg0 *)arg0;
    EffectHandler handlers[7] = { func_801A4514, func_801A4588, func_801A4630,
                                  func_801A466C, func_801A46D4, func_801A4710,
                                  func_801A4770 };

    handlers[arg0->pc](arg0);
    func_801A36C8(view->unk054, view->unk058, view->unk04C, view->unk06A);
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

void func_801A485C(EffectEntity *entity) {
    func_801A4FF0_arg0 *arg0 = (func_801A4FF0_arg0 *)entity;

    arg0->pos.vx = -0xF80;
    arg0->pos.vy = 0xF00;
    arg0->pos.vz = 0x7FFF;
    arg0->unk30.vx = 0x1200;
    arg0->unk30.vy = 0x1200;
    arg0->unk30.vz = 0x1200;
    arg0->unk4C = &D_801AAF6C;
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
    if (D_801DAC1C == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4910(EffectEntity *arg0) {
}

static s32 func_801A4918(EffectEntity *arg0) {
    EffectHandler handlers[4] = { func_801A485C, func_801A48A8, func_801A48DC,
                                  func_801A4910 };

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

void func_801A49CC(EffectEntity *arg0) {
    func_801A4FF0_arg0 *spriteEntity = (func_801A4FF0_arg0 *)arg0;

    spriteEntity->pos.vx = -0x80;
    spriteEntity->pos.vy = -0xA0;
    spriteEntity->pos.vz = 0x480;
    spriteEntity->unk30.vx = 0x1000;
    spriteEntity->unk30.vy = 0x1000;
    spriteEntity->unk30.vz = 0x1000;
    spriteEntity->unk4C = &D_801AB8B4;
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
    if (D_801DAC1E == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4A7C(EffectEntity *arg0) {
}

s32 func_801A4A84(EffectEntity *arg0) {
    EffectHandler handlers[4] = { func_801A49CC, func_801A4A14, func_801A4A48,
                                  func_801A4A7C };

    handlers[arg0->pc](arg0);
    arg0->unk040.pad = (arg0->unk040.pad + 0xC0) & 0xFFF;
    arg0->unk040.vz = (arg0->unk040.vz + 0x60) & 0xFFF;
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

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A4B58);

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
    if (D_801DAC1E == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4EF4(EffectEntity *arg0) {
}

s32 func_801A4EFC(EffectEntity *arg0) {
    EffectHandler handlers[4] = { func_801A4B58, func_801A4E68,
                                  func_801A4EA4, func_801A4EF4 };
    s16 value;

    handlers[arg0->pc](arg0);
    arg0->unk068 = (arg0->unk068 + 0x100) & 0xFFF;
    value = rsin(arg0->unk068) + 0x1000;
    arg0->unk050 = value / 6;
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

void func_801A4FF0(EffectEntity *entity) {
    func_801A4FF0_arg0 *arg0 = (func_801A4FF0_arg0 *)entity;

    arg0->pos.vx = -0x40;
    arg0->pos.vy = -0x58;
    arg0->pos.vz = 0x240;
    arg0->unk30.vx = 0x1000;
    arg0->unk30.vy = 0x1000;
    arg0->unk30.vz = 0x1000;
    arg0->unk4C = &D_801ABAEC;
    arg0->pc++;
}

void func_801A5034(EffectEntity *arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        func_801A5034_arg0 *task = effectSpawnTask(&D_801DE358, func_801A4EFC, 0x6C, arg0);

        task->unk062 = i;
        task->unk060 = 0;
    }
    arg0->pc++;
}

void func_801A50B8(EffectEntity *arg0) {
    if (D_801DAC1E == 1) {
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
    arg0->unk4C = &D_801ABB4C;
    arg0->pc++;
}

void func_801A51EC(EffectEntity *arg0) {
    s32 i;

    for (i = 1; i < 8; i++) {
        func_801A5034_arg0 *task = effectSpawnTask(&D_801DE358, func_801A4EFC, 0x6C, arg0);

        task->unk062 = i;
        task->unk060 = 1;
    }
    arg0->pc++;
}

void func_801A527C(EffectEntity *arg0) {
    if (D_801DAC1E == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A52B0(EffectEntity *arg0) {
}

s32 func_801A52B8(EffectEntity *arg0) {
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
    spriteEntity->unk4C = &D_801ABBAC;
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
    if (D_801DAC1E == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A541C(EffectEntity *arg0) {
}

s32 func_801A5424(EffectEntity *arg0) {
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

void func_801A54D8(EffectEntity *arg0) {
    func_801A54D8_arg0 *view = (func_801A54D8_arg0 *)arg0;

    switch (view->unk074) {
    case 0:
        view->unk050 = D_801D6E90;
        view->unk01C = -0x90;
        view->unk01E = -0x60;
        break;
    case 1:
        view->unk050 = D_801D6EC0;
        view->unk01C = 0x90;
        view->unk01E = -0x60;
        break;
    case 2:
        view->unk050 = D_801D6EF0;
        view->unk01C = -0x90;
        view->unk01E = 0x60;
        break;
    case 3:
        view->unk050 = D_801D6F20;
        view->unk01C = 0x90;
        view->unk01E = 0x60;
        break;
    }
    view->unk064 = 0x1000;
    view->pc++;
}

void func_801A5594(EffectEntity *entity) {
    func_801A3E0C(entity);
    if (D_801DAC78 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A5690);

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
    if (D_801DAC78 == 0) {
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

void func_801A5A1C(EffectEntity *entity) {
    SVECTOR point;
    SVECTOR point2;

    func_801A4038(entity, 0x30, 0x600, entity->unk066, &point);
    point2.vx = point.vx + 0x18;
    point2.vy = point.vy + 0x18;
    func_801A3FA4(&point, &point2);
    effectSpawnTask(&D_801DDAD8, func_801A3D54, 0x58, entity);
    entity->pc++;
}

void func_801A5AB0(EffectEntity *entity) {
    SVECTOR point;
    SVECTOR point2;
    SVECTOR point3;

    func_801A4038(entity, 0x30, 0x600, entity->unk066, &point);
    point2.vx = point.vx + 0x18;
    point2.vy = point.vy + 0x18;
    func_801A3FA4(&point, &point2);
    point3.vx = point2.vx + 0x58;
    point3.vy = point2.vy;
    func_801A3FA4(&point2, &point3);
    if (D_801DAC78 == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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

void func_801A5C20(EffectEntity *entity) {
    SVECTOR point;
    SVECTOR point2;

    point.vx = entity->pos.vx + 160;
    point.vy = entity->pos.vy + 108;
    point2.vx = 16;
    point2.vy = 12;
    func_801A3FA4(&point, &point2);
    point2.vx = 304;
    point2.vy = 12;
    func_801A3FA4(&point, &point2);
    point2.vx = 16;
    point2.vy = 204;
    func_801A3FA4(&point, &point2);
    point2.vx = 304;
    point2.vy = 204;
    func_801A3FA4(&point, &point2);
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A5CD8);

void func_801A5E14(EffectEntity *arg0) {
    SVECTOR point;

    if (D_801D7010[arg0->unk024].unk0 == D_801D7010_UNK0_7FFF) {
        arg0->unk066 = 0;
        arg0->pc++;
    } else {
        arg0->pos.vx = D_801D7010[arg0->unk024].unk0;
        arg0->pos.vy = D_801D7010[arg0->unk024].unk2;
    }
    func_801A4038(arg0, 8, 0, 0x20, &point);
    func_801A5C20(arg0);
    arg0->unk066 = 8;
}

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
    effectSpawnTask(&D_801DB868, func_801A5B70, 0x78, entity);
    entity->pc++;
}

void func_801A5F80(EffectEntity *arg0) {
    if (D_801DAC78 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A6074);

static void func_801A6208(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A621C(EffectEntity *entity) {
    entity->unk06E += 8;
    if (entity->unk06E >= 0x80) {
        entity->unk06E = 0x80;
        entity->pc++;
    }
    func_801A6074(entity->unk024, entity->unk06E);
}

static void func_801A627C(EffectEntity *entity) {
    func_801A6074(entity->unk024, entity->unk06E);
    if (D_801DAC1C == 1) {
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

void func_801A63F0(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = 0;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        D_801DE3B8[i] = D_800EF2D0[i].flags;
        D_801DE3D8[i] = D_800EF2D0[i].unk028.cv;
        if (D_801DE398[i] == 0) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK800;
        }
    }
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A64BC);

void func_801A65DC(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_801DE398[i] == 1) {
            // The order of these stores is needed for the match.
            D_800EF2D0[i].unk028.cv.b = 0x80;
            D_800EF2D0[i].unk028.cv.g = 0x80;
            D_800EF2D0[i].unk028.cv.r = 0x80;
            D_800EF2D0[i].unk028.cv.cd = 0;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK20;
        } else {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK04;
        }
    }
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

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

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A6744);

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A6864);

void func_801A6978(EffectEntity *entity) {
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_801DE398[i] == 0) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK800;
            D_800EF2D0[i].flags |= D_801DE3B8[i] & BATTLE_SLOT_FLAG_UNK800;
            D_800EF2D0[i].unk028.cv.r = D_800E3D10.r;
            D_800EF2D0[i].unk028.cv.g = D_800E3D10.g;
            D_800EF2D0[i].unk028.cv.b = D_800E3D10.b;
        } else {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK20;
            D_800EF2D0[i].flags |= D_801DE3B8[i] & BATTLE_SLOT_FLAG_UNK20;
        }
    }
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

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
    D_801DE3F4 = 0;
    entity->unk06A = func_801A9FC8(entity->unk02D);
    entity->pc++;
}

void func_801A6B4C(EffectEntity *entity) {
    RECT rect;

    setRECT(&rect, 16, 180, 296, 28);
    setDialogMessage(1, func_801AA0F4(entity->unk02D, entity->unk06C));
    setDialogEntityType(1, 0);
    setDialogRect(1, &rect);
    setDialogTextSpeed(1, 0);
    openDialogInstant(1);
    entity->unk066 = 45;
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A6BEC);

void func_801A6C84(EffectEntity *arg0) {
    closeDialogInstant(1);
    setDialogMessage(1, NULL);
    D_801DE3F4 = 1;
    arg0->flags |= EFFECT_FLAG_STOP;
    arg0->pc++;
}

void func_801A6CE0(EffectEntity *arg0) {
}

s32 func_801A6CE8(EffectEntity *arg0) {
    EffectHandler handlers[5] = { func_801A6B00, func_801A6B4C, func_801A6BEC,
                                  func_801A6C84, func_801A6CE0 };
    func_801A6CE8_arg0 *view = (func_801A6CE8_arg0 *)arg0;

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

void func_801A6DB8(EffectEntity *entity) {
    D_801DE3F4 = 0;
    entity->unk06A = func_801A9FC8(entity->unk02D);
    entity->pc++;
}

void func_801A6E04(EffectEntity *entity) {
    RECT rect;

    setRECT(&rect, 16, 180, 296, 28);
    setDialogMessage(1, func_801AA0F4(entity->unk02D, entity->unk06C));
    setDialogEntityType(1, 0);
    setDialogRect(1, &rect);
    setDialogTextSpeed(1, 0);
    openDialogInstant(1);
    entity->unk066 = 45;
    entity->pc++;
}

void func_801A6EA4(EffectEntity *arg0) {
    // The button words at 0x5C and 0x60 overlap smaller fields that other tasks keep in EffectEntity.
    func_801A6CE8_arg0 *view = (func_801A6CE8_arg0 *)arg0;

    if (view->unk05C & PADRup) {
        arg0->pc++;
    } else if (!(view->unk060 & PADRdown) && (view->unk05C & PADRdown)) {
        // The same block follows twice because joining the two conditions with || doesn't match.
        if (++arg0->unk06C >= arg0->unk06A) {
            arg0->pc++;
        } else {
            arg0->pc--;
        }
    } else if (--arg0->unk066 <= 0) {
        if (++arg0->unk06C >= arg0->unk06A) {
            arg0->pc++;
        } else {
            arg0->pc--;
        }
    }
}

void func_801A6F74(EffectEntity *arg0) {
    closeDialogInstant(1);
    setDialogMessage(1, NULL);
    D_801DE3F4 = 1;
    arg0->flags |= EFFECT_FLAG_STOP;
    arg0->pc++;
}

void func_801A6FD0(EffectEntity *arg0) {
}

s32 func_801A6FD8(EffectEntity *arg0) {
    EffectHandler handlers[5] = { func_801A6DB8, func_801A6E04, func_801A6EA4,
                                  func_801A6F74, func_801A6FD0 };
    func_801A6CE8_arg0 *view = (func_801A6CE8_arg0 *)arg0;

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

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A70A8);

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A752C);

static void func_801A764C(EffectEntity *entity) {
    func_801A764C_arg0 *arg0 = (func_801A764C_arg0 *)entity;
    // The copy spans unkC, facing, unk10 and pad12 as one SVECTOR; the shared slot has four fields there.
    SVECTOR *angles = (SVECTOR *)&D_801DE3B4->unkC;

    arg0->unk70 = 0;
    *angles = D_801AA320->unk20;
    arg0->unk30.vx = 0x1000;
    arg0->unk30.vy = 0x1000;
    arg0->unk30.vz = 0x1000;
    arg0->unk40.vx = 0;
    arg0->unk40.vy = 0;
    arg0->unk40.vz = 0;
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A76A0);

void func_801A7DDC(void) {
    BattleEffectSlot *slot;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        if (D_801DE398[i] == 1) {
            // The copy spans unkC, facing, unk10 and pad12 as one SVECTOR; the shared slot has four fields there.
            *(SVECTOR *)&slot->unkC = D_801AA320->unk20;
            slot->pos = D_801AA320->unk28;
            slot->unk030 = NULL;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A7E74);

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A8018);

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A8124);

void func_801A858C(EffectEntity *entity) {
    if (func_801A7E74() == 1) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    func_801A8018();
}

void func_801A85E0(EffectEntity *entity) {
}

static s32 func_801A85E8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8124, func_801A858C, func_801A85E0 };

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

void func_801A8688(EffectEntity *entity) {
    D_800E3D78 = D_800E3D88;
    D_800E3D70 = D_800E3D80;
    D_800FA500 = D_800F02EA;
    entity->unk066 = 1;
    entity->pc++;
}

void func_801A8710(EffectEntity *entity) {
    entity->unk066--;
    if (entity->unk066 <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A874C(EffectEntity *entity) {
}

static s32 func_801A8754(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8688, func_801A8710, func_801A874C };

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

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A87F4);

void func_801A8980(EffectEntity *entity) {
    func_801A76A0(entity);
    if (D_801DE3F4 == 1) {
        entity->pc++;
    }
}

static void func_801A89CC(EffectEntity *arg0) {
    func_801A76A0(arg0);
    if (applyButtonRemapTranslation(GetPressedButtons(0, 0)) & PADRup) {
        D_801DAC1C = 1;
        D_801DAC1E = 1;
        arg0->unk066 = 18;
        arg0->pc++;
    }
}

void func_801A8A38(EffectEntity *arg0) {
    func_801A76A0(arg0);
    arg0->unk066--;
    if (arg0->unk066 <= 0) {
        arg0->pc++;
    }
}

void func_801A8A8C(EffectEntity *arg0) {
    func_801A7DDC();
    closeDialogInstant(2);
    setDialogMessage(2, NULL);
    closeDialogInstant(0);
    setDialogMessage(0, NULL);
    arg0->flags |= EFFECT_FLAG_STOP;
    arg0->pc++;
}

void func_801A8AF4(EffectEntity *arg0) {
}

static s32 func_801A8AFC(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A87F4, func_801A8980, func_801A89CC, func_801A8A38,
        func_801A8A8C, func_801A8AF4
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

void func_801A8BB4(EffectEntity *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unk02D]; // The match needs the table address in a local before indexing.
    EffectEntity *task;

    slot->flags |= BATTLE_SLOT_FLAG_UNK800 | BATTLE_SLOT_FLAG_UNK1000 |
                   BATTLE_SLOT_FLAG_UNK2000 | BATTLE_SLOT_FLAG_UNK4000;
    task = effectSpawnTask(&D_801DB868, func_801A85E8, 0x78, arg0);
    task->unk068 = 0;
    D_801DAC78 = 1;
    effectSpawnTask(&D_801DB868, func_801A5FBC, 0x78, arg0);
    arg0->unk066 = 0xF;
    arg0->pc++;
}

void func_801A8C6C(EffectEntity *arg0) {
    arg0->unk066--;
    if (arg0->unk066 < 0) {
        effectSpawnTask(&D_801DB868, func_801A6698, 0x78, arg0);
        arg0->unk066 = 0x10;
        arg0->pc++;
    }
}

void func_801A8CD8(EffectEntity *arg0) {
    arg0->unk066--;
    if (arg0->unk066 < 0) {
        effectSpawnTask(&D_801DB868, func_801A6340, 0x78, arg0);
        arg0->unk066 = 0x20;
        arg0->pc++;
    }
}

void func_801A8D44(EffectEntity *entity) {
    entity->unk066--;
    if (entity->unk066 < 0) {
        D_801DAC78 = 0;
        entity->pc++;
    }
}

void func_801A8D7C(EffectEntity *entity) {
    EffectEntity *task = effectSpawnTask(&D_801DB868, func_801A85E8, 0x78, entity);

    task->unk068 = 1;
    entity->unk066 = 8;
    entity->pc++;
}

void func_801A8DD8(EffectEntity *entity) {
    entity->unk066--;
    if (entity->unk066 < 0) {
        effectSpawnTask(&D_801DB868, func_801A8AFC, 0x78, entity);
        effectSpawnTask(&D_801DE358, func_801A4A84, 0x6C, entity);
        effectSpawnTask(&D_801DE358, func_801A50F4, 0x6C, entity);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A8E80);

void func_801A8F94(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A8FC4(EffectEntity *arg0) {
}

s32 func_801A8FCC(EffectEntity *arg0) {
    EffectHandler handlers[9] = {
        func_801A8BB4, func_801A8C6C, func_801A8CD8, func_801A8D44,
        func_801A8D7C, func_801A8DD8, func_801A8E80, func_801A8F94,
        func_801A8FC4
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

void func_801A9094(EffectEntity *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unk02D]; // The match needs the table address in a local before indexing.
    EffectEntity *task;

    slot->flags |= BATTLE_SLOT_FLAG_UNK800 | BATTLE_SLOT_FLAG_UNK1000 |
                   BATTLE_SLOT_FLAG_UNK2000 | BATTLE_SLOT_FLAG_UNK4000;
    task = effectSpawnTask(&D_801DB868, func_801A85E8, 0x78, arg0);
    task->unk068 = 2;
    D_801DAC78 = 1;
    effectSpawnTask(&D_801DB868, func_801A5FBC, 0x78, arg0);
    arg0->unk066 = 0x2D;
    arg0->pc++;
}

void func_801A9150(EffectEntity *arg0) {
    arg0->unk066--;
    if (arg0->unk066 < 0) {
        effectSpawnTask(&D_801DE358, func_801A5424, 0x6C, arg0);
        arg0->unk066 = 8;
        arg0->pc++;
    }
}

void func_801A91BC(EffectEntity *arg0) {
    arg0->unk066--;
    if (arg0->unk066 < 0) {
        effectSpawnTask(&D_801DB868, func_801A6FD8, 0x78, arg0);
        effectSpawnTask(&D_801DE358, func_801A52B8, 0x6C, arg0);
        arg0->pc++;
    }
}

void func_801A9240(EffectEntity *arg0) {
    D_801D62B8_Struct *entry = func_801A3A50(arg0);

    if (entry->unkE == 1) {
        D_801AA320->unk34 = (D_801AA320->unk34 + 0x40) & 0xFFF;
    }
    if (entry->unk4 < -0x180) {
        D_801AA320->unk40 += -D_801AA320->unk44 / 32;
        if (D_801AA320->unk40 > 0) {
            D_801AA320->unk40 = 0;
        }
    }
    func_801A8018();
    if (D_801DE3F4 == 1) {
        D_801DAC78 = 0;
        D_801DAC1E = 1;
        arg0->pc++;
    }
}

void func_801A9324(EffectEntity *arg0) {
    BattleEffectSlot *slot;
    EffectEntity *task;

    if (arg0->wait == 0) {
        slot = &D_800EF2D0[arg0->unk02D]; // The match needs the table address in a local before indexing.
        if (arg0->unk02A == arg0->unk010->unk058) {
            effectSpawnTask(&D_801DB868, func_801A8754, 0x78, arg0);
        } else if (D_801AA320->unk3A < -0x1FFF) {
            task = effectSpawnTask(&D_801DB868, func_801A85E8, 0x78, arg0);
            task->unk068 = 3;
        }
        slot->flags &= ~(BATTLE_SLOT_FLAG_UNK800 | BATTLE_SLOT_FLAG_UNK1000 |
                         BATTLE_SLOT_FLAG_UNK2000 | BATTLE_SLOT_FLAG_UNK4000);
        arg0->pc++;
    }
}

void func_801A941C(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A944C(void) {
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A9454);

void func_801A9518(EffectEntity *arg0) {
    D_801DAC1C = 0;
    D_801DAC1E = 0;
    func_801A3A94(arg0->unk02D);
    if (!(arg0->animSet->anims->parts[arg0->unk02A].half[0].unk2 & SUB_ENTRY_HALF_UNK2_FLAG_UNK02)) {
        effectSpawnTask(&D_801DB868, func_801A8FCC, 0x78, arg0);
    } else {
        effectSpawnTask(&D_801DB868, func_801A9454, 0x78, arg0);
    }
    arg0->pc++;
}

void func_801A95C4(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->unk010->unk063 = 0;
        func_800BFE1C(arg0->animSet->anims[arg0->unk02A].parts);
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A9644(EffectEntity *arg0) {
}

s32 func_801A964C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9518, func_801A95C4, func_801A9644 };
    SVECTOR anchor;

    if (entity->unk024 == 0) {
        effectSlotAnchor1(entity, &anchor);
        func_800C4764(D_801AD074, 0, 0x80);
    }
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

static void func_801A9734(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9748(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DAEF8, func_801A964C, 0x58, entity);
    func_800BD594();
    func_800D056C(0);
    entity->pc++;
}

static void func_801A97B0(EffectEntity *entity) {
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

void func_801A9800(EffectEntity *arg0) {
    if (arg0->unk05E == 0) {
        func_800D056C(1);
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A9854(void) {
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A985C);

static u8 *func_801A99A8(s32 arg0, u8 *arg1) {
    // Same as &arg1[arg0 & 0xFFFF], but that adds the operands in the other order and doesn't match.
    return (u8 *)((arg0 & 0xFFFF) + (s32)arg1);
}

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A99B4);

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A9B40);

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A9CAC);

INCLUDE_ASM("asm/ovl/effect_040/nonmatchings/effect_040_382C", func_801A9DB4);

void func_801A9F4C(s32 arg0) {
    if (arg0 < 3) {
        return;
    }
    if (D_800EE9E8.subEntries[arg0 - 3].unk10 != 0) {
        D_801DE428[D_801DE448++] = &D_800EE9E8.subEntries[arg0 - 3].unk10;
    }
}

static u8 func_801A9FC8(u8 arg0) {
    u8 *text;

    D_801DE448 = 0;
    text = func_801A99B4(arg0);
    D_801DE428[D_801DE448++] = text;
    func_801A9B40(arg0);
    func_801A9DB4(arg0);
    func_801A9F4C(arg0);
    return D_801DE448;
}

static u8 *func_801AA040(s32 arg0) {
    u16 *p = D_801D7068; // The local pointer orders the table load before the index mask for the match.

    return func_801A99A8(p[arg0 & 0xFF], D_801D71A8);
}

u8 *func_801AA07C(s32 arg0) {
    return func_801AA040(D_800ED148.entities[arg0 & 0xFF].comFileId);
}

static u8 func_801AA0C4(s32 arg0) {
    return D_800ED148.entities[arg0 & 0xFF].comFileId;
}

static u8 *func_801AA0F4(u8 arg0, u8 arg1) {
    return D_801DE428[arg1];
}
