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
#include "battle/bc_object8.h"
#include "game.h"
#include "gamestate.h"
#include "battle/bc_object7.h"

extern u8 D_801DAC18[];

extern u16 D_801D6FF8[];

extern u8 D_801D7138[];

typedef struct {
    /** 0x00 */ u8 pad000[0x60];
    /** 0x60 */ s16 unk060;
    /** 0x62 */ s16 unk062;
} func_801A5034_arg0;

extern BattleSpriteAnim D_801AAE04;

extern BattleSpriteAnim D_801AAE80;

static void func_801A7DDC(void);

static u8 *func_801AA00C(s32 arg0);

static u8 *func_801AA084(u8 arg0, u8 arg1);

static u8 *func_801A9938(s32 arg0, u8 *arg1);

// The original's call goes to this address in Scan's overlay (effect 40), where a function starts. Here it is
// the instruction after the call, so it returns at once.
u8 *func_801AA040(s32 arg0);

static s32 func_801A9C3C(s32 arg0, s32 arg1);

extern u8 D_801DE3E0[];

extern u8 D_801D6FF4[];

extern u8 D_801AD004[];

void func_801A95D4(EffectEntity *entity);

void func_801A9554(EffectEntity *arg0);

void func_801A94E8(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x10];
    /** 0x10 */ EffectEntity *unk10;
} func_801A8E50_arg0;

static s32 func_801A8724(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ u8 pad48[0x54 - 0x48];
    /** 0x54 */ s16 unk54;
    /** 0x56 */ u8 pad56[0x58 - 0x56];
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[0x70 - 0x5A];
    /** 0x70 */ s16 unk70;
    /** 0x72 */ s16 unk72;
} func_801A76A0_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
} D_801DE388_Struct;

extern D_801DE388_Struct D_801DE388;

typedef struct {
    /* 0x00 */ u8 pad000[0x5C];
    /* 0x5C */ s32 unk05C;
    /* 0x60 */ s32 unk060;
} func_801A6CE8_arg0;

extern CVECTOR D_801DE368[D_800EF2D0_COUNT];

extern s32 D_801DE348[D_800EF2D0_COUNT];

extern DVECTOR D_801D6FA0[];

static void func_801A3FA4(SVECTOR *arg0, SVECTOR *arg1);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
    /** 0xC */ u8 unkC;
    /** 0xD */ u8 unkD;
    /** 0xE */ u8 unkE;
    /** 0xF */ u8 padF;
} D_801D6E20_Entry;

extern D_801D6E20_Entry D_801D6EB0[];

extern D_801D6E20_Entry D_801D6E80[];

extern D_801D6E20_Entry D_801D6E50[];

extern D_801D6E20_Entry D_801D6E20[];

extern D_801D6E20_Entry D_801D6EE0[];

extern D_801D6E20_Entry D_801D6F10[];

extern D_801D6E20_Entry D_801D6F40[];

extern D_801D6E20_Entry D_801D6F70[];

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
} D_801D6D80_Entry;

extern D_801D6D80_Entry D_801D6DD0[];

extern D_801D6D80_Entry D_801D6D80[];

extern BattleSpriteAnim D_801ABEF4;

extern BattleSpriteAnim D_801ABE6C;

extern BattleSpriteAnim D_801ABDE4;

extern BattleSpriteAnim D_801ABD5C;

extern BattleSpriteAnim D_801ABCD4;

extern BattleSpriteAnim D_801ABC4C;

extern BattleSpriteAnim D_801ABBC4;

typedef struct {
    /** 0x00 */ u8 pad0[0x18];
    /** 0x18 */ EffectEntity *unk18;
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x2D - 0x2A];
    /** 0x2D */ u8 unk2D;
    /** 0x2E */ u8 pad2E[0x30 - 0x2E];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ u8 pad40[0x44 - 0x40];
    /** 0x44 */ u16 unk44;
    /** 0x46 */ u16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ u8 pad4A[0x4C - 0x4A];
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad52[0x60 - 0x52];
    /** 0x60 */ s16 unk60;
    /** 0x62 */ s16 unk62;
    /** 0x64 */ s16 unk64;
    /** 0x66 */ s16 unk66;
    /** 0x68 */ s16 unk68;
} func_801A4B58_arg0;

extern DVECTOR D_801D6D38[];

extern DVECTOR D_801D6CF0[];

extern s16 D_801D6CCC[];

extern s16 D_801D6CA8[];

typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 pad22[0x26 - 0x22];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ u8 pad40[0x48 - 0x40];
    /** 0x48 */ s16 unk48;
} func_801A4268_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x18];
    /** 0x18 */ EffectEntity *unk18;
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ u8 pad24[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x48 - 0x2A];
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ u8 pad4C[0x50 - 0x4C];
    /** 0x50 */ D_801D6E20_Entry *unk50;
    /** 0x54 */ u8 pad54[0x64 - 0x54];
    /** 0x64 */ s16 unk64;
    /** 0x66 */ s16 unk66;
    /** 0x68 */ u8 pad68[0x74 - 0x68];
    /** 0x74 */ s16 unk74;
} func_801A3E0C_arg0;

extern s32 D_801DE328[D_800EF2D0_COUNT];

void func_801A941C(EffectEntity *entity);

void func_801A93EC(EffectEntity *arg0);

void func_801A92F4(EffectEntity *entity);

void func_801A9210(EffectEntity *entity);

void func_801A918C(EffectEntity *arg0);

void func_801A9120(EffectEntity *arg0);

void func_801A9064(EffectEntity *entity);

void func_801A8F94(EffectEntity *entity);

void func_801A8F64(EffectEntity *arg0);

void func_801A8E50(EffectEntity *entity);

void func_801A8DA8(EffectEntity *entity);

void func_801A8D4C(EffectEntity *entity);

void func_801A8D14(EffectEntity *entity);

void func_801A8CA8(EffectEntity *arg0);

void func_801A8C3C(EffectEntity *arg0);

void func_801A8B84(EffectEntity *entity);

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

void func_801A97E4(EffectEntity *entity);

void func_801A9790(EffectEntity *arg0);

static void func_801A9740(EffectEntity *entity);

static void func_801A96D8(EffectEntity *entity);

static void func_801A96C4(EffectEntity *entity);

void func_801A9EDC(s32 arg0);

void func_801A9D44(s32 arg0);

void func_801A9AD0(s32 arg0);

u8 *func_801A9944(u8 arg0);

extern s32 D_801DE3D8;

s32 func_801A95DC(EffectEntity *entity);

void func_801A5C20(EffectEntity *entity);

void func_801A4038(EffectEntity *entity, s16 arg1, s16 arg2, s16 arg3, SVECTOR *arg4);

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
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 padF;
} D_801D6248_Struct;

static D_801D6248_Struct *func_801A3A50(EffectEntity *entity);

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

s16 func_801A3940(s16 arg0);

// The shared EffectEntity has a halfword at 0x5C and bytes at 0x60, while this task reads both as words.
typedef struct {
    /* 0x00 */ u8 pad000[0x5C];
    /* 0x5C */ s32 unk05C;
    /* 0x60 */ s32 unk060;
} func_801A6FD8_arg0;

void func_801A6FD0(EffectEntity *arg0);

void func_801A6F74(EffectEntity *arg0);

void func_801A6EA4(EffectEntity *entity);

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

void func_801A8A5C(EffectEntity *entity);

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

static void func_801A385C(EffectEntity *entity, s16 arg1) {
    MATRIX mtx;
    VECTOR scale;
    BattleSpritePrim *prim;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    scale.vx = scale.vy = scale.vz = arg1;
    effectMatrixIdentity(&mtx);
    ScaleMatrix(&mtx, &scale);
    mtx.t[0] = entity->pos.vx;
    mtx.t[1] = entity->pos.vy;
    mtx.t[2] = entity->pos.vz;
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->anim = entity->unk04C;
    prim->frame = entity->unk050;
    prim->flags = 0;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}

s16 func_801A3940(s16 arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0];
    s16 number = slot->unk4;

    if (number == 0x24 || number == 0x25) {
        if (slot->unk07C == -1) {
            number = 0xA0;
        }
    } else if (number == 0x2B) {
        if (slot->unk074->unk0 != 1) {
            number = 0xA1;
        }
    } else if (number == 0x77) {
        if (slot->unk074->unk0 != 1) {
            number = 0xA2;
        }
    } else if (number == 0x3B) {
        if (slot->unk09A == 0x1800) {
            number = 0xA3;
        } else if (slot->unk09A == 0x2000) {
            number = 0xA4;
        }
    } else if (number == 0x4B) {
        if (slot->unk074->unk0 != 1) {
            number = 0xA5;
        }
    }
    return number;
}

static D_801D6248_Struct *func_801A3A50(EffectEntity *entity) {
    s16 value = func_801A3940(entity->unk02D);

    D_801AA2B0->unk4C = value;
    return &D_801D6248[value];
}

static void func_801A3A94(s16 arg0) {
    BattleEffectSlot *slots[D_800EF2D0_COUNT + 1];
    BattleEffectSlot *slot = &D_800EF2D0[arg0];
    BattleEffectSlot *other;
    s16 count;
    s32 i;

    D_801DE344 = func_800B36E8(slot);
    if (func_801A3940(arg0) == 0x54) {
        count = 0;
        for (i = 0; i < D_800EF2D0_COUNT; i++) {
            other = &D_800EF2D0[i];
            if (other->unk4 == 0x54 || other->unk4 == 0x60 || other->unk4 == 0x61) {
                slots[count] = other;
                count++;
            }
        }
        slots[count] = NULL; // the match needs one of these in each branch
    } else {
        BattleEffectSlot *first;

        count = 0;
        other = slot;
        first = other;
        do {
            if (other->flags & BATTLE_SLOT_FLAG_UNK02) {
                slots[count] = other;
                count++;
            }
            other = other->unk08C;
        } while (other != first && other != NULL);
        slots[count] = NULL;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801DE328[i] = 0;
        for (count = 0; slots[count] != NULL; count++) {
            if (slot == slots[count]) {
                D_801DE328[i] = 1;
            }
        }
    }
}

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

void func_801A3E0C(EffectEntity *entity) {
    func_801A3E0C_arg0 *arg0 = (func_801A3E0C_arg0 *)entity;
    D_801D6E20_Entry *entry = arg0->unk50;
    LINE_F2 *line = g_effectPrimCursor;
    u32 *ot = &D_800FA5E8->frontOT[0];

    while (entry->unk0 != 255) {
        setLineF2(line);
        setRGB0(line, entry->unkC, entry->unkD, entry->unkE);
        line->x0 = arg0->pos.vx + entry->unk4 * arg0->unk64 / ONE + 160;
        line->y0 = arg0->pos.vy + entry->unk6 * arg0->unk64 / ONE + 108;
        line->x1 = arg0->pos.vx + entry->unk8 * arg0->unk64 / ONE + 160;
        line->y1 = arg0->pos.vy + entry->unkA * arg0->unk64 / ONE + 108;
        addPrim(ot, line);
        entry++;
        line++;
    }
    g_effectPrimCursor = line;
}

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

void func_801A4038(EffectEntity *entity, s16 arg1, s16 arg2, s16 arg3, SVECTOR *arg4) {
    LINE_F2 *line = g_effectPrimCursor;
    u32 *ot = &D_800FA5E8->frontOT[0];
    s32 angle = arg2;
    s16 x = rcos(angle) * arg1 / ONE;
    s16 y = rsin(angle) * arg1 / ONE;
    s32 i;

    for (i = 0; i < arg3; i++) {
        s16 lastX = x;
        s16 lastY = y;

        angle += 0x80;
        angle &= 0xFFF;
        x = rcos(angle) * arg1 / ONE;
        y = rsin(angle) * arg1 / ONE;
        setLineF2(line);
        setRGB0(line, 0, 255, 0);
        line->x0 = entity->pos.vx + lastX + 160;
        line->y0 = entity->pos.vy + lastY + 108;
        line->x1 = entity->pos.vx + x + 160;
        line->y1 = entity->pos.vy + y + 108;
        arg4->vx = line->x1;
        arg4->vy = line->y1;
        addPrim(ot, line);
        line++;
    }
    g_effectPrimCursor = line;
}

void func_801A4268(EffectEntity *entity) {
    func_801A4268_arg0 *arg0 = (func_801A4268_arg0 *)entity;

    arg0->unk20 = 0x480;
    arg0->unk30.vz = 0x1000;
    arg0->unk48 = 0xA00;
    arg0->flags |= EFFECT_FLAG_DONE;
    arg0->pc++;
}

void func_801A429C(EffectEntity *entity) {
    if (entity->unk024 >= 3) {
        entity->pc++;
    }
}

void func_801A42C8(EffectEntity *entity) {
    func_801A764C_arg0 *arg0 = (func_801A764C_arg0 *)entity;

    entity->flags &= ~EFFECT_FLAG_DONE;
    entity->pos.vx = D_801D6CF0[entity->unk024].vx - 60;
    entity->pos.vy = D_801D6CF0[entity->unk024].vy + 60;
    arg0->unk30.vx = D_801D6D38[entity->unk024].vx;
    arg0->unk30.vy = D_801D6D38[entity->unk024].vy;
    entity->unk05C = D_801D6CA8[entity->unk024];
    entity->unk05E = D_801D6CCC[entity->unk024];
    if (entity->unk024 >= 17) {
        entity->pc++;
    }
}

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

void func_801A4424(EffectEntity *entity) {
}

s32 func_801A442C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A4268, func_801A429C, func_801A42C8, func_801A43A4, func_801A4424 };

    handlers[entity->pc](entity);
    entity->unk04C = &D_801AAE04;
    entity->unk050 = entity->unk05C;
    func_801A34B8(entity);
    entity->unk04C = &D_801AAE80;
    entity->unk050 = entity->unk05E;
    func_801A34B8(entity);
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

void func_801A4770(EffectEntity *entity) {
}

s32 func_801A4778(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801A4514, func_801A4588, func_801A4630, func_801A466C, func_801A46D4, func_801A4710, func_801A4770 };
    func_801A4630_arg0 *view = (func_801A4630_arg0 *)entity;

    handlers[entity->pc](entity);
    func_801A36C8(view->unk054, view->unk058, view->unk04C, view->unk06A);
    func_801A34B8(entity);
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

void func_801A4910(EffectEntity *entity) {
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

void func_801A4A7C(EffectEntity *entity) {
}

s32 func_801A4A84(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A49CC, func_801A4A14, func_801A4A48, func_801A4A7C };
    func_801A4630_arg0 *view = (func_801A4630_arg0 *)entity;

    handlers[entity->pc](entity);
    view->unk046 = (view->unk046 + 0xC0) & 0xFFF;
    view->unk044 = (view->unk044 + 0x60) & 0xFFF;
    func_801A34B8(entity);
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

void func_801A4B58(EffectEntity *entity) {
    func_801A4B58_arg0 *arg0 = (func_801A4B58_arg0 *)entity;
    EffectEntity *owner = arg0->unk18;
    D_801D6D80_Entry *entry;
    s32 value;
    s32 limit;

    if (arg0->unk60 == 0) {
        entry = &D_801D6D80[arg0->unk62];
    } else {
        entry = &D_801D6DD0[arg0->unk62];
    }
    arg0->flags |= EFFECT_FLAG_DONE;
    switch (arg0->unk62) {

    // The match needs the clamp and the division in every case.
    case 0:
    case 1:
        arg0->unk4C = &D_801ABBC4;
        value = D_800ED148.entities[arg0->unk2D].currentHp;
        limit = 999;
        if (value > limit) {
            value = limit;
        }
        arg0->unk64 = value * 0x4000 / limit;
        break;
    case 2:
        arg0->unk4C = &D_801ABC4C;
        value = D_800ED148.entities[arg0->unk2D].unkBD[0];
        limit = 127;
        if (value > limit) {
            value = limit;
        }
        arg0->unk64 = value * 0x4000 / limit;
        break;
    case 3:
        arg0->unk4C = &D_801ABCD4;
        value = D_800ED148.entities[arg0->unk2D].unkBD[1];
        limit = 127;
        if (value > limit) {
            value = limit;
        }
        arg0->unk64 = value * 0x4000 / limit;
        break;
    case 4:
        arg0->unk4C = &D_801ABD5C;
        value = D_800ED148.entities[arg0->unk2D].unkBD[2];
        limit = 127;
        if (value > limit) {
            value = limit;
        }
        arg0->unk64 = value * 0x4000 / limit;
        break;
    case 5:
        arg0->unk4C = &D_801ABDE4;
        value = D_800ED148.entities[arg0->unk2D].unkBD[3];
        limit = 127;
        if (value > limit) {
            value = limit;
        }
        arg0->unk64 = value * 0x4000 / limit;
        break;
    case 6:
        arg0->unk4C = &D_801ABE6C;
        value = D_800ED148.entities[arg0->unk2D].unkBD[4];
        limit = 127;
        if (value > limit) {
            value = limit;
        }
        arg0->unk64 = value * 0x4000 / limit;
        break;
    case 7:
        arg0->unk4C = &D_801ABEF4;
        value = D_800ED148.entities[arg0->unk2D].unkBD[6];
        limit = 25;
        if (value > limit) {
            value = limit;
        }
        arg0->unk64 = value * 0x4000 / limit;
        break;
    }
    arg0->unk30.vx = 0;
    arg0->unk30.vy = 0x1000;
    arg0->unk30.vz = 0x1000;
    arg0->pos.vx = owner->pos.vx + entry->unk0 / 2;
    arg0->pos.vy = owner->pos.vy + entry->unk2 / 2;
    arg0->pos.vz = owner->pos.vz;
    arg0->unk48 = entry->unk4;
    arg0->unk66 = entry->unk6;
    arg0->unk68 = entry->unk8;
    arg0->pc++;
}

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

void func_801A4EF4(EffectEntity *entity) {
}

s32 func_801A4EFC(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A4B58, func_801A4E68, func_801A4EA4, func_801A4EF4 };
    s16 value;

    handlers[entity->pc](entity);
    entity->unk068 = (entity->unk068 + 0x100) & 0xFFF;
    value = rsin(entity->unk068) + 0x1000;
    entity->unk050 = value / 6;
    func_801A34B8(entity);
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

void func_801A5034(EffectEntity *arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        func_801A5034_arg0 *task = effectSpawnTask(&D_801DE2E8, func_801A4EFC, 0x6C, arg0);

        task->unk062 = i;
        task->unk060 = 0;
    }
    arg0->pc++;
}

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

void func_801A51EC(EffectEntity *arg0) {
    s32 i;

    for (i = 1; i < 8; i++) {
        func_801A5034_arg0 *task = effectSpawnTask(&D_801DE2E8, func_801A4EFC, 0x6C, arg0);

        task->unk062 = i;
        task->unk060 = 1;
    }
    arg0->pc++;
}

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

void func_801A54D8(EffectEntity *entity) {
    func_801A3E0C_arg0 *arg0 = (func_801A3E0C_arg0 *)entity;

    switch (arg0->unk74) {
    case 0:
        arg0->unk50 = D_801D6E20;
        arg0->pos.vx = -144;
        arg0->pos.vy = -96;
        break;
    case 1:
        arg0->unk50 = D_801D6E50;
        arg0->pos.vx = 144;
        arg0->pos.vy = -96;
        break;
    case 2:
        arg0->unk50 = D_801D6E80;
        arg0->pos.vx = -144;
        arg0->pos.vy = 96;
        break;
    case 3:
        arg0->unk50 = D_801D6EB0;
        arg0->pos.vx = 144;
        arg0->pos.vy = 96;
        break;
    }
    arg0->unk64 = 0x1000;
    arg0->pc++;
}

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

void func_801A5690(EffectEntity *entity) {
    func_801A3E0C_arg0 *arg0 = (func_801A3E0C_arg0 *)entity;

    arg0->pos = arg0->unk18->pos;
    switch (arg0->unk74) {
    case 0:
        arg0->unk50 = D_801D6EE0;
        arg0->pos.vx = 0;
        arg0->pos.vy = 0;
        arg0->unk48 = -1;
        arg0->unk4A = -1;
        break;
    case 1:
        arg0->unk50 = D_801D6F10;
        arg0->pos.vx = 0;
        arg0->pos.vy = 0;
        arg0->unk48 = 1;
        arg0->unk4A = -1;
        break;
    case 2:
        arg0->unk50 = D_801D6F40;
        arg0->pos.vx = 0;
        arg0->pos.vy = 0;
        arg0->unk48 = -1;
        arg0->unk4A = 1;
        break;
    case 3:
        arg0->unk50 = D_801D6F70;
        arg0->pos.vx = 0;
        arg0->pos.vy = 0;
        arg0->unk48 = 1;
        arg0->unk4A = 1;
        break;
    }
    arg0->unk64 = 0x1000;
    arg0->unk66 = 30;
    arg0->pc++;
}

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

void func_801A5A1C(EffectEntity *entity) {
    SVECTOR point;
    SVECTOR point2;

    func_801A4038(entity, 0x30, 0x600, entity->unk066, &point);
    point2.vx = point.vx + 0x18;
    point2.vy = point.vy + 0x18;
    func_801A3FA4(&point, &point2);
    effectSpawnTask(&D_801DDA68, func_801A3D54, 0x58, entity);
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
    if (D_801DAC08 == 0) {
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
    SVECTOR centre;
    SVECTOR corner;

    centre.vx = entity->pos.vx + 160;
    centre.vy = entity->pos.vy + 108;
    corner.vx = 16;
    corner.vy = 12;
    func_801A3FA4(&centre, &corner);
    corner.vx = 304;
    corner.vy = 12;
    func_801A3FA4(&centre, &corner);
    corner.vx = 16;
    corner.vy = 204;
    func_801A3FA4(&centre, &corner);
    corner.vx = 304;
    corner.vy = 204;
    func_801A3FA4(&centre, &corner);
}

void func_801A5CD8(EffectEntity *entity) {
    SVECTOR point;
    s32 i;

    entity->pos.vx = D_801D6FA0[entity->unk024].vx;
    entity->pos.vy = D_801D6FA0[entity->unk024].vy;
    for (i = 0; i < 4; i++) {
        EffectEntity *task = effectSpawnTask(&D_801DB7F8, func_801A58F0, 0x78, entity);

        task->unk074 = i;
    }
    for (i = 0; i < 4; i++) {
        EffectEntity *task = effectSpawnTask(&D_801DB7F8, func_801A55F0, 0x78, entity);

        task->unk074 = i;
    }
    effectSpawnTask(&D_801DE2E8, func_801A4778, 0x6C, entity);
    effectSpawnTask(&D_801DE2E8, func_801A442C, 0x6C, entity);
    func_801A4038(entity, 8, 0, 0x20, &point);
    func_801A5C20(entity);
    entity->pc++;
}

void func_801A5E14(EffectEntity *entity) {
    SVECTOR point;

    if (D_801D6FA0[entity->unk024].vx == 0x7FFF) {
        entity->unk066 = 0;
        entity->pc++;
    } else {
        entity->pos.vx = D_801D6FA0[entity->unk024].vx;
        entity->pos.vy = D_801D6FA0[entity->unk024].vy;
    }
    func_801A4038(entity, 8, 0, 0x20, &point);
    func_801A5C20(entity);
    entity->unk066 = 8;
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

void func_801A6074(s16 arg0, u8 arg1) {
    DVECTOR pos;
    s16 u = 640;
    s16 v = 256;
    s16 w = 128;
    s16 h = 64;
    u8 right;
    u8 bottom;
    POLY_FT4 *poly = g_effectPrimCursor;
    u32 *ot = &D_800FA5E8->unk4064[0x104];
    s32 i;
    s32 j;

    pos.vy = (arg0 & 0x3F) - 64;
    for (i = 0; i < 5; i++) {
        pos.vx = 0;
        for (j = 0; j < 3; j++) {
            setPolyFT4(poly);
            setSemiTrans(poly, 0);

            // The match needs the texture coordinates in s16 variables and the sums in u8 ones.
            right = u + w;
            bottom = v + h;
            poly->tpage = getTPage(1, 1, 640, 256);
            poly->clut = getClut(320, 242);
            setUV4(poly, u, v, right, v, u, bottom, right, bottom);
            poly->x0 = pos.vx;
            poly->y0 = pos.vy;
            poly->x1 = pos.vx + 128;
            poly->y1 = pos.vy;
            poly->x2 = pos.vx;
            poly->y2 = pos.vy + 64;
            poly->x3 = pos.vx + 128;
            poly->y3 = pos.vy + 64;
            poly->r0 = poly->g0 = poly->b0 = arg1;
            addPrim(ot, poly);
            poly++;
            pos.vx += 128;
        }
        pos.vy += 64;
    }
    g_effectPrimCursor = poly;
}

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

void func_801A63F0(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = 0;
        tint->r = tint->g = tint->b = 0;
        tint++;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        D_801DE348[i] = D_800EF2D0[i].flags;
        D_801DE368[i] = D_800EF2D0[i].unk028.cv;
        if (D_801DE328[i] == 0) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK800;
        }
    }
    entity->pc++;
}

void func_801A64BC(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0x1000) {
        entity->pos.vx = 0x1000;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        BattleEffectSlot *slot = &D_800EF2D0[i];

        if (D_801DE328[i] == 0) {
            slot->unk028.cv.r = D_800E3D10.r - D_800E3D10.r * entity->pos.vx / ONE;
            slot->unk028.cv.g = D_800E3D10.g - D_800E3D10.g * entity->pos.vx / ONE;
            slot->unk028.cv.b = D_800E3D10.b - D_800E3D10.b * entity->pos.vx / ONE;
        }
    }
}

void func_801A65DC(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_801DE328[i] == 1) {
            D_800EF2D0[i].unk028.cv.r = D_800EF2D0[i].unk028.cv.g = D_800EF2D0[i].unk028.cv.b = 128;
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

void func_801A6744(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0x1000;
    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_801DE328[i] == 0) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= D_801DE348[i] & BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK20;
            D_800EF2D0[i].flags |= D_801DE348[i] & BATTLE_SLOT_FLAG_UNK20;
        } else {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK20;
            D_800EF2D0[i].flags |= D_801DE348[i] & BATTLE_SLOT_FLAG_UNK20;
            D_800EF2D0[i].unk028.cv = D_801DE368[i];
        }
    }
    entity->pc++;
}

void func_801A6864(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= 0x100;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        BattleEffectSlot *slot = &D_800EF2D0[i];

        if (D_801DE328[i] == 0) {
            slot->unk028.cv.r = D_800E3D10.r - D_800E3D10.r * entity->pos.vx / ONE;
            slot->unk028.cv.g = D_800E3D10.g - D_800E3D10.g * entity->pos.vx / ONE;
            slot->unk028.cv.b = D_800E3D10.b - D_800E3D10.b * entity->pos.vx / ONE;
        }
    }
}

void func_801A6978(EffectEntity *entity) {
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_801DE328[i] == 0) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK800;
            D_800EF2D0[i].flags |= D_801DE348[i] & BATTLE_SLOT_FLAG_UNK800;
            D_800EF2D0[i].unk028.cv.r = D_800E3D10.r;
            D_800EF2D0[i].unk028.cv.g = D_800E3D10.g;
            D_800EF2D0[i].unk028.cv.b = D_800E3D10.b;
        } else {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK20;
            D_800EF2D0[i].flags |= D_801DE348[i] & BATTLE_SLOT_FLAG_UNK20;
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
    D_801DE384 = 0;
    entity->unk06A = func_801A9F58(entity->unk02D);
    entity->pc++;
}

void func_801A6B4C(EffectEntity *entity) {
    RECT rect;

    setRECT(&rect, 16, 180, 296, 28);
    setDialogMessage(1, func_801AA084(entity->unk02D, entity->unk06C));
    setDialogEntityType(1, 0);
    setDialogRect(1, &rect);
    setDialogTextSpeed(1, 0);
    openDialogInstant(1);
    entity->unk066 = 45;
    entity->pc++;
}

void func_801A6BEC(EffectEntity *entity) {
    func_801A6CE8_arg0 *view = (func_801A6CE8_arg0 *)entity;

    if (view->unk05C & PADRup) {
        entity->pc++;
        return;
    }
    if ((view->unk060 & PADRdown) || !(view->unk05C & PADRdown)) {
        entity->unk066--;
        if (entity->unk066 > 0) {
            return;
        }
    }
    entity->unk06C++;
    if (entity->unk06C >= entity->unk06A) {
        entity->unk06C = 0;
    }
    entity->pc--;
}

void func_801A6C84(EffectEntity *arg0) {
    closeDialogInstant(1);
    setDialogMessage(1, NULL);
    D_801DE384 = 1;
    arg0->flags |= EFFECT_FLAG_STOP;
    arg0->pc++;
}

void func_801A6CE0(EffectEntity *entity) {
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
    D_801DE384 = 0;
    entity->unk06A = func_801A9F58(entity->unk02D);
    entity->pc++;
}

void func_801A6E04(EffectEntity *entity) {
    RECT rect;

    setRECT(&rect, 16, 180, 296, 28);
    setDialogMessage(1, func_801AA084(entity->unk02D, entity->unk06C));
    setDialogEntityType(1, 0);
    setDialogRect(1, &rect);
    setDialogTextSpeed(1, 0);
    openDialogInstant(1);
    entity->unk066 = 45;
    entity->pc++;
}

void func_801A6EA4(EffectEntity *entity) {
    func_801A6CE8_arg0 *view = (func_801A6CE8_arg0 *)entity;

    if (view->unk05C & PADRup) {
        entity->pc++;
    } else if (!(view->unk060 & PADRdown) && (view->unk05C & PADRdown)) {
        entity->unk06C++;
        if (entity->unk06C >= entity->unk06A) {
            entity->pc++;
        } else {
            entity->pc--;
        }
    } else {
        entity->unk066--;
        if (entity->unk066 <= 0) {
            entity->unk06C++;
            if (entity->unk06C >= entity->unk06A) {
                entity->pc++;
            } else {
                entity->pc--;
            }
        }
    }
}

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

static void func_801A70A8(void) {
    D_801DE388.unkC = D_801DE388.unkE = D_801DE388.unk10 = D_801DE388.unk12 = 0;
    D_801DE388.unk14 = D_801DE388.unk16 = D_801DE388.unk18 = D_801DE388.unk1A = 0;
    D_801DE388.unk20 = D_801DE388.unk22 = D_801DE388.unk24 = D_801DE388.unk26 = 0;
    D_801DE388.unk28 = D_801DE388.unk2A = D_801DE388.unk2C = D_801DE388.unk2E = 0;
    D_801DE388.unk1C = D_801DE388.unk1E = 0;
    D_801DE388.unk0 = applyButtonRemapTranslation(GetPressedButtons(0, 0));
    if (!(D_801DE388.unk0 & (PADLup | PADLdown | PADLleft | PADLright))) {
        D_801DE388.unk4 = GetAnalogStickAxis(0, 2, 0);
        if (D_801DE388.unk4 >= 0) {
            D_801DE388.unk6 = GetAnalogStickAxis(0, 3, 0);
            D_801DE388.unk8 = GetAnalogStickAxis(0, 0, 0);
            D_801DE388.unkA = GetAnalogStickAxis(0, 1, 0);
        } else {
            D_801DE388.unk4 = D_801DE388.unk6 = D_801DE388.unk8 = D_801DE388.unkA = 128;
        }
        if (D_801DE388.unk4 <= 96) {
            D_801DE388.unkC = (s16)(96 - D_801DE388.unk4) / 6;
        } else if (D_801DE388.unk4 >= 159) {
            D_801DE388.unkE = (s16)(D_801DE388.unk4 - 159) / 6;
        }
        if (D_801DE388.unk6 <= 96) {
            D_801DE388.unk10 = (s16)(96 - D_801DE388.unk6) / 6;
        } else if (D_801DE388.unk6 >= 159) {
            D_801DE388.unk12 = (s16)(D_801DE388.unk6 - 159) / 6;
        }
        if (D_801DE388.unk8 <= 96) {
            D_801DE388.unk14 = (s16)(96 - D_801DE388.unk8) / 6;
        } else if (D_801DE388.unk8 >= 159) {
            D_801DE388.unk16 = (s16)(D_801DE388.unk8 - 159) / 6;
        }
        if (D_801DE388.unkA <= 96) {
            D_801DE388.unk18 = (s16)(96 - D_801DE388.unkA) / 6;
        } else if (D_801DE388.unkA >= 159) {
            D_801DE388.unk1A = (s16)(D_801DE388.unkA - 159) / 6;
        }
        if (D_801DE388.unk0 & (PADL2 | PADR2)) {
            D_801DE388.unk28 = D_801DE388.unkC;
            D_801DE388.unk2A = D_801DE388.unkE;
            D_801DE388.unk2C = D_801DE388.unk10;
            D_801DE388.unk2E = D_801DE388.unk12;
        } else if (D_801DE388.unk0 & (PADL1 | PADR1)) {
            D_801DE388.unk1E = D_801DE388.unk10;
            D_801DE388.unk1C = D_801DE388.unk12;
            D_801DE388.unk28 = D_801DE388.unkC;
            D_801DE388.unk2A = D_801DE388.unkE;
        } else {
            D_801DE388.unk20 = D_801DE388.unkC;
            D_801DE388.unk22 = D_801DE388.unkE;
            D_801DE388.unk26 = D_801DE388.unk12;
            D_801DE388.unk24 = D_801DE388.unk10;
        }
    } else if (D_801DE388.unk0 & (PADL2 | PADR2)) {
        if (D_801DE388.unk0 & PADLup) {
            D_801DE388.unk2C = 8;
        } else if (D_801DE388.unk0 & PADLdown) {
            D_801DE388.unk2E = 8;
        }
        if (D_801DE388.unk0 & PADLleft) {
            D_801DE388.unk28 = 8;
        } else if (D_801DE388.unk0 & PADLright) {
            D_801DE388.unk2A = 8;
        }
    } else if (D_801DE388.unk0 & (PADL1 | PADR1)) {
        if (D_801DE388.unk0 & PADLup) {
            D_801DE388.unk1E = 8;
        } else if (D_801DE388.unk0 & PADLdown) {
            D_801DE388.unk1C = 8;
        }
        if (D_801DE388.unk0 & PADLleft) {
            D_801DE388.unk28 = 8;
        } else if (D_801DE388.unk0 & PADLright) {
            D_801DE388.unk2A = 8;
        }
    } else {
        if (D_801DE388.unk0 & PADLup) {
            D_801DE388.unk24 = 8;
        } else if (D_801DE388.unk0 & PADLdown) {
            D_801DE388.unk26 = 8;
        }
        if (D_801DE388.unk0 & PADLleft) {
            D_801DE388.unk20 = 8;
        } else if (D_801DE388.unk0 & PADLright) {
            D_801DE388.unk22 = 8;
        }
    }
}

static void func_801A752C(EffectEntity *entity) {
    func_801A76A0_arg0 *arg0 = (func_801A76A0_arg0 *)entity;
    SVECTOR base;

    // The copy spans unkC, facing, unk10 and pad12 as one SVECTOR; the shared slot has four fields there.
    D_801AA2B0->unk20 = *(SVECTOR *)&D_801DE344->unkC;
    D_801AA2B0->unk28 = D_801DE344->pos;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = 0x1000;
    D_801DE344->unk030 = &arg0->unk30;
    func_800B3960(D_801DE344, 0xF1, 0, &base);
    if (func_801A3A50(entity)->unk8 == 0) {
        base = D_801DE344->pos;
        base.vy = 0;
    }
    arg0->unk54 = D_801DE344->pos.vx - base.vx;
    arg0->unk58 = D_801DE344->pos.vz - base.vz;
}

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

void func_801A76A0(EffectEntity *entity) {
    func_801A76A0_arg0 *arg0 = (func_801A76A0_arg0 *)entity;
    SVECTOR offset;
    SVECTOR moved;
    MATRIX mtx;
    SVECTOR base;
    SVECTOR offset2;
    SVECTOR moved2;
    MATRIX mtx2;
    D_801D6248_Struct *info = func_801A3A50(entity);
    s32 i;

    func_801A70A8();
    if ((D_801DE388.unk0 & (PADL2 | PADL1)) == (PADL2 | PADL1)) {
        func_801A764C(entity);
    }
    if (arg0->unk70 == 0) {
        arg0->unk72 = 75;
        if (info->unkD == 1) {
            D_801DE344->facing += 0x40;
        }
    } else {
        arg0->unk72--;
        if (arg0->unk72 <= 0) {
            func_801A764C(entity);
        }
    }
    if (D_801DE388.unk20 > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        if (info->unkD == 1) {
            D_801DE344->facing += D_801DE388.unk20 * 16;
        }
    }
    if (D_801DE388.unk22 > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        if (info->unkD == 1) {
            D_801DE344->facing -= D_801DE388.unk22 * 16;
        }
    }
    if (D_801DE388.unk24 > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        if (info->unkC == 1) {
            D_801DE344->unkC -= D_801DE388.unk24 * 16;
        }
    }
    if (D_801DE388.unk26 > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        if (info->unkC == 1) {
            D_801DE344->unkC += D_801DE388.unk26 * 16;
        }
    }
    if (D_801DE388.unk1C > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        arg0->unk30.vx += D_801DE388.unk1C * 16;
        if (arg0->unk30.vx > 0x2000) {
            arg0->unk30.vx = 0x2000;
        }
        arg0->unk30.vy = arg0->unk30.vz = arg0->unk30.vx;
    } else if (D_801DE388.unk1E > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        arg0->unk30.vx -= D_801DE388.unk1E * 16;
        if (arg0->unk30.vx < 0x800) {
            arg0->unk30.vx = 0x800;
        }
        arg0->unk30.vy = arg0->unk30.vz = arg0->unk30.vx;
    }
    if (D_801DE388.unk28 > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        arg0->unk40.vx -= D_801DE388.unk28 * 8;
    }
    if (D_801DE388.unk2A > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        arg0->unk40.vx += D_801DE388.unk2A * 8;
    }
    if (D_801DE388.unk2C > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        arg0->unk40.vy -= D_801DE388.unk2C * 8;
    }
    if (D_801DE388.unk2E > 0) {
        arg0->unk70 = 1;
        arg0->unk72 = 75;
        arg0->unk40.vy += D_801DE388.unk2E * 8;
    }
    D_801DE344->unkC &= 0xFFF;
    D_801DE344->facing &= 0xFFF;
    D_801DE344->unk10 &= 0xFFF;
    D_801DE344->pos = D_801AA2B0->unk28;
    RotMatrixYXZ((SVECTOR *)&D_801DE344->unkC, &mtx);
    ScaleMatrix(&mtx, &arg0->unk30);
    offset.vx = 0;
    offset.vy = info->unk6;
    offset.vz = 0;
    ApplyMatrixSV(&mtx, &offset, &moved);
    D_801DE344->pos.vx += moved.vx;
    D_801DE344->pos.vy += moved.vy;
    D_801DE344->pos.vz += moved.vz;
    D_801DE344->pos.vy -= info->unk6;
    if (arg0->unk70 == 1 && info->unk8 == 0) {
        D_801DE344->mtx.t[0] = D_801DE344->pos.vx;
        D_801DE344->mtx.t[1] = D_801DE344->pos.vy;
        D_801DE344->mtx.t[2] = D_801DE344->pos.vz;
        func_800B3960(D_801DE344, 0xF1, 0, &base);
        D_801DE344->pos.vx -= base.vx - D_800E3D78.vx;
        D_801DE344->pos.vy -= base.vy - D_800E3D78.vy;
        D_801DE344->pos.vz -= base.vz - D_800E3D78.vz;
        D_801DE344->mtx.t[0] = D_801DE344->pos.vx;
        D_801DE344->mtx.t[1] = D_801DE344->pos.vy;
        D_801DE344->mtx.t[2] = D_801DE344->pos.vz;
        RotMatrixYXZ(&D_801AA2B0->unk20, &mtx2);
        offset2.vx = -info->unk2;
        offset2.vy = -info->unkA;
        offset2.vz = 0;
        ApplyMatrixSV(&mtx2, &offset2, &moved2);
        D_801DE344->pos.vx += moved2.vx;
        D_801DE344->pos.vy += moved2.vy;
        D_801DE344->pos.vz += moved2.vz;
        D_801DE344->mtx.t[0] = D_801DE344->pos.vx;
        D_801DE344->mtx.t[1] = D_801DE344->pos.vy;
        D_801DE344->mtx.t[2] = D_801DE344->pos.vz;
        RotMatrixYXZ(&D_801AA2B0->unk20, &mtx2);
        ApplyMatrixSV(&mtx2, &arg0->unk40, &moved2);
        D_801DE344->pos.vx += moved2.vx;
        D_801DE344->pos.vy += moved2.vy;
        D_801DE344->pos.vz += moved2.vz;
        D_801DE344->mtx.t[0] = D_801DE344->pos.vx;
        D_801DE344->mtx.t[1] = D_801DE344->pos.vy;
        D_801DE344->mtx.t[2] = D_801DE344->pos.vz;
    } else {
        RotMatrixYXZ(&D_801AA2B0->unk20, &mtx);
        ApplyMatrixSV(&mtx, &arg0->unk40, &moved);
        D_801DE344->pos.vx += moved.vx;
        D_801DE344->pos.vy += moved.vy;
        D_801DE344->pos.vz += moved.vz;
        D_801DE344->mtx.t[0] = D_801DE344->pos.vx;
        D_801DE344->mtx.t[1] = D_801DE344->pos.vy;
        D_801DE344->mtx.t[2] = D_801DE344->pos.vz;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        BattleEffectSlot *slot = &D_800EF2D0[i];

        if (D_801DE328[i] == 1) {
            slot->pos = D_801DE344->pos;
            slot->mtx = D_801DE344->mtx;
        }
    }
}

static void func_801A7DDC(void) {
    // The copy spans unkC, facing, unk10 and pad12 as one SVECTOR; the shared slot has four fields there.
    *(SVECTOR *)&D_801DE344->unkC = D_801AA2B0->unk20;
    D_801DE344->pos = D_801AA2B0->unk28;
    D_801DE344->unk030 = NULL;
}

s32 func_801A7E44(void) {
    s32 done = 0;

    D_801AA2B0->unk30 += D_801AA2B0->unk32;
    if (D_801AA2B0->unk30 >= ONE) {
        D_801AA2B0->unk30 = ONE;
        done = 1;
    }
    D_801AA2B0->unk34 = D_801AA2B0->unk36 + (D_801AA2B0->unk38 - D_801AA2B0->unk36) * D_801AA2B0->unk30 / ONE;
    D_801AA2B0->unk3A = D_801AA2B0->unk3C + (D_801AA2B0->unk3E - D_801AA2B0->unk3C) * D_801AA2B0->unk30 / ONE;
    D_801AA2B0->unk40 = D_801AA2B0->unk42 + (D_801AA2B0->unk44 - D_801AA2B0->unk42) * D_801AA2B0->unk30 / ONE;
    D_801AA2B0->unk46 = D_801AA2B0->unk48 + (D_801AA2B0->unk4A - D_801AA2B0->unk48) * D_801AA2B0->unk30 / ONE;
    D_801AA2B0->unk8.vx = D_801AA2B0->unk10.vx + (D_801AA2B0->unk18.vx - D_801AA2B0->unk10.vx) * D_801AA2B0->unk30 / ONE;
    D_801AA2B0->unk8.vy = D_801AA2B0->unk10.vy + (D_801AA2B0->unk18.vy - D_801AA2B0->unk10.vy) * D_801AA2B0->unk30 / ONE;
    D_801AA2B0->unk8.vz = D_801AA2B0->unk10.vz + (D_801AA2B0->unk18.vz - D_801AA2B0->unk10.vz) * D_801AA2B0->unk30 / ONE;
    return done;
}

void func_801A7FE8(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801AA2B0->unk34);
    offset.vx = 0;
    offset.vy = D_801AA2B0->unk40;
    offset.vz = D_801AA2B0->unk3A;
    ApplyMatrixSV(&mtx, &offset, &moved);
    D_801AA2B0->unk0.vx = D_801AA2B0->unk8.vx + moved.vx;
    D_801AA2B0->unk0.vy = D_801AA2B0->unk8.vy + moved.vy;
    D_801AA2B0->unk0.vz = D_801AA2B0->unk8.vz + moved.vz;
    D_800E3D78 = D_801AA2B0->unk8;
    D_800E3D70 = D_801AA2B0->unk0;
    D_800FA500 = D_801AA2B0->unk46;
}

void func_801A80F4(EffectEntity *entity) {
    SVECTOR unused; // never used, but the match needs its stack space
    MATRIX mtx;
    D_801D6248_Struct *info = func_801A3A50(entity);
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    D_801AA2B0->unk30 = 0;
    switch (entity->unk068) {
    case 0:
        D_801AA2B0->unk3E = info->unk0 * 3 / 4;
        D_801AA2B0->unk44 = D_801AA2B0->unk3E / 2;
        D_801AA2B0->unk32 = 0x100;
        break;
    case 1:
        D_801AA2B0->unk3E = info->unk0;
        D_801AA2B0->unk44 = 0;
        D_801AA2B0->unk32 = 0x2AA;
        break;
    case 2:
        D_801AA2B0->unk3E = info->unk0 * 3 / 4;
        D_801AA2B0->unk44 = D_801AA2B0->unk3E / 2;
        D_801AA2B0->unk32 = 0x100;
        break;
    case 3:
        D_801AA2B0->unk3E = info->unk0 * 3 / 4;
        D_801AA2B0->unk44 = D_801AA2B0->unk3E / 2;
        D_801AA2B0->unk32 = 0x200;
        break;
    }
    D_801AA2B0->unk48 = D_800FA500;
    D_801AA2B0->unk4A = 0x240;
    {
        VECTOR distance;

        distance.vx = D_800E3D70.vx - D_800E3D78.vx;
        distance.vy = 0;
        distance.vz = D_800E3D70.vz - D_800E3D78.vz;
        D_801AA2B0->unk3C = -SquareRoot0(distance.vx * distance.vx + distance.vz * distance.vz);
    }
    D_801AA2B0->unk42 = D_800E3D70.vy - D_800E3D78.vy;
    D_801AA2B0->unk38 = D_801DE344->facing;
    D_801AA2B0->unk36 = (ratan2(D_800F02C8.m[2][2], D_800F02C8.m[0][2]) - 0x400) & 0xFFF;
    {
        SVECTOR offset;
        SVECTOR moved;

        switch (entity->unk068) {
        case 0:
        case 2:
        case 3:
            func_800B3960(slot, 0xF1, 0, &D_801AA2B0->unk18);
            if (info->unk8 == 0) {
                D_801AA2B0->unk18 = slot->pos;
            }
            D_801AA2B0->unk18.vy = 0;
            offset.vx = 0;
            offset.vy = info->unk4;
            offset.vz = 0;
            effectMatrixIdentity(&mtx);
            effectMatrixRotY(&mtx, D_801DE344->facing);
            ApplyMatrixSV(&mtx, &offset, &moved);
            D_801AA2B0->unk18.vx += moved.vx;
            D_801AA2B0->unk18.vy += moved.vy;
            D_801AA2B0->unk18.vz += moved.vz;
            break;
        case 1:
            func_800B3960(D_801DE344, 0xF1, 0, &D_801AA2B0->unk18);
            if (info->unk8 == 0) {
                D_801AA2B0->unk18 = D_801DE344->pos;
            }
            D_801AA2B0->unk18.vy = 0;
            offset.vx = info->unk2;
            offset.vy = info->unk4;
            offset.vz = 0;
            effectMatrixIdentity(&mtx);
            effectMatrixRotY(&mtx, D_801DE344->facing);
            ApplyMatrixSV(&mtx, &offset, &moved);
            D_801AA2B0->unk18.vx += moved.vx;
            D_801AA2B0->unk18.vy += moved.vy;
            D_801AA2B0->unk18.vz += moved.vz;
            break;
        }
    }
    D_801AA2B0->unk10 = D_800E3D78;
    entity->pc++;
}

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

void func_801A87C4(EffectEntity *entity) {
    RECT rect;
    u8 *name;
    u8 *text;
    EffectEntity *task;
    s32 i;

    if (entity->unk02D < 3) {
        name = getBattleCharName(entity->unk02D);
    } else {
        name = func_800B0074(entity->unk02D);
    }
    for (i = 0; i < 24; i++) {
        D_801DAC18[i] = name[i];
    }
    setRECT(&rect, 170, 30, 136, 28);
    setDialogMessage(2, D_801DAC18);
    setDialogEntityType(2, 0);
    setDialogRect(2, &rect);
    openDialogInstant(2);
    text = func_801AA00C(entity->unk02D);
    setRECT(&rect, 170, 52, 136, 128);
    setDialogMessage(0, text);
    setDialogEntityType(0, 0);
    setDialogRect(0, &rect);
    openDialogInstant(0);
    task = effectSpawnTask(&D_801DB7F8, func_801A6CE8, 0x78, entity);
    task->unk066 = 0;
    effectSpawnTask(&D_801DE2E8, func_801A4918, 0x6C, entity);
    func_801A752C(entity);
    entity->pc++;
}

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

void func_801A8A5C(EffectEntity *entity) {
    func_801A7DDC();
    closeDialogInstant(2);
    setDialogMessage(2, NULL);
    closeDialogInstant(0);
    setDialogMessage(0, NULL);
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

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

void func_801A8B84(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    EffectEntity *task;

    slot->flags |= BATTLE_SLOT_FLAG_UNK800 | BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK2000 | BATTLE_SLOT_FLAG_UNK4000;
    task = effectSpawnTask(&D_801DB7F8, func_801A85B8, 0x78, entity);
    task->unk068 = 0;
    D_801DAC08 = 1;
    effectSpawnTask(&D_801DB7F8, func_801A5FBC, 0x78, entity);
    entity->unk066 = 15;
    entity->pc++;
}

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

void func_801A8DA8(EffectEntity *entity) {
    entity->unk066--;
    if (entity->unk066 < 0) {
        effectSpawnTask(&D_801DB7F8, func_801A8ACC, 0x78, entity);
        effectSpawnTask(&D_801DE2E8, func_801A4A84, 0x6C, entity);
        effectSpawnTask(&D_801DE2E8, func_801A50F4, 0x6C, entity);
        entity->pc++;
    }
}

void func_801A8E50(EffectEntity *entity) {
    BattleEffectSlot *slot;

    if (entity->wait == 0) {
        slot = &D_800EF2D0[entity->unk02D];
        if (entity->unk02A == ((func_801A8E50_arg0 *)entity)->unk10->unk058) {
            effectSpawnTask(&D_801DB7F8, func_801A8724, 0x78, entity);
        } else if (D_801AA2B0->unk3A < -0x1FFF) {
            EffectEntity *task = effectSpawnTask(&D_801DB7F8, func_801A85B8, 0x78, entity);

            task->unk068 = 3;
        }
        effectSpawnTask(&D_801DB7F8, func_801A6A54, 0x78, entity);
        slot->flags &= ~(BATTLE_SLOT_FLAG_UNK800 | BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK2000 | BATTLE_SLOT_FLAG_UNK4000);
        entity->pc++;
    }
}

void func_801A8F64(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A8F94(EffectEntity *entity) {
}

static s32 func_801A8F9C(EffectEntity *entity) {
    EffectHandler handlers[9] = { func_801A8B84, func_801A8C3C, func_801A8CA8, func_801A8D14, func_801A8D4C, func_801A8DA8, func_801A8E50, func_801A8F64, func_801A8F94 };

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

void func_801A9064(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    EffectEntity *task;

    slot->flags |= BATTLE_SLOT_FLAG_UNK800 | BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK2000 | BATTLE_SLOT_FLAG_UNK4000;
    task = effectSpawnTask(&D_801DB7F8, func_801A85B8, 0x78, entity);
    task->unk068 = 2;
    D_801DAC08 = 1;
    effectSpawnTask(&D_801DB7F8, func_801A5FBC, 0x78, entity);
    entity->unk066 = 45;
    entity->pc++;
}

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

void func_801A9210(EffectEntity *entity) {
    D_801D6248_Struct *info = func_801A3A50(entity);

    if (info->unkE == 1) {
        D_801AA2B0->unk34 = (D_801AA2B0->unk34 + 0x40) & 0xFFF;
    }
    if (info->unk4 < -0x180) {
        D_801AA2B0->unk40 += -D_801AA2B0->unk44 / 32;
        if (D_801AA2B0->unk40 > 0) {
            D_801AA2B0->unk40 = 0;
        }
    }
    func_801A7FE8();
    if (D_801DE384 == 1) {
        D_801DAC08 = 0;
        D_801DABAE = 1;
        entity->pc++;
    }
}

void func_801A92F4(EffectEntity *entity) {
    BattleEffectSlot *slot;

    if (entity->wait == 0) {
        slot = &D_800EF2D0[entity->unk02D];
        if (entity->unk02A == ((func_801A8E50_arg0 *)entity)->unk10->unk058) {
            effectSpawnTask(&D_801DB7F8, func_801A8724, 0x78, entity);
        } else if (D_801AA2B0->unk3A < -0x1FFF) {
            EffectEntity *task = effectSpawnTask(&D_801DB7F8, func_801A85B8, 0x78, entity);

            task->unk068 = 3;
        }
        slot->flags &= ~(BATTLE_SLOT_FLAG_UNK800 | BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK2000 | BATTLE_SLOT_FLAG_UNK4000);
        entity->pc++;
    }
}

void func_801A93EC(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A941C(EffectEntity *entity) {
}

static s32 func_801A9424(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801A9064, func_801A9120, func_801A918C, func_801A9210, func_801A92F4, func_801A93EC, func_801A941C };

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

void func_801A94E8(EffectEntity *entity) {
    D_801DABAC = 0;
    D_801DABAE = 0;
    func_801A3A94(entity->unk02D);
    effectSpawnTask(&D_801DB7F8, func_801A9424, 0x78, entity);
    entity->pc++;
}

void func_801A9554(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->unk010->unk063 = 0;
        func_800BFE1C(arg0->animSet->anims[arg0->unk02A].parts);
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A95D4(EffectEntity *entity) {
}

s32 func_801A95DC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A94E8, func_801A9554, func_801A95D4 };
    SVECTOR anchor;

    if (entity->unk024 == 0) {
        effectSlotAnchor1(entity, &anchor);
        func_800C4764(D_801AD004, 0, 128);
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

void func_801A97E4(EffectEntity *entity) {
}

s32 func_801A97EC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A96C4, func_801A96D8, func_801A9740, func_801A9790,
                                  func_801A97E4 };

    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801DAC34;
    } else {
        g_effectPrimCursor = D_801DAC38;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = func_800B2B68(&D_801DAE88);
    entity->unk05E += func_800B2B68(&D_801DB7F8);
    entity->unk05E += func_800B2B68(&D_801DDA68);
    entity->unk05E += func_800B2B68(&D_801DE2E8);
    entity->unk05C++;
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

static u8 *func_801A9938(s32 arg0, u8 *arg1) {
    // Same as &arg1[arg0 & 0xFFFF], but that adds the operands in the other order and doesn't match.
    return (u8 *)((arg0 & 0xFFFF) + (s32)arg1);
}

u8 *func_801A9944(u8 arg0) {
    u8 level[8];
    u8 hp[8];
    u8 maxHp[8];
    u8 *unknown = getMenuString(113);
    u8 *hpText = unknown;
    u8 *maxHpText = unknown;
    u8 *text;

    if (!(D_800ED148.entities[arg0].controlFlags & CTRL_FLAG_2000)) {
        if (D_800ED148.entities[arg0].currentHp <= 99999) {
            hpText = func_800B04A0(D_800ED148.entities[arg0].currentHp, hp);
        }
        if (D_800ED148.entities[arg0].maxHp <= 99999) {
            maxHpText = func_800B04A0(D_800ED148.entities[arg0].maxHp, maxHp);
        }
    }
    text = getMenuString(33);
    text = func_800B0248(func_800B0248(func_800B0248(func_800B0248(text, getMenuString(11)[0], func_800B04A0(D_800ED148.entities[arg0].level, level)), getMenuString(11)[0], getMenuString(34)), getMenuString(11)[0], hpText), getMenuString(11)[18], maxHpText);
    return func_800B02AC(text);
}

void func_801A9AD0(s32 arg0) {
    u8 *words[4];
    BattleEntityData *data;
    s32 count;
    s32 i;
    u8 *text;

    if (arg0 < 3) {
        return;
    }
    for (i = 0; i < 4; i++) {
        words[i] = D_801D6FF4;
    }
    data = *D_800ED148.entities[arg0].entityData;
    count = 0;
    if (data->immunityFlags & 1) {
        words[count] = getMenuString(114);
        count++;
    }
    if (data->immunityFlags & 2) {
        words[count] = getMenuString(99);
        count++;
    }
    if (count != 0) {
        words[count] = getMenuString(36);
        text = func_800B0248(func_800B0248(func_800B0248(words[0], getMenuString(11)[0], words[1]), getMenuString(11)[0], words[2]), getMenuString(11)[0], words[3]);
        D_801DE3B8[D_801DE3D8++] = func_800B02AC(text);
    }
}

static s32 func_801A9C3C(s32 arg0, s32 arg1) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        switch (arg1) {
        case 0:
            if (D_800ED148.entities[arg0].elemDef[i] <= 600) {
                D_801DE3E0[count] = i;
                count++;
            }
            break;
        case 1:
            if (D_800ED148.entities[arg0].elemDef[i] >= 601 && D_800ED148.entities[arg0].elemDef[i] <= 799) {
                D_801DE3E0[count] = i;
                count++;
            }
            break;
        case 2:
            if (D_800ED148.entities[arg0].elemDef[i] >= 801 && D_800ED148.entities[arg0].elemDef[i] <= 899) {
                D_801DE3E0[count] = i;
                count++;
            }
            break;
        case 3:
            if (D_800ED148.entities[arg0].elemDef[i] == 900) {
                D_801DE3E0[count] = i;
                count++;
            }
            break;
        case 4:
            if (D_800ED148.entities[arg0].elemDef[i] >= 901) {
                D_801DE3E0[count] = i;
                count++;
            }
            break;
        }
    }
    return count;
}

void func_801A9D44(s32 arg0) {
    u8 *words[9];
    s32 k;
    s32 count;
    s32 i;
    s32 j;
    u8 *text;

    if (D_800ED148.entities[arg0].controlFlags & CTRL_FLAG_2000) {
        return;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 9; j++) {
            words[j] = D_801D6FF4;
        }
        count = func_801A9C3C(arg0, i);
        if (count != 0) {
            words[0] = getMenuString(i + 37);
            k = 1;
            for (j = 0; j < count; j++) {
                words[k++] = getMenuString(D_801DE3E0[j] + 101);
            }
            text = func_800B0248(words[0], getMenuString(11)[0], words[1]);
            for (j = 2; j < 9; j++) {
                text = func_800B0248(text, getMenuString(11)[0], words[j]);
            }
            D_801DE3B8[D_801DE3D8++] = func_800B02AC(text);
        }
    }
}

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

static u8 *func_801A9FD0(s32 arg0) {
    u16 *p = D_801D6FF8; // The local pointer orders the table load before the index mask for the match.

    return func_801A9938(p[arg0 & 0xFF], D_801D7138);
}

static u8 *func_801AA00C(s32 arg0) {
    return func_801AA040(D_800ED148.entities[arg0 & 0xFF].comFileId);
}

static u8 func_801AA054(s32 arg0) {
    return D_800ED148.entities[arg0 & 0xFF].comFileId;
}

static u8 *func_801AA084(u8 arg0, u8 arg1) {
    return D_801DE3B8[arg1];
}
