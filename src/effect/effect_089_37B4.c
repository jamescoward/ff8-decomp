/**
 * @file effect_089_37B4.c
 * @brief Wishing Star
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_089_37B4.h"
#include "battle/bc_object1.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "battle/bc_object9.h"
#include "effect/effect_089_2990.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/fill.h"
#include "effect/lib/rot.h"
#include "psxsdk/libc.h"

extern s32 D_801C8594[];

#define FUNC_801A536C_GTE_FLAGS 0x60000

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A3C5C_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801A3B50_arg2;

void func_801A37EC(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801C8410_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801C8410_Entry unk8[0];
} D_801C8410_Struct;

extern D_801C8410_Struct *D_801C8410;

void func_801A38F4(void);

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ MATRIX unkC;
    /** 0x02C */ s16 unk2C;
    /** 0x02E */ u8 pad2E[0x30 - 0x2E];
    /** 0x030 */ s32 unk30[0x158 / 4];
} func_801A6BF8_arg0; /* 0x188 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ s8 unk1B;
    /** 0x1C */ s8 unk1C;
    /** 0x1D */ s8 unk1D;
    /** 0x1E */ s8 unk1E;
    /** 0x1F */ s8 unk1F;
    /** 0x20 */ u8 pad20[0x30 - 0x20];
} func_801A6860_arg0; /* 0x30 */

typedef struct {
    /** 0x00 */ BattleSpriteAnim *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ u8 pad17;
} func_801A59BC_ret; /* 0x18 */

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ MATRIX unk10;
} func_801A5080_ret; /* 0x30 */

typedef struct {
    /** 0x00 */ BattleEffectSlot *unk0;
    /** 0x04 */ s32 unk4;
} func_801A7C88_target;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x14 - 0xE];
    /** 0x014 */ func_801A7C88_target unk14[4];
    /** 0x034 */ BattleEffectSlot unk34;
    /** 0x0D0 */ SVECTOR unkD0;
    /** 0x0D8 */ SVECTOR unkD8;
    /** 0x0E0 */ SVECTOR unkE0;
    /** 0x0E8 */ EffectMesh unkE8;
    /** 0x0F8 */ EffectMesh unkF8;
    /** 0x108 */ u8 pad108[0x118 - 0x108];
    /** 0x118 */ s32 unk118[0x218 / 4];
    /** 0x330 */ s32 unk330[0xEC / 4];
} func_801A7C88_arg0; /* 0x41C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ MATRIX *unk10;
    /** 0x14 */ s16 unk14[3][3];
    /** 0x26 */ s16 pad26;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 unk2D;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ u8 unk30;
    /** 0x31 */ u8 unk31;
    /** 0x32 */ u8 pad32[0x2];
} func_801A6188_entry; /* 0x34 */

// A rotation matrix without the translation of a MATRIX.
typedef struct {
    /** 0x00 */ s16 unk0[3][3];
    /** 0x12 */ s16 pad12;
} func_801A5EC0_mtx; /* 0x14 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ CVECTOR unk8;
    /** 0x0C */ CVECTOR unkC;
} func_801A5AEC_star; /* 0x10 */

typedef struct {
    /** 0x00000 */ func_801A6BF8_arg0 unk0[8];
    /** 0x00C40 */ func_801A6860_arg0 unkC40[32];
    /** 0x01240 */ func_801A59BC_ret unk1240[512];
    /** 0x04240 */ func_801A5080_ret unk4240[128];
    /** 0x05A40 */ func_801A7C88_arg0 unk5A40;
    /** 0x05E5C */ s32 unk5E5C[0x48 / 4];
    /** 0x05EA4 */ func_801A6188_entry unk5EA4[120];
    /** 0x07704 */ func_801A5EC0_mtx unk7704[64];
    /** 0x07C04 */ func_801A5AEC_star unk7C04[8][128];
    /** 0x0BC04 */ u8 unkBC04[0x8800];
    /** 0x14404 */ BattleGfx unk14404;
    /** 0x1888C */ func_800BB368_out unk1888C[1024];
    /** 0x1A88C */ u8 unk1A88C[2][0x10000];
    /** 0x3A88C */ u8 unk3A88C[1];
} D_801C840C_Struct;

extern D_801C840C_Struct *D_801C840C;
extern EffectAnimSet *D_801C8294;
extern BattleEffectSlot *D_801C8298;
extern func_801A59BC_ret *D_801C82A0;
extern func_801A5080_ret *D_801C82A4;
extern func_800B2A84_List D_801C82A8;
extern func_800B2A84_List D_801C82B8;
extern func_800B2A84_List D_801C82C8;
extern func_800B2A84_List D_801C82D8;
extern void *D_801C82FC;
extern s32 D_801C8300;
extern SVECTOR D_801C8304;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} D_801C85B0_Entry;

extern D_801C85B0_Entry D_801C85B0[4];

typedef struct {
    /** 0x00 */ CVECTOR unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C833C_Entry; /* 0x10 */

extern D_801C833C_Entry D_801C833C[8];

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C83BC_Entry; /* 0x10 */

extern D_801C83BC_Entry D_801C83BC[];
extern SubEntry *D_801C85D0;
extern BattleSpriteAnim D_801B9628;
extern BattleSpriteAnim D_801B936C;
extern s32 D_801B930C[];

// The mesh, the attachment and the colour of a D_800EF738 entry, which BattleTint has as bytes.
typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ CVECTOR unk28;
} func_801A3EC0_tint; /* 0x2C */

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A4608_vec;

typedef struct {
    /** 0x0 */ func_801A4608_vec unk0;
    /** 0x6 */ func_801A4608_vec unk6;
} func_801A4608_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A3F9C_work; /* 0x4C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ BattleEffectPrim unk28;
} func_801A6918_work; /* 0x80 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ u32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
} func_801A4C04_work; /* 0x4C */

// One textured triangle pair of a stream: the colour word, four corner numbers counted in words,
// and the texture words.
typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
} func_801A4C04_face;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ MATRIX unk40;
    /** 0x60 */ s32 unk60;
} func_801A5AEC_work; /* 0x64 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A93E8_arg0; /* 0x14 */

extern func_801A93E8_arg0 D_801C82E8;
extern D_801C840C_Struct D_801C85D4;
extern u8 D_801D09F4[];

s32 func_801A93E8(func_801A93E8_arg0 *arg0);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ BattleEffectPrim unk20;
} func_801A6BF8_work; /* 0x78 */

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A93E8_bounds;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ SVECTOR unk4[3];
    /** 0x1C */ SVECTOR unk1C;
} func_801A6314_work; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[3];
    /** 0x0A */ u8 padA[0x14 - 0xA];
} func_801A6314_face; /* 0x14 */

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ func_801A2ABC_arg0 unk30;
} func_801A7C88_workA; /* 0x9C */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A2ABC_arg0 unk20;
} func_801A7C88_workB; /* 0x8C */

extern u8 D_801A9B88[];
extern u8 D_801A9CC8[];
extern u8 D_801A9FF8[];
extern s32 D_801B2DDC[];
extern s32 D_801B5564[];
extern s32 D_801B5F2C[];
extern BattleSpriteAnim D_801B94B0;
extern EffectPoseModel D_801B97D4;
extern EffectPoseModel D_801BF1A4;
extern EffectPoseModel D_801BF434;
extern EffectPoseModel D_801C2E24;
extern u8 D_801C829D;
extern u8 D_801C829E;
extern SVECTOR D_801C830C[4];
extern SVECTOR D_801C832C[2];
extern u16 D_801C8394[];
extern func_801A3B50_arg2 D_801AA230;
extern func_800B3B54_arg2 D_801AE364;
extern s32 D_801AF384[];
extern s32 D_801AFF74[];
extern EffectPoseModel D_801BCCE4;

s32 func_801A73A4(func_801A6BF8_arg0 *arg0);
s32 func_801A7C88(func_801A7C88_arg0 *arg0);
#define FUNC_801A5F8C_COLOR_FT3 0x24808080
#define FUNC_801A79A0_COLOR_FT4 0x2E404040

void *func_801A536C(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3);
func_801A59BC_ret *func_801A59BC(void);

void func_801A37B4(D_801C8410_Struct *arg0) {
    D_801C8410 = arg0;
    arg0->unk0 = 0;
    D_801C8410->unk1 = 0;
    D_801C8410->unk3 = D_801C8410->unk4 = 0;
    D_801C8410->unk2 = 1;
}

void func_801A37EC(s32 arg0) {
    D_801C8410_Entry *entry = &D_801C8410->unk8[D_801C8410->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801C8410->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801C8410->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801C8410->unk2);
        D_801C8410->unk1 = entry->unk0 - 3;
    } else {
        D_801C8410->unk1 = 0;
    }
    D_801C8410->unk4++;
    D_801C8410->unk0 = 0;
}

void func_801A38BC(s16 arg0, u8 *arg1, s16 arg2) {
    D_801C8410_Struct *queue = D_801C8410;
    D_801C8410_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A38F4(void) {
    D_801C8410_Entry *entry;

    if (D_801C8410->unk0 == 0) {
        if (D_801C8410->unk4 < D_801C8410->unk3) {
            entry = &D_801C8410->unk8[D_801C8410->unk4];
            if (D_801C8410->unk1 != 0) {
                D_801C8410->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A37EC);
                D_801C8410->unk0 = 1;
            }
        } else if (D_801C8410->unk1 != 0) {
            D_801C8410->unk1--;
        }
    }
}

s32 func_801A39A0(void) {
    if (D_801C8410->unk3 != D_801C8410->unk4 || D_801C8410->unk0 != 0 || D_801C8410->unk2 == 0 || D_801C8410->unk1 != 0) {
        func_801A38F4();
        return 1;
    }
    D_801C8410->unk3 = D_801C8410->unk4 = 0;
    D_801C8410->unk2 = 1;
    return 0;
}

s32 func_801A3A28(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C8410->unk4 && D_801C8410->unk2 != 0 && D_801C8410->unk1 == 0) || arg0 + 1 < D_801C8410->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A38F4();
    }
    return passed;
}

s32 func_801A3ABC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C8410->unk4 && D_801C8410->unk2 != 0 && D_801C8410->unk1 == 0) || arg0 + 1 < D_801C8410->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A38F4();
    }
    return passed;
}

static void func_801A3B50(BattleEffectSlot *arg0, EffectMesh *arg1, func_801A3B50_arg2 *arg2) {
    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = arg1;
    arg0->unk060.unk00C.unk0.bytes[1] = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

static void func_801A3BCC(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_801A3BFC(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static s32 func_801A3C5C(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_801A3C5C_work *work = func_800B3698(sizeof(func_801A3C5C_work));

    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk04 = arg1;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    *(s32 *)&work->unk20.unk1C.cv = arg0->unk028.word;
    *(u32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;

    arg2 = func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A3C5C_work));
    return arg2;
}

void func_801A3D54(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801C8594[i] = D_800EF2D0[i].flags;
    }
}

void func_801A3D8C(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A3DCC(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801C8594[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

void func_801A3E2C(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A3E68(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801C8594[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

void func_801A3EC0(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_800BD1B4(&((func_801A3EC0_tint *)D_800EF738)[i].unk14, &D_800F02C8);
        if (D_800EF738[i].unk001_0) {
            D_800EF738[i].unk001_1 = 1;
        }
    }
    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801C8594[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

void func_801A3F9C(BattleGfx *arg0) {
    func_801A3F9C_work *work = func_800B3698(sizeof(func_801A3F9C_work));
    BattleEffectSlot *slot;
    struct EffectAttachment *attachment;
    s32 i;

    work->unk20.unk18 = 320;
    work->unk20.unk1A = 216;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk20 = -1;
    work->unk20.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk20.unk10 = D_800FA4FC;
    for (i = 0; i < 4; i++) {
        if (D_800EF738[i].unk001_0) {
            func_800BC420(&((func_801A3EC0_tint *)D_800EF738)[i].unk14);
            func_800BD1B4(&((func_801A3EC0_tint *)D_800EF738)[i].unk14, &D_800F02C8);
            work->unk20.unk1C.cv = ((func_801A3EC0_tint *)D_800EF738)[i].unk28;
            work->unk20.unk24 = D_800EF738[i].level;
            D_800FA5F0 = func_800BB1B4(&((func_801A3EC0_tint *)D_800EF738)[i].unk4, &work->unk20, (u32 *)arg0 + D_801C85B0[i].unk0, D_801C85B0[i].unk4, D_800FA5F0);
            D_800EF738[i].unk001_1 = 0;
        }
    }
    for (i = 3; i < 7; i++) {
        slot = &D_800EF2D0[i];
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
            CompMatrix(&D_800F02C8, &slot->mtx, &work->unk0);
            D_800FA5F0 = func_800BC060(slot, arg0->unk4040, 0x10, D_800FA5F0);
            func_800BD1B4(&slot->unk060, &work->unk0);
            work->unk20.unk18 = 320;
            work->unk20.unk14 = 0;
            work->unk20.unk16 = 0;
            work->unk20.unk1A = 216;
            work->unk20.unk04 = (func_800BB368_out *)D_800F085C;
            attachment = &slot->unk060;
            *(s32 *)&work->unk20.unk1C.cv = slot->unk028.word;
            *(s32 *)&work->unk20.unk28 = 0;
            work->unk20.unk20 = slot->unk07C;
            D_800FA5F0 = func_800BB1B4(attachment->mesh, &work->unk20, arg0->ot, 4, D_800FA5F0);
            func_800BC420(attachment);
            attachment = slot->unk078;
            if (attachment != NULL) {
                work->unk20.unk20 = -1;
                func_800BD1B4(attachment, &work->unk0);
                D_800FA5F0 = func_800BB1B4(attachment->mesh, &work->unk20, arg0->ot, 4, D_800FA5F0);
                func_800BC420(attachment);
            }
        }
    }
    func_800B36B8(sizeof(func_801A3F9C_work));
}

void func_801A4248(BattleGfx *arg0) {
    DRAWENV env;
    DRAWENV other;
    RECT window;
    s32 unused[2]; // never used, but the stack frame only matches the original with it
    DR_MODE *mode;
    DR_ENV *draw;
    u32 *last = &arg0->unk4064[0x108];

    ClearOTagR(arg0->unk0000, sizeof(BattleGfx) / 4);
    GetDrawEnv(&env);
    env.ofs[0] = env.ofs[0] == 0 ? 320 : 0;
    window.w = window.h = 256;
    window.x = window.y = 0;
    mode = (DR_MODE *)D_800FA5F0;
    D_800FA5F0 = (s32)(mode + 1);
    SetDrawMode(mode, env.dfe, env.dtd, env.tpage, &window);
    addPrim(&arg0->unk0000[1], mode);
    draw = (DR_ENV *)D_800FA5F0;
    D_800FA5F0 = (s32)(draw + 1);
    SetDefDrawEnv(&other, env.ofs[0], env.ofs[1], 320, 216);
    other.tpage = env.tpage;
    other.dtd = 0;
    other.dfe = env.dfe;
    other.isbg = 0;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(&arg0->unk0000[1], draw);
    func_801A3F9C(arg0);
    draw = (DR_ENV *)D_800FA5F0;
    D_800FA5F0 = (s32)(draw + 1);
    SetDefDrawEnv(&other, 384, 256, 320, 216);
    other.tpage = env.tpage;
    other.dtd = env.dtd;
    other.dfe = env.dfe;
    other.isbg = 1;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(&arg0->unk4064[0x108], draw);
    addPrims(&D_800FA5E8->unk4064[0x105], last, arg0->unk0000);
}

static void func_801A4494(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

void func_801A451C(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    MATRIX m;
    EffectJoint *joints = arg0->unk060.mesh->skeleton->joints;

    func_800BC420(&arg0->unk060);
    CompMatrix(&arg0->mtx, &joints[arg1->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg1);
    gte_rt();
    gte_stsv(arg2);
}

void func_801A4608(func_801A4608_arg0 *arg0, func_801A4608_arg0 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 last = arg5 - 1;

    arg5 = (arg4 << 12) / last;
    D_800F02A0 = (arg3 - arg2) * arg4 / last + arg2;
    gte_lddp(ONE - arg5);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg5);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(ONE - arg5);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg5);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

void func_801A4748(func_801A4608_arg0 *arg0, func_801A4608_arg0 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    D_800F02A0 = (arg3 - arg2) * arg4 / 4096 + arg2;
    gte_lddp(ONE - arg4);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg4);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(ONE - arg4);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg4);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

void func_801A486C(s32 arg0, s32 arg1, s32 arg2) {
    MATRIX turnY;
    MATRIX turnX;
    SVECTOR dir;

    effectMatrixSetRotY(arg1, &turnY);
    if (arg0 != 0) {
        effectMatrixSetRotX(arg0, &turnX);
        MulMatrix0(&turnX, &turnY, &turnY);
    }
    D_800E3D70.vy = D_800E3D78.vy + ((D_800E3D70.vy - D_800E3D78.vy) * arg2 >> 12);
    dir.vx = (D_800E3D70.vx - D_800E3D78.vx) * arg2 >> 12;
    dir.vy = (D_800E3D70.vy - D_800E3D78.vy) * arg2 >> 12;
    dir.vz = (D_800E3D70.vz - D_800E3D78.vz) * arg2 >> 12;
    ApplyMatrixSV(&turnY, &dir, &dir);
    D_800E3D70.vx = D_800E3D78.vx + dir.vx;
    D_800E3D70.vy = D_800E3D78.vy + dir.vy;
    D_800E3D70.vz = D_800E3D78.vz + dir.vz;
}

void func_801A49C0(void) {
    s32 count = D_801C8294->anims->unk010 >> 3;

    while (--count != -1) {
        func_800BFE1C(D_801C85D0);
        D_801C85D0++;
    }
}

POLY_F4 *func_801A4A40(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

void func_801A4AFC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 end;
    s32 last;

    if (arg0 < arg4) {
        D_800FA5F0 = (s32)func_801A4A40(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, (POLY_F4 *)D_800FA5F0);
    } else {
        end = arg5 + arg4;
        if (arg0 < end) {
            D_800FA5F0 = (s32)func_801A4A40(arg1, arg2, arg3, ONE, (POLY_F4 *)D_800FA5F0);
        } else {
            last = end - 1;
            D_800FA5F0 = (s32)func_801A4A40(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg6, (POLY_F4 *)D_800FA5F0);
        }
    }
}

void func_801A4BCC(void) {
    func_801A5080_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 128, entry = D_801C840C->unk4240; i != 0; i--, entry++) {
        entry->unk0 = 0;
    }
    D_801C82A4 = D_801C840C->unk4240;
}

void func_801A4C04(void) {
    s32 i;
    POLY_FT4 *prim = D_801C82FC;
    u32 *ot = D_800FA5E8->ot;
    func_801A4C04_work *work = func_800B3698(sizeof(func_801A4C04_work));
    func_801A5080_ret *entry;
    D_801C83BC_Entry *kind;
    func_801A4C04_face *face;
    SVECTOR *verts;
    s32 *stream;
    s32 uv;

    effectMatrixSetRotY(0, &work->unk20);
    // The match needs the count to go down.
    for (i = 128, entry = D_801C840C->unk4240; i != 0; i--, entry++) {
        if (entry->unk0 != 0) {
            kind = &D_801C83BC[entry->unk1];
            stream = kind->unk0;
            verts = (SVECTOR *)(stream + 2);
            stream = (s32 *)((u8 *)stream + stream[0]);
            work->unk20.m[0][0] = entry->unk4;
            work->unk20.m[1][1] = entry->unk6;
            work->unk20.m[2][2] = entry->unk8;
            face = (func_801A4C04_face *)(stream + 4);
            MulMatrix0(&entry->unk10, &work->unk20, &work->unk0);
            work->unk0.t[0] = entry->unk10.t[0];
            work->unk0.t[1] = entry->unk10.t[1];
            work->unk0.t[2] = entry->unk10.t[2];
            gte_SetRotMatrix(&D_800F02C8);
            gte_ldclmv(&work->unk0.m[0][0]);
            gte_rtir();
            gte_stclmv(&work->unk0.m[0][0]);
            gte_ldclmv(&work->unk0.m[0][1]);
            gte_rtir();
            gte_stclmv(&work->unk0.m[0][1]);
            gte_ldclmv(&work->unk0.m[0][2]);
            gte_rtir();
            gte_stclmv(&work->unk0.m[0][2]);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldlv0(work->unk0.t);
            gte_rt();
            gte_stlvnl(work->unk0.t);
            gte_SetRotMatrix(&work->unk0);
            gte_SetTransMatrix(&work->unk0);
            gte_SetFarColor(kind->unk4, kind->unk5, kind->unk6);
            gte_ldv3((s32 *)verts + face->unk4[0], (s32 *)verts + face->unk4[1], (s32 *)verts + face->unk4[2]);
            gte_rtpt();
            setlen(prim, 9);
            *(s32 *)&prim->r0 = face->unk0;
            *(s32 *)&prim->u0 = face->unkC;
            *(s32 *)&prim->u1 = face->unk10;
            uv = face->unk14;
            *(s32 *)&prim->u2 = uv;
            *(s32 *)&prim->u3 = uv >> 16;
            gte_stflg(&work->unk40);
            if (!(work->unk40 & FUNC_801A536C_GTE_FLAGS)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0((s32 *)verts + face->unk4[3]);
                gte_rtps();
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&work->unk44);
                gte_ldrgb(&prim->r0);
                work->unk48 = entry->unk2;
                gte_lddp(work->unk48);
                gte_dpcs();
                gte_strgb(&prim->r0);
                addPrim(&ot[work->unk44 >> 2], prim);
                prim++;
            }
        }
    }
    func_800B36B8(sizeof(func_801A4C04_work));
    D_801C82FC = prim;
}

func_801A5080_ret *func_801A5080(void) {
    func_801A5080_ret *entry = D_801C82A4;
    s32 i;

    if (entry->unk0 == 0) {
found:
        if (entry >= &D_801C840C->unk4240[127]) {
            D_801C82A4 = D_801C840C->unk4240;
        } else {
            D_801C82A4 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = 128, entry = D_801C840C->unk4240; i != 0; i--, entry++) {
        if (entry->unk0 == 0) {
            goto found;
        }
    }
    return NULL;
}

void func_801A5100(void) {
    func_801A5080_ret *entry;
    func_801A59BC_ret *spark;
    D_801C83BC_Entry *kind;
    s32 i;

    // The match needs the count to go down.
    for (i = 128, entry = D_801C840C->unk4240; i != 0; entry++, i--) {
        if (entry->unk0 != 0) {
            kind = &D_801C83BC[entry->unk1];
            if (--entry->unk0 == 0) {
                if (kind->unk7 != 0) {
                    spark = func_801A59BC();
                    if (spark != NULL) {
                        spark->unk4.vx = entry->unk10.t[0];
                        spark->unk4.vy = entry->unk10.t[1];
                        spark->unk4.vz = entry->unk10.t[2];
                        spark->unkC.pad = 0x800;
                        spark->unk4.pad = 16;
                        spark->unk0 = &D_801B9628;
                        spark->unkC.vx = entry->unk10.m[0][1] >> 7;
                        spark->unkC.vy = entry->unk10.m[1][1] >> 7;
                        spark->unkC.vz = entry->unk10.m[2][1] >> 7;
                        *(s32 *)&spark->unk14 = 0; // clears unk14 to pad17 as one word
                    }
                }
            } else {
                entry->unk2 += kind->unk8;
                entry->unk4 += kind->unkA;
                entry->unk6 += kind->unkC;
                entry->unk8 += kind->unkE;
                entry->unk10.t[0] += entry->unkA;
                entry->unk10.t[1] += entry->unkC;
                entry->unk10.t[2] += entry->unkE;
                entry->unkA -= entry->unk10.m[0][1] / 80;
                entry->unkC -= entry->unk10.m[1][1] / 80;
                entry->unkE -= entry->unk10.m[2][1] / 80;
            }
        }
    }
}

void func_801A5334(void) {
    func_801A59BC_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 512, entry = D_801C840C->unk1240; i != 0; i--, entry++) {
        entry->unk4.pad = 0;
    }
    D_801C82A0 = D_801C840C->unk1240;
}

void *func_801A536C(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    POLY_FT4 *p = arg3;
    POLY_FT4 *next;
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    DR_TPAGE *tpage;
    s32 i;
    s32 flags;
    s32 w;
    s32 h;
    s32 uv;

    for (i = 0; i < count; i++, sprite++) {
        arg0->m.m[2][1] = 0;
        arg0->m.m[2][0] = 0;
        arg0->m.m[1][2] = 0;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][2] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[2][2] = ONE;
        flags = sprite->flags;
        arg0->m.m[0][0] = sprite->scaleX;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[1][1] = sprite->scaleY;
        w = sprite->w;
        h = sprite->h;
        arg0->corners[2].vx = -(w << 3);
        arg0->corners[0].vx = -(w << 3);
        arg0->corners[3].vx = w << 3;
        arg0->corners[1].vx = w << 3;
        arg0->corners[1].vy = -(h << 3);
        arg0->corners[0].vy = -(h << 3);
        arg0->corners[3].vy = h << 3;
        arg0->corners[2].vy = h << 3;
        arg0->m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->m.t[2] = 0;
        gte_SetRotMatrix(&arg0->mtx);
        gte_ldclmv(&arg0->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        p->r0 = sprite->shade;
        p->g0 = sprite->shade;
        p->b0 = sprite->shade;
        setcode(p, sprite->code);
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->m.m[0][1]);
        gte_ldclmv(&arg0->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        gte_stclmv(&arg0->m.m[0][2]);
        gte_SetTransMatrix(&arg0->mtx);
        gte_ldlv0(arg0->m.t);
        gte_rt();
        p->v1 = sprite->v;
        gte_stlvnl(arg0->m.t);
        gte_SetRotMatrix(&arg0->m);
        gte_SetTransMatrix(&arg0->m);
        gte_ldv3(&arg0->corners[0], &arg0->corners[1], &arg0->corners[2]);
        gte_rtpt();
        uv = sprite->u + w;
        if (uv > 0xFF) {
            uv = 0xFF;
        }
        p->u3 = uv;
        p->u1 = uv;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & FUNC_801A536C_GTE_FLAGS)) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->corners[3]);
            gte_rtps();
            uv = sprite->v + h;
            if (uv > 0xFF) {
                uv = 0xFF;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            if (arg0->flags & BATTLE_SPRITE_FLAG_ADDITIVE) {
                next = p + 1;
                setlen(next, 1);
                tpage = (DR_TPAGE *)next;
                next = (POLY_FT4 *)(tpage + 1);
                tpage->code[0] = _get_mode(0, 1, getTPage(0, 1, 0, 0));
                addPrim(&arg1[arg2], tpage);
                addPrim(&arg1[arg2], p);
                p = next;
            } else {
                addPrim(&arg1[arg2], p);
                p++;
            }
        }
    }
    return p;
}

void func_801A57E4(void) {
    BattleSpritePrim *work;
    func_801A59BC_ret *entry;
    BattleSpriteAnim *anim;
    s32 *word;
    u16 *offsets;
    s32 count;
    s32 frame;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    entry = D_801C840C->unk1240;
    // The match needs both counts to go down.
    for (i = 512; i != 0; entry++, i--) {
        if (entry->unk4.pad != 0) {
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldv0(&entry->unk4);
            gte_rt();
            gte_stlvnl(work->mtx.t);
            word = (s32 *)&work->mtx;
            for (j = 5; j != 0; j--) {
                *word++ = 0;
            }
            work->mtx.m[0][0] = work->mtx.m[1][1] = work->mtx.m[2][2] = entry->unkC.pad;
            anim = entry->unk0;
            work->anim = anim;
            offsets = anim->offsets;
            count = (s16)anim->frameCount;
            frame = (entry->unk4.pad - 1) % count;
            frame++;
            count -= frame;
            anim = (BattleSpriteAnim *)((u8 *)anim + (s16)offsets[count]);
            work->sprites = (BattleSprite *)anim;
            work->spriteCount = *(s32 *)anim;
            if (work->spriteCount < 0) {
                work->spriteCount &= ~BATTLE_SPRITE_COUNT_FLAG;
                work->flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
            }
            work->sprites = (BattleSprite *)((s32 *)work->sprites + 1);
            D_801C82FC = func_801A536C(work, D_800FA5E8->ot, 2, D_801C82FC);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

func_801A59BC_ret *func_801A59BC(void) {
    func_801A59BC_ret *entry = D_801C82A0;
    s32 i;

    if (entry->unk4.pad == 0) {
found:
        if (entry >= &D_801C840C->unk1240[511]) {
            D_801C82A0 = D_801C840C->unk1240;
        } else {
            D_801C82A0 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = 512, entry = D_801C840C->unk1240; i != 0; i--, entry++) {
        if (entry->unk4.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

void func_801A5A3C(void) {
    func_801A59BC_ret *entry = D_801C840C->unk1240;
    s32 i = 512;

    do {
        if (entry->unk4.pad != 0) {
            entry->unk4.pad--;
            entry->unk4.vx += entry->unkC.vx;
            entry->unk4.vy += entry->unkC.vy;
            entry->unk4.vz += entry->unkC.vz;
            entry->unkC.vx += entry->unk14 << 2;
            entry->unkC.vy += entry->unk15 << 2;
            entry->unk4.vz += entry->unk16 << 2;
        }
        i--;
        entry++;
    } while (i != 0);
}

#ifdef NON_MATCHING
void *func_801A5AEC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5) {
    TILE_1 *prim = arg5;
    func_801A5AEC_star *star = D_801C840C->unk7C04[0];
    func_801A5AEC_work *work = func_800B3698(sizeof(func_801A5AEC_work));
    s32 i;
    s32 j;

    *(s32 *)&work->unk0.m[0][0] = *(s32 *)&D_800F02C8.m[0][0];
    *(s32 *)&work->unk0.m[0][2] = *(s32 *)&D_800F02C8.m[0][2];
    *(s32 *)&work->unk0.m[1][1] = *(s32 *)&D_800F02C8.m[1][1];
    *(s32 *)&work->unk0.m[2][0] = *(s32 *)&D_800F02C8.m[2][0];
    work->unk0.m[2][2] = D_800F02C8.m[2][2];
    work->unk0.t[0] = arg1;
    work->unk0.t[1] = arg2;
    work->unk0.t[2] = arg3;
    ApplyMatrixLV(&work->unk0, (VECTOR *)work->unk0.t, (VECTOR *)work->unk0.t);
    work->unk0.t[0] += D_800F02C8.t[0];
    work->unk0.t[1] += D_800F02C8.t[1];
    work->unk0.t[2] += D_800F02C8.t[2];
    for (i = 0; i < 8; i++) {
        effectMatrixSetRotX(D_801C833C[i].unkC, &work->unk40);
        effectMatrixSetRotY(D_801C833C[i].unkE, &work->unk20);
        MulMatrix0(&work->unk20, &work->unk40, &work->unk40);
        MulMatrix0(&work->unk0, &work->unk40, &work->unk40);
        SetRotMatrix(&work->unk40);
        SetTransMatrix(&work->unk0);
        // The match needs the count to go down.
        for (j = 128; j != 0; star++, j--) {
            if (star->unk0.pad < arg4) {
                gte_ldv0(&star->unk0);
                gte_rtps();
                gte_stsxy(&prim->x0);
                gte_stszotz(&work->unk60);
                if (work->unk60 > 0) {
                    if (star->unk8.cd != 0) {
                        gte_lddp(star->unk8.cd << 4);
                        gte_ldcv(&star->unk8);
                        gte_gpf1();
                        gte_lddp(ONE - (star->unk8.cd << 4));
                        gte_ldcv(&star->unkC);
                        gte_gpl1();
                        gte_stcv(&prim->r0);
                    } else {
                        *(s32 *)&prim->r0 = *(s32 *)&star->unk8;
                    }
                    setTile1(prim);
                    work->unk60 = (work->unk60 >> 2) + arg0;
                    if (work->unk60 < 0) {
                        work->unk60 = 0;
                    }
                    addPrim(&D_800FA5E8->ot[work->unk60], prim);
                    prim++;
                }
            }
        }
    }
    // The original counts back down without doing anything.
    do {
        i--;
    } while (i != 0);
    func_800B36B8(sizeof(func_801A5AEC_work));
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5AEC);
#endif

void func_801A5E24(void) {
    func_801A5AEC_star *star;
    s32 count;
    s32 i;
    u16 weight;

    // The match needs the count to go down.
    for (count = 1024, star = D_801C840C->unk7C04[0]; count != 0; count--, star++) {
        weight = star->unk8.cd;
        weight += (s8)star->unkC.cd;
        if (weight >= 256) {
            star->unk8.cd = ~weight;
            star->unkC.cd = -star->unkC.cd;
        } else {
            star->unk8.cd = weight;
        }
    }
    for (i = 0; i < 8; i++) {
        D_801C833C[i].unkC += D_801C833C[i].unk8;
        D_801C833C[i].unkE += D_801C833C[i].unkA;
    }
}

void func_801A5EC0(void) {
    SVECTOR turn;
    VECTOR scale;
    func_801A6188_entry *entry;
    func_801A5EC0_mtx *mtx;
    s32 i;

    // The match needs both counts to go down.
    for (i = 120, entry = D_801C840C->unk5EA4; i != 0; i--, entry++) {
        entry->unk0.pad = 0;
    }
    for (i = 64, mtx = D_801C840C->unk7704; i != 0; i--, mtx++) {
        turn.vx = (rand() & 0x1FF) - 0x100;
        turn.vy = (rand() & 0x1FF) - 0x100;
        turn.vz = (rand() & 0x1FF) - 0x100;
        RotMatrix(&turn, (MATRIX *)mtx);
        scale.vx = scale.vy = scale.vz = 0xF00 - (rand() & 0x1FF);
        ScaleMatrix((MATRIX *)mtx, &scale);
    }
}

void func_801A5F8C(void) {
    POLY_FT3 *prim = (POLY_FT3 *)D_800FA5F0;
    func_801A6188_entry *entry;
    s32 clip;
    s32 i;

    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    // The match needs the count to go down.
    for (i = 120, entry = D_801C840C->unk5EA4; --i != -1; entry++) {
        if (entry->unk0.pad != 0) {
            *(s32 *)&prim->u0 = *(s32 *)&entry->unk28;
            *(s32 *)&prim->u1 = *(s32 *)&entry->unk2C;
            *(u16 *)&prim->u2 = *(u16 *)&entry->unk30;
            prim->x0 = entry->unk0.vx + entry->unk14[0][0];
            prim->y0 = entry->unk0.vy + entry->unk14[0][1];
            prim->x1 = entry->unk0.vx + entry->unk14[1][0];
            prim->y1 = entry->unk0.vy + entry->unk14[1][1];
            prim->x2 = entry->unk0.vx + entry->unk14[2][0];
            prim->y2 = entry->unk0.vy + entry->unk14[2][1];
            clip = (u16)prim->x0 > 320;
            if ((u16)prim->x1 > 320) {
                clip |= 2;
            }
            if ((u16)prim->x2 > 320) {
                clip |= 4;
            }
            if ((u16)prim->y0 > 216) {
                clip |= 0x10;
            }
            if ((u16)prim->y1 > 216) {
                clip |= 0x20;
            }
            if ((u16)prim->y2 > 216) {
                clip |= 0x40;
            }
            if ((clip & 7) != 7 && (clip & 0x70) != 0x70) {
                setlen(prim, 7);
                *(s32 *)&prim->r0 = FUNC_801A5F8C_COLOR_FT3;
                addPrim(&D_800FA5E8->ot[0x3EF], prim);
                prim++;
            }
        }
    }
    D_800FA5F0 = (s32)prim;
}

void func_801A6188(s32 arg0) {
    func_801A6188_entry *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 120, entry = D_801C840C->unk5EA4; i != 0; entry++, i--) {
        if (entry->unk0.pad == 0) {
            continue;
        }
        if (entry->unkE >= arg0) {
            continue;
        }
        gte_SetRotMatrix(entry->unk10);
        gte_ldv0(entry->unk14[0]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(entry->unk14[0]);
        gte_func_801A459C(entry->unk14[1]);
        gte_mvmva(1, 0, 0, 3, 0);
        if (*(s32 *)entry->unk14[0] == 0 && entry->unk14[0][2] == 0) {
            entry->unk0.pad = 0;
            continue;
        }
        gte_stsv(entry->unk14[1]);
        gte_ldv0(entry->unk14[2]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(entry->unk14[2]);
        entry->unk0.vx += entry->unk8;
        entry->unk0.vy += entry->unkA;
        entry->unk0.vz += entry->unkC;
    }
}

#ifdef NON_MATCHING
void func_801A6314(s32 *arg0, SVECTOR *arg1) {
    D_801C840C_Struct *data = D_801C840C;
    func_801A6314_work *work = func_800B3698(sizeof(func_801A6314_work));
    func_801A6188_entry *entry = data->unk5EA4;
    s32 *verts = arg0 + 2;
    func_801A6314_face *face;
    SVECTOR centre;
    SVECTOR first;
    VECTOR squares;
    s32 count;
    s32 smallest;
    s32 length;
    s32 zeros;
    s32 lowest;
    s16 page;
    s32 i;

    work->unk0 = (s32 *)((u8 *)arg0 + arg0[0] + 8);
    work->unk1C = *arg1;
    count = work->unk0[0];
    work->unk0++;
    face = (func_801A6314_face *)work->unk0;
    for (i = 0; i < count; i++, face++, entry++) {
        work->unk4[0] = *(SVECTOR *)&verts[face->unk4[0]];
        work->unk4[1] = *(SVECTOR *)&verts[face->unk4[1]];
        work->unk4[2] = *(SVECTOR *)&verts[face->unk4[2]];
        entry->unk0.vx = centre.vx = (work->unk4[0].vx + work->unk4[1].vx + work->unk4[2].vx) / 3;
        entry->unk0.vy = centre.vy = (work->unk4[0].vy + work->unk4[1].vy + work->unk4[2].vy) / 3;
        entry->unk0.vz = centre.vz = (work->unk4[0].vz + work->unk4[1].vz + work->unk4[2].vz) / 3;
        lowest = work->unk4[0].vx;
        smallest = 0;
        if (work->unk4[1].vx < lowest) {
            lowest = work->unk4[1].vx;
            smallest = 1;
        }
        // The corner furthest to the left comes first. The fourth halfwords stay where they are.
        first = work->unk4[0];
        if (work->unk4[2].vx < lowest) {
            work->unk4[0].vx = work->unk4[2].vx;
            work->unk4[0].vy = work->unk4[2].vy;
            work->unk4[0].vz = work->unk4[2].vz;
            work->unk4[2].vx = work->unk4[1].vx;
            work->unk4[2].vy = work->unk4[1].vy;
            work->unk4[2].vz = work->unk4[1].vz;
            work->unk4[1].vx = first.vx;
            work->unk4[1].vy = first.vy;
            work->unk4[1].vz = first.vz;
        } else if (smallest == 1) {
            work->unk4[0].vx = work->unk4[1].vx;
            work->unk4[0].vy = work->unk4[1].vy;
            work->unk4[0].vz = work->unk4[1].vz;
            work->unk4[1].vx = work->unk4[2].vx;
            work->unk4[1].vy = work->unk4[2].vy;
            work->unk4[1].vz = work->unk4[2].vz;
            work->unk4[2].vx = first.vx;
            work->unk4[2].vy = first.vy;
            work->unk4[2].vz = first.vz;
        }
        entry->unk14[0][0] = work->unk4[0].vx - centre.vx;
        entry->unk14[0][1] = work->unk4[0].vy - centre.vy;
        entry->unk14[0][2] = work->unk4[0].vz - centre.vz;
        entry->unk14[1][0] = work->unk4[1].vx - centre.vx;
        entry->unk14[1][1] = work->unk4[1].vy - centre.vy;
        entry->unk14[1][2] = work->unk4[1].vz - centre.vz;
        entry->unk14[2][0] = work->unk4[2].vx - centre.vx;
        entry->unk14[2][1] = work->unk4[2].vy - centre.vy;
        entry->unk14[2][2] = work->unk4[2].vz - centre.vz;
        entry->unk2A = 0;
        page = work->unk4[0].vx & 0xFFC0;
        entry->unk2E = getTPage(2, 1, page + 384, 256);
        entry->unk28 = work->unk4[0].vx - page;
        entry->unk29 = work->unk4[0].vy;
        entry->unk2C = work->unk4[1].vx - page;
        entry->unk2D = work->unk4[1].vy;
        entry->unk30 = work->unk4[2].vx - page;
        entry->unk31 = work->unk4[2].vy;
        work->unk4[0].vx = centre.vx - work->unk1C.vx;
        work->unk4[0].vy = centre.vy - work->unk1C.vy;
        work->unk4[0].vz = centre.vz - work->unk1C.vz;
        gte_ldsv(&work->unk4[0]);
        gte_SQR(0);
        gte_stlvnl(&squares);
        length = squares.vx + squares.vy + squares.vz;
        gte_ldlzc(length);
        gte_stlzc(&zeros);
        zeros &= ~1;
        if (zeros > 24) {
            length <<= zeros - 24;
        } else {
            length >>= 24 - zeros;
        }
        length = D_801C8394[length] << ((31 - zeros) >> 1) >> 12;
        entry->unkE = length;
        entry->unk8 = work->unk4[0].vx * 4 / length;
        entry->unkA = work->unk4[0].vy * 4 / length;
        entry->unkC = work->unk4[0].vz * 4 / length;
    }
    func_800B36B8(sizeof(func_801A6314_work));
    for (i = 0; i < count; i++) {
        D_801C840C->unk5EA4[i].unk0.pad = 16;
        D_801C840C->unk5EA4[i].unk10 = (MATRIX *)&D_801C840C->unk7704[rand() & 0x3F];
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6314);
#endif

s32 func_801A6860(func_801A6860_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head; // never used, but the compiled code only matches the original with it

    func_800C96E4(&arg0->unkC, arg0->unkC.pad, -(arg0->unkC.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B936C;
    head = D_801C82FC;
    prim->frame = arg0->unk1F;
    prim->flags = 0;
    D_801C82FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C82FC);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk1F++;
    return arg0->unk1F > 11 ? 2 : 0;
}

s32 func_801A6918(func_801A6860_arg0 *arg0) {
    func_801A6918_work *work = func_800B3698(sizeof(func_801A6918_work));

    work->unk0.vx = arg0->unk1A << 4;
    work->unk0.vy = arg0->unk1B << 4;
    work->unk0.vz = 0;
    RotMatrix(&work->unk0, &work->unk8);
    work->unk8.t[0] = arg0->unkC.vx;
    work->unk8.t[1] = arg0->unkC.vy;
    work->unk8.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    SetRotMatrix(&work->unk8);
    SetTransMatrix(&work->unk8);
    work->unk28.dispatch = D_801B930C;
    work->unk28.flags = 0;
    D_801C82FC = (void *)func_800CBC68(&work->unk28, D_800FA5E8->ot, 2, (s32)D_801C82FC);
    func_800B36B8(sizeof(func_801A6918_work));
    arg0->unk1F--;
    if (arg0->unk1F == 0) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk16;
    if (arg0->unkC.vy >= 0) {
        arg0->unk16 = -arg0->unk16;
    } else {
        arg0->unk16 += arg0->unk1C;
    }
    arg0->unkC.vz += arg0->unk18;
    arg0->unk1A += arg0->unk1D;
    arg0->unk1B += arg0->unk1E;
    return 0;
}

void func_801A6AA4(BattleEffectSlot *arg0, SVECTOR *arg1, s32 arg2) {
    SVECTOR pos;
    func_801A6860_arg0 *shard;

    func_801A451C(arg0, arg1, &pos);
    shard = func_800B2A84(&D_801C82B8, func_801A6860);
    if (shard != NULL) {
        shard->unk1F = 0;
        shard->unkC.vx = pos.vx;
        shard->unkC.vy = pos.vy;
        shard->unkC.vz = pos.vz;
        shard->unkC.pad = 0x1000;
    }
    while (--arg2 != -1) {
        shard = func_800B2A84(&D_801C82B8, func_801A6918);
        if (shard == NULL) {
            break;
        }
        shard->unk1F = 15;
        shard->unkC.vx = pos.vx;
        shard->unkC.vy = pos.vy;
        shard->unkC.vz = pos.vz;
        shard->unkC.pad = 0x1000;
        shard->unk14 = (rand() & 0x7F) - 0x40;
        shard->unk16 = -(rand() & 0x7F) + 0x80;
        shard->unk18 = (rand() & 0x7F) + 0x7F;
        shard->unk1A = rand();
        shard->unk1B = rand();
        shard->unk1D = (rand() & 0x1F) - 0x10;
        shard->unk1E = (rand() & 0x1F) - 0x10;
        shard->unk1C = -20;
    }
}

s32 func_801A6BF8(func_801A6BF8_arg0 *arg0) {
    func_801A2A94_arg2 req;
    MATRIX turnX;
    MATRIX turnZ;
    func_801A6BF8_work *work;
    func_801A59BC_ret *spark;
    func_801A5080_ret *entry;
    s32 value; // an value first, then a distance
    s32 along;
    s32 i;

    if (arg0->unk2C < 12) {
        work = func_800B3698(sizeof(func_801A6BF8_work));
        CompMatrix(&D_800F02C8, &arg0->unkC, &work->unk0);
        SetRotMatrix(&work->unk0);
        SetTransMatrix(&work->unk0);
        work->unk20.dispatch = D_801AFF74;
        work->unk20.flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        D_800FA5F0 = func_800CBC68(&work->unk20, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800B36B8(sizeof(func_801A6BF8_work));
        if (arg0->unk2C >= 4 && arg0->unk2C < 8) {
            // The match needs the count to go down.
            for (i = 8; i != 0; i--) {
                func_801A59BC_ret *spark = func_801A59BC();
                s32 angle;
                s32 dist;
                s32 along;

                if (spark == NULL) {
                    break;
                }
                spark->unk4.vx = arg0->unkC.t[0];
                spark->unk4.vy = arg0->unkC.t[1];
                spark->unk4.vz = arg0->unkC.t[2];
                spark->unkC.pad = 0x800;
                spark->unk4.pad = 16;
                spark->unk0 = &D_801B9628;
                angle = rand();
                spark->unkC.vx = rcos(angle);
                spark->unkC.vy = rsin(angle);
                spark->unkC.vz = 0;
                ApplyMatrixSV(&arg0->unkC, &spark->unkC, &spark->unkC);
                dist = (rand() & 0x200) + 0x200;
                along = rand() & 0xFFF;
                spark->unk4.vx += (spark->unkC.vx * dist >> 12) + (arg0->unkC.m[0][2] * along >> 12);
                spark->unk4.vy += (spark->unkC.vy * dist >> 12) + (arg0->unkC.m[1][2] * along >> 12);
                spark->unk4.vz += (spark->unkC.vz * dist >> 12) + (arg0->unkC.m[2][2] * along >> 12);
                spark->unkC.vx >>= 6;
                spark->unkC.vy >>= 6;
                spark->unkC.vz >>= 6;
                *(s32 *)&spark->unk14 = 0; // clears unk14 to pad17 as one word
            }
        }
        arg0->unkC.t[0] -= arg0->unkC.m[0][2];
        arg0->unkC.t[1] -= arg0->unkC.m[1][2];
        arg0->unkC.t[2] -= arg0->unkC.m[2][2];
    }
    if (arg0->unk2C >= 6) {
        *(s32 *)&req.unk0.m[0][0] = *(s32 *)&arg0->unkC.m[0][0];
        *(s32 *)&req.unk0.m[0][2] = *(s32 *)&arg0->unkC.m[0][2];
        *(s32 *)&req.unk0.m[1][1] = *(s32 *)&arg0->unkC.m[1][1];
        *(s32 *)&req.unk0.m[2][0] = *(s32 *)&arg0->unkC.m[2][0];
        req.unk0.m[2][2] = arg0->unkC.m[2][2];
        req.unk0.t[0] = D_801C8304.vx + arg0->unkC.m[0][2] / 4;
        req.unk0.t[1] = D_801C8304.vy + arg0->unkC.m[1][2] / 4;
        req.unk0.t[2] = D_801C8304.vz + arg0->unkC.m[2][2] / 4;
        if (arg0->unk2C < 9 && !(arg0->unk2C & 1)) {
            // The match needs the count to go down.
            for (i = 4; i != 0; i--) {
                func_801A5080_ret *entry = func_801A5080();

                if (entry == NULL) {
                    break;
                }
                effectMatrixSetRotZ(rand(), &entry->unk10);
                MulMatrix0(&arg0->unkC, &entry->unk10, &entry->unk10);
                entry->unk10.t[0] = req.unk0.t[0];
                entry->unk10.t[1] = req.unk0.t[1];
                entry->unk10.t[2] = req.unk0.t[2];
                entry->unkA = entry->unk10.m[0][1] / 6;
                entry->unk1 = 0;
                entry->unk2 = 0;
                entry->unk0 = 13;
                entry->unk8 = 0x800;
                entry->unk4 = 0x800;
                entry->unkC = entry->unk10.m[1][1] / 6;
                entry->unk6 = 0x2000;
                entry->unkE = entry->unk10.m[2][1] / 6;
            }
            // The match needs the count to go down.
            for (i = 4; i != 0; i--) {
                func_801A5080_ret *entry = func_801A5080();

                if (entry == NULL) {
                    break;
                }
                effectMatrixSetRotZ(rand(), &turnZ);
                effectMatrixSetRotX(-0x200, &turnX);
                MulMatrix0(&turnZ, &turnX, &turnX);
                MulMatrix0(&arg0->unkC, &turnX, &entry->unk10);
                entry->unk10.t[0] = req.unk0.t[0];
                entry->unk10.t[1] = req.unk0.t[1];
                entry->unk10.t[2] = req.unk0.t[2];
                entry->unk1 = 1;
                entry->unk0 = 13;
                entry->unk2 = 0;
                entry->unk4 = entry->unk8 = 0x800;
                entry->unk6 = 0x2000;
                entry->unkA = entry->unk10.m[0][1] / 6;
                entry->unkC = entry->unk10.m[1][1] / 6;
                entry->unkE = entry->unk10.m[2][1] / 6;
            }
        }
        if (arg0->unk2C == 6) {
            // The match needs the count to go down.
            for (i = 24; i != 0; i--) {
                func_801A59BC_ret *spark = func_801A59BC();
                s32 angle;
                s32 dist;

                if (spark == NULL) {
                    break;
                }
                spark->unk4.vx = req.unk0.t[0];
                spark->unk4.vy = req.unk0.t[1];
                spark->unk4.vz = req.unk0.t[2];
                spark->unkC.pad = 0x800;
                spark->unk4.pad = 16;
                spark->unk0 = &D_801B9628;
                angle = rand();
                spark->unkC.vx = rcos(angle);
                spark->unkC.vy = rsin(angle);
                spark->unkC.vz = 0x2000;
                ApplyMatrixSV(&arg0->unkC, &spark->unkC, &spark->unkC);
                dist = (rand() & 0x7F) + 0x80;
                spark->unkC.vx = spark->unkC.vx * dist >> 12;
                spark->unkC.vy = spark->unkC.vy * dist >> 12;
                spark->unkC.vz = spark->unkC.vz * dist >> 12;
                *(s32 *)&spark->unk14 = 0; // clears unk14 to pad17 as one word
            }
            func_801A49C0();
        }
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = 0;
        req.unk28 = (SVECTOR *)D_801C840C->unk1888C;
        req.unk20 = (EffectTri *)D_800FA5F0;
        i = effectPoseWalk(arg0->unk30, func_801A2A94, (EffectDrawRequest *)&req);
        D_800FA5F0 = (s32)req.unk20;
        if (i == 0) {
            return 2;
        }
    }
    arg0->unk2C++;
    return 0;
}

void func_801A72C4(s16 arg0, s16 arg1) {
    SVECTOR turn;
    func_801A6BF8_arg0 *task = func_800B2A84(&D_801C82A8, func_801A6BF8);

    if (task != NULL) {
        effectPoseInit(&D_801BCCE4, task->unk30, sizeof(task->unk30));
        turn.vx = arg0;
        turn.vy = arg1;
        turn.vz = 0;
        RotMatrix(&turn, &task->unkC);
        task->unkC.t[0] = D_801C8304.vx + task->unkC.m[0][2] * 6;
        task->unkC.t[1] = D_801C8304.vy + task->unkC.m[1][2] * 6;
        task->unkC.t[2] = D_801C8304.vz + task->unkC.m[2][2] * 6;
        task->unk2C = 0;
    }
}

s32 func_801A73A4(func_801A6BF8_arg0 *arg0) {
    MATRIX m;
    MATRIX turnX;
    MATRIX turnZ;
    func_801A6BF8_work *work;
    func_801A59BC_ret *spark;
    func_801A5080_ret *entry;
    s32 value; // an value first, then a distance
    s32 i;
    s32 j;
    u32 time;

    if (arg0->unk2C < 12) {
        work = func_800B3698(sizeof(func_801A6BF8_work));
        CompMatrix(&D_800F02C8, &arg0->unkC, &work->unk0);
        SetRotMatrix(&work->unk0);
        SetTransMatrix(&work->unk0);
        work->unk20.dispatch = D_801AFF74;
        work->unk20.flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        D_801C82FC = (void *)func_800CBC68(&work->unk20, D_800FA5E8->ot, 2, (s32)D_801C82FC);
        func_800B36B8(sizeof(func_801A6BF8_work));
        arg0->unkC.t[0] -= arg0->unkC.m[0][2] / 2;
        arg0->unkC.t[1] -= arg0->unkC.m[1][2] / 2;
        arg0->unkC.t[2] -= arg0->unkC.m[2][2] / 2;
    }
    if (arg0->unk2C >= 3) {
        effectMatrixSetRotY(0, &m);
        m.t[0] = D_801C8304.vx;
        m.t[1] = D_801C8304.vy;
        m.t[2] = D_801C8304.vz;
        time = arg0->unk2C - 3;
        if (time < 10 && !(arg0->unk2C & 3)) {
            // The match needs the count to go down.
            for (j = 48, time >>= 2; j != 0; j--) {
                func_801A5080_ret *entry = func_801A5080();
                s32 dist;

                if (entry == NULL) {
                    break;
                }
                effectMatrixSetRotZ(rand(), &entry->unk10);
                MulMatrix0(&m, &entry->unk10, &entry->unk10);
                dist = (rand() & 0x7FF) - 0x400;
                entry->unk10.t[0] = m.t[0] + entry->unk10.m[0][1] * dist / 4096;
                entry->unk10.t[1] = m.t[1] + entry->unk10.m[1][1] * dist / 4096;
                entry->unk10.t[2] = m.t[2] + entry->unk10.m[2][1] * dist / 4096;
                entry->unk1 = time + 2;
                entry->unkA = entry->unk10.m[0][1] / 6;
                entry->unk2 = 0;
                entry->unkC = entry->unk10.m[1][1] / 6;
                entry->unk0 = 13;
                entry->unk8 = 0x800;
                entry->unk4 = 0x800;
                entry->unkE = entry->unk10.m[2][1] / 6;
                entry->unk6 = 0x2000;
            }
        }
        if (arg0->unk2C == 3) {
            // The match needs the count to go down.
            for (i = 16; i != 0; i--) {
                func_801A5080_ret *entry = func_801A5080();

                if (entry == NULL) {
                    break;
                }
                effectMatrixSetRotZ(rand(), &turnZ);
                effectMatrixSetRotX(-0x200, &turnX);
                MulMatrix0(&turnZ, &turnX, &turnX);
                MulMatrix0(&m, &turnX, &entry->unk10);
                entry->unk10.t[0] = m.t[0];
                entry->unk10.t[1] = m.t[1];
                entry->unk10.t[2] = m.t[2];
                entry->unk1 = 1;
                entry->unk0 = 13;
                entry->unk2 = 0;
                entry->unk4 = entry->unk8 = 0x800;
                entry->unk6 = 0x2000;
                entry->unkA = entry->unk10.m[0][1] / 6;
                entry->unkC = entry->unk10.m[1][1] / 6;
                entry->unkE = entry->unk10.m[2][1] / 6;
            }
            // The match needs the count to go down.
            for (i = 16; i != 0; i--) {
                func_801A59BC_ret *spark = func_801A59BC();
                s32 angle;
                s32 dist;

                if (spark == NULL) {
                    break;
                }
                spark->unk4.vx = m.t[0];
                spark->unk4.vy = m.t[1];
                spark->unk4.vz = m.t[2];
                spark->unkC.pad = 0x800;
                spark->unk4.pad = 16;
                spark->unk0 = &D_801B9628;
                angle = rand();
                spark->unkC.vx = rcos(angle);
                spark->unkC.vy = rsin(angle);
                spark->unkC.vz = 0x2000;
                ApplyMatrixSV(&m, &spark->unkC, &spark->unkC);
                dist = (rand() & 0x7F) + 0x80;
                spark->unkC.vx = spark->unkC.vx * dist >> 12;
                spark->unkC.vy = spark->unkC.vy * dist >> 12;
                spark->unkC.vz = spark->unkC.vz * dist >> 12;
                *(s32 *)&spark->unk14 = 0; // clears unk14 to pad17 as one word
            }
            effectMatrixSetRotX(0x400, &arg0->unkC);
        }
    }
    return arg0->unk2C++ > 11 ? 2 : 0;
}

void func_801A78D8(s16 arg0, s16 arg1) {
    SVECTOR turn;
    func_801A6BF8_arg0 *task = func_800B2A84(&D_801C82A8, func_801A73A4);

    if (task != NULL) {
        effectPoseInit(&D_801BCCE4, task->unk30, sizeof(task->unk30));
        turn.vx = arg0;
        turn.vy = arg1;
        turn.vz = 0;
        RotMatrix(&turn, &task->unkC);
        task->unkC.t[0] = D_801C8304.vx + task->unkC.m[0][2] * 2;
        task->unkC.t[1] = D_801C8304.vy + task->unkC.m[1][2] * 2;
        task->unkC.t[2] = D_801C8304.vz + task->unkC.m[2][2] * 2;
        task->unk2C = 0;
    }
}

void func_801A79A0(void) {
    DRAWENV env;
    RECT window;
    DISPENV *disp = &D_800FA5C0[(D_800E3F78 + 1) & 1];
    DR_MODE *mode;
    POLY_FT4 *poly;

    GetDrawEnv(&env);
    window.x = window.y = 0;
    window.w = window.h = 256;
    mode = D_801C82FC;
    D_801C82FC = mode + 1;
    SetDrawMode(mode, env.dfe, env.dtd, env.tpage, &window);
    addPrim(&D_800FA5E8->frontOT[2], mode);
    poly = D_801C82FC;
    D_801C82FC = poly + 1;
    *(s32 *)&poly->r0 = FUNC_801A79A0_COLOR_FT4;
    setlen(poly, 9);
    poly->tpage = getTPage(2, 1, disp->disp.x, disp->disp.y);
    setXYWH(poly, 0, 0, 192, 240);
    setUVWH(poly, 0, 0, 192, 240);
    addPrim(&D_800FA5E8->frontOT[2], poly);
    poly = D_801C82FC;
    D_801C82FC = poly + 1;
    *(s32 *)&poly->r0 = FUNC_801A79A0_COLOR_FT4;
    setlen(poly, 9);
    poly->tpage = getTPage(2, 1, disp->disp.x + 192, disp->disp.y);
    setXYWH(poly, 192, 0, 128, 240);
    setUVWH(poly, 0, 0, 128, 240);
    addPrim(&D_800FA5E8->frontOT[2], poly);
    mode = D_801C82FC;
    D_801C82FC = mode + 1;
    SetDrawMode(mode, env.dfe, 1, env.tpage, &window);
    addPrim(&D_800FA5E8->frontOT[2], mode);
}

s32 func_801A7C88(func_801A7C88_arg0 *arg0) {
    func_801A2A94_arg2 req;
    SVECTOR posA;
    SVECTOR posB;
    func_801A4608_arg0 cameraA;
    func_801A4608_arg0 cameraB;
    func_801A4608_arg0 cameraC;
    func_801A4608_arg0 cameraD;
    func_801A4608_arg0 cameraE;
    func_801A4608_arg0 cameraF;
    func_801A4608_arg0 cameraG;
    func_801A4608_arg0 cameraH;
    func_801A4608_arg0 cameraI;
    func_801A4608_arg0 cameraJ;
    u32 time;

    if (arg0->unkC == 30) {
        func_800C2AB0(D_801C8298, 2);
    } else if (arg0->unkC == 32) {
        func_800C2AB0(D_801C8298, 3);
    } else if (arg0->unkC == 222) {
        func_800C2AB0(D_801C8298, 4);
    }
    if (arg0->unkC == 7) {
        func_801A3BCC(&arg0->unk34, 1);
    } else if (arg0->unkC == 30) {
        func_801A3BCC(&arg0->unk34, 2);
    } else if (arg0->unkC == 32) {
        func_801A3BCC(&arg0->unk34, 3);
    }
    time = arg0->unkC;
    if (time < 22) {
        s32 level = (time << 12) / 22;
        u32 step;

        if (time == 0) {
            func_801A3D8C();
        }
        arg0->unk34.mtx.t[2] = D_801C8298->mtx.t[2] = D_801C8298->pos.vz = arg0->unkD8.vz - level * 5000 / 4096 + 6000;
        if (time >= 3) {
            switch ((s32)(time % 6)) {
            case 0:
                func_801A6AA4(&arg0->unk34, &D_801C830C[0], 0);
                break;
            case 1:
                func_801A6AA4(&arg0->unk34, &D_801C830C[1], 0);
                break;
            case 3:
                func_801A6AA4(&arg0->unk34, &D_801C830C[2], 4);
                break;
            case 4:
                func_801A6AA4(&arg0->unk34, &D_801C830C[3], 4);
                break;
            }
            step = time / 7;
            if (time % 7 == 0) {
                step = step & 1;
                func_801A6AA4(D_801C8298, &D_801C832C[step], 0);
            }
        }
    }
    time = arg0->unkC - 30;
    if (time < 4) {
        arg0->unk34.mtx.t[1] = D_801C8298->mtx.t[1] = D_801C8298->pos.vy = (time + 1) * -1100 / 4;
    }
    time = arg0->unkC - 22;
    if (time < 28) {
        s32 level = (time << 12) / 28;

        if (time == 0) {
            func_800B2A00(&D_801C82B8, D_801C840C->unkC40, sizeof(D_801C840C->unkC40[0]), 32);
            func_801A3DCC();
        }
        arg0->unk34.mtx.t[2] = D_801C8298->mtx.t[2] = D_801C8298->pos.vz = arg0->unkD8.vz - level * 12000 / 4096 + 6000;
    }
    time = arg0->unkC - 75;
    if (time < 20) {
        if (time == 0) {
            effectPoseInit(&D_801BF1A4, arg0->unk118, 0x68);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unkD8.vx;
        req.unk0.t[1] = arg0->unkD8.vy;
        req.unk0.t[2] = arg0->unkD8.vz + 15000;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = 0;
        req.unk28 = (SVECTOR *)D_801C840C->unk1888C;
        req.unk20 = D_801C82FC;
        effectPoseWalk(arg0->unk118, func_801A2A94, (EffectDrawRequest *)&req);
        D_801C82FC = req.unk20;
    }
    time = arg0->unkC - 87;
    if (time < 15) {
        func_801A7C88_workA *work;
        s32 level = (time << 12) / 15;

        work = func_800B3698(sizeof(func_801A7C88_workA));
        effectMatrixSetRotY(0, &work->unk10);
        work->unk0.vx = work->unk0.vy = work->unk0.vz = level;
        ScaleMatrix(&work->unk10, &work->unk0);
        work->unk10.t[0] = arg0->unkD8.vx;
        work->unk10.t[1] = arg0->unkD8.vy;
        work->unk10.t[2] = arg0->unkD8.vz - level * 13500 / 4096 + 15000;
        CompMatrix(&D_800F02C8, &work->unk10, &work->unk10);
        SetRotMatrix(&work->unk10);
        SetTransMatrix(&work->unk10);
        work->unk30.unk0 = D_801AFF74;
        *(s32 *)&work->unk30.unk20 = 0; // clears unk20 and unk22 as one word
        work->unk30.unk18 = 0;
        work->unk30.unk1C = 0;
        D_801C82FC = func_801A4FD4(&work->unk30, D_800FA5E8->ot, 2, D_801C82FC);
        func_800B36B8(sizeof(func_801A7C88_workA));
    }
    time = arg0->unkC - 102;
    if (time < 60) {
        switch (time) {
        case 0:
            D_801C829E = 1;
            D_801C829D = 1;
            func_801A72C4(0, 0);
            break;
        case 10:
            func_801A72C4(0x600, 0x600);
            break;
        case 20:
            func_801A72C4(0xE00, 0xE00);
            break;
        case 30:
            func_801A72C4(0xE00, 0x600);
            break;
        case 35:
            func_801A72C4(0x200, 0xA00);
            break;
        case 40:
            func_801A72C4(0x600, 0x600);
            break;
        case 45:
            func_801A72C4(0xA00, 0);
            break;
        }
    }
    time = arg0->unkC - 32;
    if (time < 4) {
        if (time == 0) {
            effectPoseInit(&D_801B97D4, arg0->unk118, 0x70);
        }
        func_800B3960(&arg0->unk34, 19, 0, &posA);
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = posA.vx;
        req.unk0.t[1] = posA.vy;
        req.unk0.t[2] = posA.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = -512;
        req.unk28 = (SVECTOR *)D_801C840C->unk1888C;
        req.unk20 = D_801C82FC;
        effectPoseWalk(arg0->unk118, func_801A2A94, (EffectDrawRequest *)&req);
        D_801C82FC = req.unk20;
    }
    time = arg0->unkC - 162;
    if (time < 15) {
        func_801A7C88_workB *work;
        s32 level = (time << 12) / 15;

        if (time == 0) {
            arg0->unk34.mtx.t[1] = D_801C8298->mtx.t[1] = D_801C8298->pos.vy = arg0->unkD8.vy;
            D_801C829D = D_801C829E = 0;
            D_801C8298->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
            arg0->unk34.flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
        }
        arg0->unk34.mtx.t[2] = D_801C8298->mtx.t[2] = D_801C8298->pos.vz = arg0->unkD8.vz - level * 13500 / 4096 + 15000;
        func_800B3960(&arg0->unk34, 19, 0, &posB);
        work = func_800B3698(sizeof(func_801A7C88_workB));
        effectMatrixSetRotY(0, &work->unk0);
        work->unk0.t[0] = posB.vx;
        work->unk0.t[1] = posB.vy;
        work->unk0.t[2] = posB.vz;
        CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
        SetRotMatrix(&work->unk0);
        SetTransMatrix(&work->unk0);
        work->unk20.unk0 = D_801B5F2C;
        work->unk20.unk24.x = work->unk20.unk24.y = 0;
        work->unk20.unk24.w = work->unk20.unk24.h = 256;
        work->unk20.unk2C.x = 0;
        work->unk20.unk2C.y = 128;
        work->unk20.unk2C.h = 128;
        work->unk20.unk2C.w = 256;
        work->unk20.unk22 = (time << 5) & 0x7F;
        work->unk20.unk20 = 0;
        *(s32 *)&work->unk20.unk8 = 0;
        work->unk20.unk1C = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
        if (time - 11 < 4) {
            work->unk20.unk1C = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED | EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            work->unk20.unkC = (time - 10) << 10;
        }
        work->unk20.unk18 = -64;
        D_801C82FC = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801C82FC);
        effectMatrixSetRotZ(time << 8, &work->unk0);
        work->unk0.t[0] = posB.vx;
        work->unk0.t[1] = posB.vy;
        work->unk0.t[2] = posB.vz;
        CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
        SetRotMatrix(&work->unk0);
        SetTransMatrix(&work->unk0);
        *(s32 *)&work->unk20.unk20 = 0; // clears unk20 and unk22 as one word
        work->unk20.unk0 = D_801B2DDC;
        work->unk20.unk18 = -64;
        work->unk20.unk1C = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
        D_801C82FC = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801C82FC);
        work->unk20.unk1C = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED | EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        work->unk20.unkC = level;
        work->unk20.unk0 = D_801B5564;
        work->unk20.unk18 = -64;
        D_801C82FC = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801C82FC);
        func_800B36B8(sizeof(func_801A7C88_workB));
    }
    time = arg0->unkC - 177;
    if (time < 50) {
        if (time == 0) {
            D_801C8298->flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
            arg0->unk34.flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
            effectPoseInit(&D_801BF434, arg0->unk118, 0x218);
            func_801A5334();
            D_801C829E = 1;
            D_801C829D = 1;
            func_801A78D8(0, 0);
        }
        if (time >= 3) {
            if (time == 3) {
                func_801A49C0();
            }
            effectMatrixSetRotY(0, &req.unk0);
            req.unk0.t[0] = arg0->unkD8.vx;
            req.unk0.t[1] = arg0->unkD8.vy;
            req.unk0.t[2] = arg0->unkD8.vz;
            CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
            req.unk24 = 0;
            req.unk28 = (SVECTOR *)D_801C840C->unk1888C;
            req.unk20 = D_801C82FC;
            effectPoseWalk(arg0->unk118, func_801A2A94, (EffectDrawRequest *)&req);
            D_801C82FC = req.unk20;
        }
    }
    time = arg0->unkC - 37;
    if (time < 189) {
        if (time == 0) {
            effectPoseInit(&D_801C2E24, arg0->unk330, sizeof(arg0->unk330));
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unkD8.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unkD8.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = 0;
        req.unk28 = (SVECTOR *)D_801C840C->unk1888C;
        req.unk20 = (EffectTri *)D_800FA5F0;
        effectPoseWalk(arg0->unk330, func_801A2A94, (EffectDrawRequest *)&req);
        D_800FA5F0 = (s32)req.unk20;
        D_800FA5F0 = (s32)func_801A5AEC(0, D_801C8304.vx, 0, D_801C8304.vz, 0x10000, (void *)D_800FA5F0);
    }
    time = arg0->unkC - 36;
    if (time < 39) {
        if (time == 0) {
            func_801A4248(&D_801C840C->unk14404);
        }
        if (time < 8) {
            func_801A4AFC(time, 255, 255, 255, 0, 1, 7);
        }
        func_801A5F8C();
    }
    time = arg0->unkC - 36;
    if (time < 190) {
        func_801A79A0();
    }
    time = arg0->unkC;
    if (time < 271) {
        if (!(arg0->unk34.flags & BATTLE_SLOT_FLAG_UNK04)) {
            D_801C82FC = (void *)func_801A3C5C(&arg0->unk34, D_801C840C->unk1888C, (u32)D_801C82FC, D_801C8300);
        }
        if (!(arg0->unk34.flags & BATTLE_SLOT_FLAG_UNK08)) {
            func_801A3BFC(&arg0->unk34);
        }
    }
    time = arg0->unkC - 197;
    if (time < 62) {
        func_801A4AFC(time, 255, 255, 255, 30, 1, 31);
        if (time == 30) {
            D_800E3D78 = D_800E3D88;
            D_800E3D70 = D_800E3D80;
            D_801C8298->pos = arg0->unkD0;
            D_800FA500 = D_800F02EA;
            D_801C8298->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
            func_801A3E68();
            func_801A3EC0();
        }
    }
    time = arg0->unkC - 235;
    if (time < 24) {
        s32 count;

        if (time == 0) {
            func_801A5334();
        }
        if (time >= 22) {
            count = 4;
        } else if (time < 16) {
            count = 7 - (time >> 1);
            count = 1 << count;
        } else {
            count = 0;
        }
        while (--count != -1) {
            func_801A59BC_ret *spark = func_801A59BC();

            if (spark == NULL) {
                break;
            }
            spark->unk4.vx = rand() * 8000 / 32768 - 4000;
            spark->unk4.vy = -(rand() * 4000) / 32768;
            spark->unk4.vz = rand() * 10000 / 32768 - 5000;
            spark->unkC.pad = 0x400;
            spark->unk4.pad = 14;
            spark->unk0 = &D_801B94B0;
            spark->unkC.vx = (rand() & 0x3F) - 32;
            spark->unkC.vy = (rand() & 0x3F) - 32;
            spark->unkC.vz = (rand() & 0x3F) - 32;
            spark->unk14 = -spark->unkC.vx >> 6;
            spark->unk15 = -spark->unkC.vy >> 6;
            spark->unk16 = -spark->unkC.vz >> 6;
        }
    }
    if (D_801C829E != 0) {
        func_801A4C04();
    }
    if (D_801C829D != 0) {
        func_801A57E4();
    }
    func_801A5A3C();
    func_801A5100();
    if (arg0->unkC == 0) {
        func_801A38BC(0x2F6, D_801C840C->unkBC04, 1);
        func_801A38BC(0x2F7, D_801C840C->unkBC04, 1);
        func_801A38BC(0x2F8, D_801C840C->unkBC04, 5);
    } else if (arg0->unkC == 36) {
        if (func_801A39A0() != 0) {
            return 0;
        }
    } else if (arg0->unkC == 74) {
        func_800BB084(D_801C840C->unkBC04);
        func_800BB084(&D_801C840C->unkBC04[0x2220]);
        func_800BB084(&D_801C840C->unkBC04[0x4440]);
        func_800BB084(&D_801C840C->unkBC04[0x5660]);
    } else if (arg0->unkC == 76) {
        func_801A38BC(0x2F9, D_801C840C->unkBC04, 1);
        func_801A38BC(0x2FA, D_801C840C->unkBC04, 1);
        func_801A38BC(0x2FB, D_801C840C->unkBC04, 1);
    } else if (arg0->unkC == 101) {
        if (func_801A39A0() != 0) {
            return 0;
        }
        func_801A38BC(0x2FC, D_801C840C->unkBC04, 5);
    } else if (arg0->unkC == 173) {
        if (func_801A39A0() != 0) {
            return 0;
        }
        func_800BB084(D_801C840C->unkBC04);
        func_800BB084(&D_801C840C->unkBC04[0x4420]);
    } else if (arg0->unkC == 227) {
        func_801A38BC(0x168, D_801C840C->unkBC04, 1);
        func_801A38BC(0x169, D_801C840C->unkBC04, 1);
        func_801A38BC(0x16A, D_801C840C->unkBC04, 1);
    }
    func_801A38F4();
    if (arg0->unkC == 0) {
        func_800C4764(D_801A9B88, 1, 0x80);
    } else if (arg0->unkC == 50) {
        func_800C4764(D_801A9CC8, 1, 0x80);
    } else if (arg0->unkC == 162) {
        func_800C4764(D_801A9FF8, 1, 0x80);
    }
    if (arg0->unkC == 50) {
        func_801A3DCC();
        D_801C8298->flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
        arg0->unk34.flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
    }
    time = arg0->unkC - 36;
    if (time < 39) {
        if (time < 10) {
            func_801A6188(time << 5);
        } else {
            func_801A6188(320);
        }
    }
    time = arg0->unkC - 37;
    if (time < 189) {
        func_801A5E24();
    }
    time = arg0->unkC;
    if (time < 4) {
        if (time == 0) {
            func_800BD594();
            D_800FA500 = 288;
            D_800F02A0 = 0;
        }
        cameraA.unk0.unk0 = D_801C8304.vx - 361;
        cameraA.unk0.unk2 = -705;
        cameraA.unk0.unk4 = D_801C8304.vz + 4805;
        cameraA.unk6.unk0 = D_801C8304.vx + 1114;
        cameraA.unk6.unk2 = -1455;
        cameraA.unk6.unk4 = D_801C8304.vz - 847;
        cameraB.unk0.unk0 = D_801C8304.vx - 2618;
        cameraB.unk0.unk2 = 1265;
        cameraB.unk0.unk4 = D_801C8304.vz + 2997;
        cameraB.unk6.unk0 = D_801C8304.vx + 1114;
        cameraB.unk6.unk2 = -1455;
        cameraB.unk6.unk4 = D_801C8304.vz - 847;
        func_801A4608(&cameraA, &cameraB, 0, 0, time, 22);
    } else if (time < 21) {
        s32 level;

        level = ((time - 4) << 12) / 22;
        D_800E3D70 = D_800E3D78 = D_801C8298->pos;
        D_800E3D78.vz -= 500;
        D_800E3D70.vz -= 500;
        D_800E3D78.vy -= 675;
        D_800E3D70.vy -= 523;
        D_800E3D70.vx += level / 4 + 1000;
    }
    time = arg0->unkC - 21;
    if (time < 14) {
        cameraC.unk0.unk0 = D_801C8304.vx - 189;
        cameraC.unk0.unk2 = -1784;
        cameraC.unk0.unk4 = D_801C8304.vz + 391;
        cameraC.unk6.unk0 = D_801C8304.vx - 84;
        cameraC.unk6.unk2 = -196;
        cameraC.unk6.unk4 = D_801C8304.vz + 6069;
        cameraD.unk0.unk0 = D_801C8304.vx - 134;
        cameraD.unk0.unk2 = -661;
        cameraD.unk0.unk4 = D_801C8304.vz + 630;
        cameraD.unk6.unk0 = D_801C8304.vx + 226;
        cameraD.unk6.unk2 = -341;
        cameraD.unk6.unk4 = D_801C8304.vz + 3136;
        func_801A4608(&cameraC, &cameraD, 0, 0, time, 14);
    }
    time = arg0->unkC - 49;
    if (time < 25) {
        cameraE.unk0.unk0 = D_801C8304.vx - 791;
        cameraE.unk0.unk2 = D_801C8304.vy - 480;
        cameraE.unk0.unk4 = D_801C8304.vz - 1731;
        cameraE.unk6.unk0 = D_801C8304.vx - 2412;
        cameraE.unk6.unk2 = D_801C8304.vy - 2599;
        cameraE.unk6.unk4 = D_801C8304.vz - 5481;
        cameraF.unk0.unk0 = D_801C8304.vx + 204;
        cameraF.unk0.unk2 = D_801C8304.vy - 1169;
        cameraF.unk0.unk4 = D_801C8304.vz - 4036;
        cameraF.unk6.unk0 = D_801C8304.vx + 287;
        cameraF.unk6.unk2 = D_801C8304.vy - 1919;
        cameraF.unk6.unk4 = D_801C8304.vz - 6189;
        func_801A4608(&cameraE, &cameraF, 0, 0, time, 25);
    }
    time = arg0->unkC - 95;
    if (time < 15) {
        cameraG.unk0.unk0 = D_801C8304.vx + 204;
        cameraG.unk0.unk2 = D_801C8304.vy - 1169;
        cameraG.unk0.unk4 = D_801C8304.vz - 4036;
        cameraG.unk6.unk0 = D_801C8304.vx + 287;
        cameraG.unk6.unk2 = D_801C8304.vy - 1919;
        cameraG.unk6.unk4 = D_801C8304.vz - 6189;
        cameraH.unk0.unk0 = D_801C8304.vx - 1321;
        cameraH.unk0.unk2 = D_801C8304.vy - 183;
        cameraH.unk0.unk4 = D_801C8304.vz - 1310;
        cameraH.unk6.unk0 = D_801C8304.vx + 6836;
        cameraH.unk6.unk2 = D_801C8304.vy - 430;
        cameraH.unk6.unk4 = D_801C8304.vz + 1895;
        func_801A4608(&cameraG, &cameraH, 0, 0, time, 15);
    }
    time = arg0->unkC - 101;
    if (time < 60) {
        func_801A486C(-(rsin((time << 12) / 60) * 40) >> 12, -48, ONE);
    }
    if (arg0->unkC == 161) {
        D_800E3D78.vx = D_801C8304.vx - 344;
        D_800E3D78.vy = D_801C8304.vy - 93;
        D_800E3D78.vz = D_801C8304.vz + 3313;
        D_800E3D70.vx = D_801C8304.vx - 406;
        D_800E3D70.vy = D_801C8304.vy - 87;
        D_800E3D70.vz = D_801C8304.vz + 1308;
    }
    time = arg0->unkC - 176;
    if (time < 50) {
        s32 level;

        time -= 6;
        if (time > 1000) {
            level = 0;
        } else {
            level = (time << 10) / 44;
        }
        cameraI.unk0.unk0 = D_801C8304.vx + 1009;
        cameraI.unk0.unk2 = D_801C8304.vy - 697;
        cameraI.unk0.unk4 = D_801C8304.vz + 2287;
        cameraI.unk6.unk0 = D_801C8304.vx + 6287;
        cameraI.unk6.unk2 = D_801C8304.vy - 1176;
        cameraI.unk6.unk4 = D_801C8304.vz + 6939;
        cameraJ.unk0.unk0 = D_801C8304.vx - 4264;
        cameraJ.unk0.unk2 = D_801C8304.vy - 3611;
        cameraJ.unk0.unk4 = D_801C8304.vz - 3152;
        cameraJ.unk6.unk0 = D_801C8304.vx + 7291;
        cameraJ.unk6.unk2 = D_801C8304.vy + 4748;
        cameraJ.unk6.unk4 = D_801C8304.vz + 5757;
        func_801A4748(&cameraI, &cameraJ, 0, 0, rsin(rsin(level) >> 2));
    }
    arg0->unkC++;
    if (arg0->unkC >= 271) {
        *(SVECTOR *)&D_801C8298->unkC = arg0->unkE0;
        if (func_801A3ABC(2) == 0) {
            arg0->unkC = 287;
            return 0;
        }
        return 2;
    }
    return 0;
}

s32 func_801A93E8(func_801A93E8_arg0 *arg0) {
    func_801A93E8_bounds bounds;
    s32 unused[8]; // never used, but the stack frame only matches the original with it
    SVECTOR centre;
    SVECTOR pos;
    func_801A7C88_arg0 *task;
    func_801A7C88_target *target;
    func_801A5AEC_star *star;
    D_801C833C_Entry *ring;
    SubEntry *parts;
    s32 tasks;
    s32 count;
    s32 angleX;
    s32 angleY;
    s32 dist;
    s32 i;
    s32 j;
    s32 k;

    if (arg0->unk10 != 0) {
        D_801C82FC = D_801C840C->unk1A88C[0];
        D_801C8300 = (s32)D_801C840C->unk1A88C[1];
        arg0->unk10 = 0;
    } else {
        D_801C82FC = D_801C840C->unk1A88C[1];
        D_801C8300 = (s32)D_801C840C->unk3A88C;
        arg0->unk10 = 1;
    }
    if (arg0->unkC == 2) {
        func_801A3D54();
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801C82C8, &D_801C840C->unk5A40, sizeof(D_801C840C->unk5A40), 1);
            func_800B2A00(&D_801C82B8, D_801C840C->unkC40, sizeof(D_801C840C->unkC40[0]), 32);
            func_800B2A00(&D_801C82A8, D_801C840C->unk0, sizeof(D_801C840C->unk0[0]), 8);
        }
        task = func_800B2A84(&D_801C82C8, func_801A7C88);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            bounds.unk0 = bounds.unk2 = bounds.unk4 = 0x7FFF;
            bounds.unk6 = bounds.unk8 = bounds.unkA = -0x7FFF;
            count = D_801C8294->anims->unk010 >> 3;
            for (i = 0; i < count; i++) {
                target = &task->unk14[i];
                target->unk0 = &D_800EF2D0[D_801C8294->anims->parts[i].half[0].unk0];
                func_800C6DEC(target->unk0, &pos);
                if (pos.vx < bounds.unk0) {
                    bounds.unk0 = pos.vx;
                }
                if (pos.vx > bounds.unk6) {
                    bounds.unk6 = pos.vx;
                }
                if (pos.vy < bounds.unk2) {
                    bounds.unk2 = pos.vy;
                }
                if (pos.vy > bounds.unk8) {
                    bounds.unk8 = pos.vy;
                }
                if (pos.vz < bounds.unk4) {
                    bounds.unk4 = pos.vz;
                }
                if (pos.vz > bounds.unkA) {
                    bounds.unkA = pos.vz;
                }
            }
            parts = D_801C8294->anims->parts;
            task->unkD8.vx = (bounds.unk0 + bounds.unk6) / 2;
            task->unkD8.vy = (bounds.unk2 + bounds.unk8) / 2;
            task->unkD8.vz = bounds.unkA;
            task->unkD0 = D_801C8298->pos;
            task->unkE0 = *(SVECTOR *)&D_801C8298->unkC;
            D_801C8298->facing = 0;
            D_801C85D0 = parts;
            D_801C8304.vx = task->unkD8.vx;
            D_801C8304.vy = task->unkD8.vy;
            D_801C8304.vz = task->unkD8.vz;
            func_801A3E2C();
            D_801C8298->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            func_800B3B54(D_801C8298, &task->unkF8, &D_801AE364);
            func_800C2AB0(D_801C8298, 1);
            func_801A3B50(&task->unk34, &task->unkE8, &D_801AA230);
            func_801A3BCC(&task->unk34, 0);
            effectMatrixSetRotY(0, &task->unk34.mtx);
            D_801C8298->pos.vx = task->unk34.pos.vx = task->unk34.mtx.t[0] = D_801C8304.vx;
            D_801C8298->pos.vy = task->unk34.pos.vy = task->unk34.mtx.t[1] = 0;
            D_801C8298->pos.vz = task->unk34.pos.vz = task->unk34.mtx.t[2] = D_801C8304.vz;
            func_801A4BCC();
            func_801A5334();
            func_801A5EC0();
            centre.vx = 160;
            centre.vy = 108;
            centre.vz = 0;
            func_801A6314(D_801AF384, &centre);
            func_801A37B4((D_801C8410_Struct *)D_801C840C->unk5E5C);
            star = D_801C840C->unk7C04[0];
            for (k = 0; k < 8; k++) {
                ring = &D_801C833C[k];
                ring->unk8 = ring->unkA = 0;
                // The match needs the count to go down.
                for (j = 128; j != 0; j--, star++) {
                    angleX = rand() * 1600 / 32768 - 800;
                    angleY = (rand() & 0xFFF) - 0x800;
                    func_801A4494(angleX, angleY, &star->unk0);
                    star->unk0.pad = SquareRoot0(angleX * angleX + angleY * angleY);
                    dist = rand() / 2 + 12000;
                    star->unk0.vx = star->unk0.vx * dist >> 12;
                    star->unk0.vy = star->unk0.vy * dist >> 12;
                    star->unk0.vz = star->unk0.vz * dist >> 12;
                    star->unk8 = ring->unk0;
                    star->unk8.cd = rand();
                    star->unkC = ring->unk4;
                    star->unkC.cd += rand() * star->unkC.cd >> 17;
                }
            }
        }
    }
    if (arg0->unkF != 0) {
        tasks = func_800B2B68(&D_801C82C8);
        func_800B2B68(&D_801C82B8);
        func_800B2B68(&D_801C82A8);
    }
    if (arg0->unkF != 0 && tasks == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A9A00(EffectAnimSet *arg0) {
    func_801A93E8_arg0 *task;

    func_800BB084(&D_801C85D4);
    func_800BB084(D_801D09F4);
    D_801C840C = &D_801C85D4;
    D_801C8294 = arg0;
    D_801C8298 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801C82D8, &D_801C82E8, sizeof(D_801C82E8), 1);
    task = func_800B2A84(&D_801C82D8, func_801A93E8);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10
    return &D_801C82D8;
}
