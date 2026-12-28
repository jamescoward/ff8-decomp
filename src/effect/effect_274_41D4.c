/**
 * @file effect_274_41D4.c
 * @brief Duel
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_274.h"
#include "effect/effect_274_2118.h"
#include "effect/lib/func_801A3EA4.h"
#include "effect/effect_274_32B4.h"
#include "effect/effect_274_41D4.h"

#define FUNC_801A62A0_GTE_FLAG_20000 0x20000
#define FUNC_801A62A0_GTE_FLAG_40000 0x40000
#define FUNC_801A62A0_SCREEN_WIDTH 320
#define FUNC_801A62A0_SCREEN_HEIGHT 216
#define FUNC_801A62A0_FLAG_1 0x1
#define FUNC_801A62A0_FLAG_2 0x2
#define FUNC_801A62A0_FLAG_4 0x4
#define FUNC_801A62A0_FLAG_8 0x8
#define FUNC_801A62A0_FLAG_10 0x10
#define FUNC_801A62A0_FLAG_20 0x20
#define FUNC_801A62A0_FLAG_40 0x40
#define FUNC_801A62A0_FLAG_80 0x80

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_801A48AC_work; /* 0x18 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
} func_801A4AD0_arg0; /* 0x2C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A4C2C_arg0; /* 0x24 */

typedef struct {
    /** 0x00 */ BattleSpriteAnim *unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} D_801D4B00_Entry;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 unk13;
    /** 0x14 */ BattleEffectSlot *unk14;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ SVECTOR unk30;
    /** 0x38 */ EffectMesh unk38;
    /** 0x48 */ s32 *unk48;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ func_801A3EA4_arg1 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ s16 unk5C[2];
    /** 0x60 */ union {
        /** 0x00 */ u8 byte;
        /** 0x00 */ struct {
            /** 0x00 */ SVECTOR unk0;
            /** 0x08 */ s32 unk8;
        } a;
        /** 0x00 */ struct {
            /** 0x00 */ SVECTOR *unk0;
            /** 0x04 */ SVECTOR unk4;
            /** 0x0C */ SVECTOR unkC;
        } b;
    } unk60;
} func_801A7D20_arg0; /* 0x74 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x14 */ s32 unk14;
} func_801A8538_arg0; /* 0x18 */

typedef struct {
    /** 0x000 */ func_801A7D20_arg0 unk0;
    /** 0x074 */ SVECTOR unk74[279];
    /** 0x92C */ void *unk92C[2];
    /** 0x934 */ u8 unk934[1];
} D_801D3A50_Struct;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_801A62A0_packet; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 padA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A62A0_rec; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_801A65B8_packet; /* 0x24 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A65B8_rec; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A69E4_rec; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ CVECTOR cv;
    } unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ u8 byte[4];
    } unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ u8 byte[4];
    } unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ u8 byte[4];
    } unk1C;
} func_801A69E4_packet; /* 0x20 */

extern s32 D_801D3A34[];
extern D_801D3A50_Struct *D_801D3A50;
extern MATRIX D_801D3A5C;
extern s16 D_801D3A88[];
extern EffectAnimSet *D_801D4A90;
extern func_800B2A84_List D_801D4A98;
extern func_800B2A84_List D_801D4AB8;
extern func_800B2A84_List D_801D4AC8;
extern func_800B2A84_List D_801D4AD8;
extern func_801A8538_arg0 D_801D4AE8;
extern D_801D4B00_Entry D_801D4B00[];
extern s16 D_801D4B28[];
extern u8 D_801D4B30[];
extern SVECTOR D_801D4B3C[];
extern u8 D_801D4D1C[];
extern func_800B3B54_arg2 D_801A8844;
extern s32 D_801ADCC4[];
extern s32 D_801AF20C[];
extern s32 D_801AF3DC[];
extern s32 D_801AF3E4[];
extern EffectPoseModel D_801AFEDC;
extern EffectPoseModel D_801B2680;
extern EffectPoseModel D_801B35AC;
extern EffectPoseModel D_801B6FA4;
extern EffectPoseModel D_801B96B4;
extern EffectPoseModel D_801BCA8C;
extern EffectPoseModel D_801BD25C;
extern EffectPoseModel D_801BE8A0;
extern EffectPoseModel D_801C41BC;
extern EffectPoseModel D_801C7838;
extern u8 D_801D1D04[];
extern u8 D_801D1EBC[];
extern u8 D_801D2038[];
extern u8 D_801D2118[];
extern u8 D_801D2210[];
extern u8 D_801D232C[];
extern u16 D_801D24F8[];

void *func_801A62A0(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A65B8(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A7CA8(void);
void func_801A7CE4(void);
s32 func_801A7D20(func_801A7D20_arg0 *arg0);
s32 func_801A8538(func_801A8538_arg0 *arg0);
extern BattleSpriteAnim D_801AD714;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A5048_arg0;

extern s32 D_801D4A8C;
extern u8 *D_801D3A54;
extern BattleEffectSlot *D_801D4A94;
extern func_800B2A84_List D_801D4AA8;

static void func_801A4370(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801D3A84_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801D3A84_Entry unk8[0];
} D_801D3A84_Struct;

typedef struct {
    /** 0x0000 */ u8 unk0[0x4220];
    /** 0x4220 */ u8 unk4220[1];
} func_801A4370_data;

extern D_801D3A84_Struct *D_801D3A84;

void func_801A44A4(void);
void *func_801A69E4(func_801A6EF4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

#ifdef NON_MATCHING
void func_801A41D4(func_801A3EA4_arg1 *arg0, s32 arg1, ...) {
    s32 *joint = __builtin_next_arg(arg1); // the original steps on from &arg1, which only finds the rest on the PS1
    s32 i;

    arg0->unk0 = arg0->unk1 = arg0->unk2 = arg0->unk3 = 0;
    arg0->unk4 = arg1;
    for (i = 0; i < 128; i++) {
        arg0->unk5[i] = -1;
    }
    for (i = 0; i < arg1; i++) {
        arg0->unk5[*joint++] = i;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_41D4", func_801A41D4);
#endif

void func_801A4260(BattleEffectSlot *arg0, func_801A3EA4_arg1 *arg1) {
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    MATRIX *out;
    s32 *src;
    s32 *dst;
    s32 i;
    s32 k;

    out = arg1->unk88[arg1->unk2].unk0;
    arg1->unk0 = 1;
    arg1->unk3 = arg1->unk2++;
    if (arg1->unk2 >= 2) {
        arg1->unk2 = 0;
    }
    if (++arg1->unk1 >= 3) {
        arg1->unk1 = 2;
    }
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    for (i = 0; i < skeleton->count; i++) {
        if (arg1->unk5[i] >= 0) {
            k = 8;
            src = (s32 *)&joints[i].mtx;
            dst = (s32 *)&out[arg1->unk5[i]];
            do {
                *dst++ = *src++;
            } while (--k != 0);
        }
    }
}

void func_801A4338(D_801D3A84_Struct *arg0) {
    D_801D3A84 = arg0;
    arg0->unk0 = 0;
    D_801D3A84->unk1 = 0;
    D_801D3A84->unk3 = D_801D3A84->unk4 = 0;
    D_801D3A84->unk2 = 1;
}

static void func_801A4370(s32 arg0) {
    D_801D3A84_Entry *entry = &D_801D3A84->unk8[D_801D3A84->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801D3A84->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801D3A84->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801D3A84->unk2);
        D_801D3A84->unk1 = entry->unk0 - 3;
    } else if (entry->unk0 == 0x10) {
        func_800BB084(entry->unk4);
        // Only entries with unk0 == 0x10 point to two images, one after the other.
        func_800BB084(((func_801A4370_data *)entry->unk4)->unk4220);
        D_801D3A84->unk1 = 0;
    } else {
        D_801D3A84->unk1 = 0;
    }
    D_801D3A84->unk4++;
    D_801D3A84->unk0 = 0;
}

void func_801A446C(s16 arg0, u8 *arg1, s16 arg2) {
    D_801D3A84_Struct *queue = D_801D3A84;
    D_801D3A84_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A44A4(void) {
    D_801D3A84_Entry *entry;

    if (D_801D3A84->unk0 == 0) {
        if (D_801D3A84->unk4 < D_801D3A84->unk3) {
            entry = &D_801D3A84->unk8[D_801D3A84->unk4];
            if (D_801D3A84->unk1 != 0) {
                D_801D3A84->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A4370);
                D_801D3A84->unk0 = 1;
            }
        } else if (D_801D3A84->unk1 != 0) {
            D_801D3A84->unk1--;
        }
    }
}

s32 func_801A4550(void) {
    if (D_801D3A84->unk3 != D_801D3A84->unk4 || D_801D3A84->unk0 != 0 || D_801D3A84->unk2 == 0 || D_801D3A84->unk1 != 0) {
        func_801A44A4();
        return 1;
    }
    D_801D3A84->unk3 = D_801D3A84->unk4 = 0;
    D_801D3A84->unk2 = 1;
    return 0;
}

s32 func_801A45D8(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D3A84->unk4 && D_801D3A84->unk2 != 0 && D_801D3A84->unk1 == 0) || arg0 + 1 < D_801D3A84->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A44A4();
    }
    return passed;
}

s32 func_801A466C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D3A84->unk4 && D_801D3A84->unk2 != 0 && D_801D3A84->unk1 == 0) || arg0 + 1 < D_801D3A84->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A44A4();
    }
    return passed;
}

void func_801A4700(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i = arg2 - 1;

    if (arg2 != 0) {
        do {
            *arg0++ = *arg1++;
            i--;
        } while (i != -1);
    }
}

static s32 func_801A472C(void) {

    D_801D4A8C = (D_801D4A8C * 128 - D_801D4A8C - D_801D4A8C - D_801D4A8C + 14) & 0x7FFF;
    return D_801D4A8C;
}

u8 *func_801A4758(s32 arg0) {
    u8 *old = D_801D3A54;

    D_801D3A54 = old + arg0;
    return old;
}

static void func_801A4770(s32 arg0, s32 arg1, SVECTOR *arg2, SVECTOR *arg3) {
    arg3->vx = arg2->vx - ((rsin(arg0) * arg1) >> 12);
    arg3->vz = arg2->vz - ((rcos(arg0) * arg1) >> 12);
}

void func_801A47F4(MATRIX *arg0) {
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];

    *(s32 *)&arg0->m[0][0] = *(s32 *)&D_800F02C8.m[0][0];
    *(s32 *)&arg0->m[0][2] = *(s32 *)&D_800F02C8.m[0][2];
    *(s32 *)&arg0->m[1][1] = *(s32 *)&D_800F02C8.m[1][1];
    *(s32 *)&arg0->m[2][0] = *(s32 *)&D_800F02C8.m[2][0];
    arg0->m[2][2] = D_800F02C8.m[2][2];
}

#ifdef NON_MATCHING
void func_801A48AC(BattleEffectSlot *arg0, s16 *arg1) {
    func_801A48AC_work *work;
    EffectJoint *joints;
    EffectMesh *mesh;
    u32 *part;
    s16 *stream;
    SVECTOR out;
    s32 parts;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    work = func_800B3698(sizeof(func_801A48AC_work));
    work->unk4 = -0x10000;
    work->unk0 = 0x10000;
    work->unk14 = arg0->unk07C;
    joints = arg0->unk060.mesh->skeleton->joints;
    work->unk8 = 0;
    work->unkC = ONE;
    mesh = arg0->unk060.mesh;
    part = mesh->parts;
    parts = *part++;
    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *part++);
        if (work->unk14 & (1 << i)) {
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                MATRIX *mtx = &joints[*stream++].mtx;

                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                count = *stream++;
                while (--count != -1) {
                    gte_func_801A459C(stream);
                    gte_rtps();
                    stream += 3;
                    // The original stores only the second half, for which the SDK has no macro.
                    gte_stsv(&out);
                    work->unk10 = out.vy;
                    if (work->unk10 < work->unk0) {
                        work->unk0 = work->unk10;
                    }
                    if (work->unk10 > work->unk4) {
                        work->unk4 = work->unk10;
                    }
                }
            }
        }
    }
    arg1[0] = work->unk4;
    arg1[1] = work->unk0;
    func_800B36B8(sizeof(func_801A48AC_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_41D4", func_801A48AC);
#endif

s32 func_801A4AD0(func_801A4AD0_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim = func_800B3698(sizeof(BattleEffectPrim));

    RotMatrix(&arg0->unk1C, &m);
    m.t[0] = arg0->unkC.vx;
    m.t[1] = arg0->unkC.vy;
    m.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801AF20C;
    prim->flags = 0;
    D_801D3A58 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D3A58);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk1C.vx += arg0->unk24.vx;
    arg0->unk1C.vy += arg0->unk24.vy;
    arg0->unk1C.vz += arg0->unk24.vz;
    arg0->unk14.vy += 15;
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    if (arg0->unkC.vy > 0) {
        arg0->unkC.vy = 0;
        arg0->unk14.vy = -arg0->unk14.vy;
    }
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 20 ? 2 : 0;
}

s32 func_801A4C2C(func_801A4C2C_arg0 *arg0) {
    D_801D4B00_Entry *entry = &D_801D4B00[arg0->unk14.pad];
    BattleSpritePrim *prim;

    func_800C96E4(&arg0->unkC, entry->unk6, -(entry->unk6 >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = entry->unk0;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    D_801D3A58 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D3A58);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= entry->unk4) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return 0;
}

void func_801A4D68(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    SVECTOR pos;
    func_801A4C2C_arg0 *task;

    func_800B3960(D_801D4A94, arg0, 0, &pos);
    pos.pad = 0;
    do {
        task = func_800B2A84(&D_801D4AB8, func_801A4C2C);
        if (task == NULL) {
            return;
        }
        task->unkC = pos;
        switch (arg2) {
        case 0:
            task->unk14.vx = (func_801A472C() & 0xFF) - 128;
            task->unk14.vy = (func_801A472C() & 0xFF) - 128;
            task->unk14.vz = -(func_801A472C() & 0x7F) - 128;
            break;
        case 1:
            task->unk14.vx = (func_801A472C() & 0xFF) - 128;
            task->unk14.vy = -(func_801A472C() & 0x7F) - 128;
            task->unk14.vz = (func_801A472C() & 0xFF) - 128;
            break;
        case 2: {
            s32 angle = func_801A472C();
            s32 speed = (func_801A472C() & 0xFF) + 256;


            task->unk14.vx = (rsin(angle) * speed) >> 12;
            task->unk14.vy = (rcos(angle) * speed) >> 12;
            task->unk14.vz = (func_801A472C() & 0x3F) - 32;
            break;
        }
        case 3: {
            s32 angle = func_801A472C();
            s32 speed = (func_801A472C() & 0x7F) + 128;


            task->unk14.vx = (rsin(angle) * speed) >> 12;
            task->unk14.vz = (rcos(angle) * speed) >> 12;
            task->unk14.vy = -(func_801A472C() & 0x7F) - 128;
            task->unk1C.vx = task->unk1C.vz = 0;
            task->unk1C.vy = 20;
            goto next;
        }
        case 4: {
            s32 angle = func_801A472C();
            s32 radius = func_801A472C() & 0x3FF;

            task->unkC.vx += (rsin(angle) * radius) >> 11;
            task->unkC.vz += (rcos(angle) * radius) >> 12;
            task->unkC.vy -= func_801A472C() & 0x7FF;
            task->unk14.vx = task->unk14.vz = task->unk14.vy = 0;
            task->unk1C.vx = task->unk1C.vz = 0;
            task->unk1C.vy = -20;
            goto next;
        }
        }
        task->unk1C.vx = -task->unk14.vx >> 3;
        task->unk1C.vy = -task->unk14.vy >> 3;
        task->unk1C.vz = -task->unk14.vz >> 3;
    next:
        task->unk14.pad = arg3;
    } while (--arg1 != 0);
}

s32 func_801A5048(func_801A5048_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D3A58;
    prim->anim = &D_801AD714;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 8 ? 2 : 0;
}

void func_801A50EC(s32 arg0, s32 arg1) {
    SVECTOR pos;
    func_801A5048_arg0 *task;

    func_800B3960(D_801D4A94, arg0, 0, &pos);
    pos.pad = 0;
    task = func_800B2A84(&D_801D4AA8, func_801A5048);
    if (task != NULL) {
        task->unkC = pos;
        if (arg1 == 0) {
            task->unkC.vz -= 128;
        }
    }
}

void func_801A5184(func_801A7D20_arg0 *arg0) {
    func_801A23D0_arg2 req;
    SVECTOR pos;
    SVECTOR base;
    u32 time;

    if (arg0->unkC == 0) {
        func_801A4770(D_801D4A94->facing + 0x800, (arg0->unk14->unk026 >> 1) + D_801D4A94->unk026 + (D_801D4A94->unk026 >> 1), &arg0->unk28, &D_801D4A94->pos);
        func_800B2A00(&D_801D4AB8, D_801D3A54, sizeof(func_801A4C2C_arg0), 32);
        D_801D3A54 += 32 * sizeof(func_801A4C2C_arg0);
        func_800B2A00(&D_801D4AA8, D_801D3A54, sizeof(func_801A5048_arg0), 2);
        D_801D3A54 += 2 * sizeof(func_801A5048_arg0);
        arg0->unk48 = (s32 *)D_801D3A54;
        D_801D3A54 += 0x14C;
        arg0->unk4C = (s32 *)D_801D3A54;
        D_801D3A54 += 0x64;
        arg0->unk50 = (func_801A3EA4_arg1 *)D_801D3A54;
        D_801D3A54 += sizeof(func_801A3EA4_arg1);
        effectPoseInit(&D_801AFEDC, arg0->unk48, 0x14C);
        effectPoseInit(&D_801B2680, arg0->unk4C, 0x64);
        func_801A41D4(arg0->unk50, 6, 13, 17, 21, 14, 18, 22);
    }
    arg0->unk14->facing = D_801D4A94->facing + 0x800;
    func_800B2B68(&D_801D4AB8);
    func_800B2B68(&D_801D4AA8);
    time = arg0->unkC - 27;
    if (time < 15) {
        func_800B3960(D_801D4A94, 22, 0, &pos);
        MulMatrix0(&D_800EF2D0[0].mtx, func_801A32B4(D_801D4A94, 18), &req.unk0);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = pos.vy;
        req.unk0.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -128;
        req.unk24 = 0;
        req.unk28 = D_801D3A50->unk74;
        effectPoseWalk(arg0->unk4C, func_801A23D0, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 33;
    if (time < 14) {
        func_800B3960(D_801D4A94, 22, 0, &base);
        effectMatrixSetRotY(-0x400, &req.unk0);
        req.unk0.t[0] = base.vx;
        req.unk0.t[1] = base.vy;
        req.unk0.t[2] = base.vz - 200;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -256;
        req.unk24 = 0;
        req.unk28 = D_801D3A50->unk74;
        effectPoseWalk(arg0->unk48, func_801A23D0, (EffectDrawRequest *)&req);
    }
    func_801A3EA4(D_801D4A94, arg0->unk50);
    if (arg0->unkC < 27) {
        func_801A4260(D_801D4A94, arg0->unk50);
    }
    if (arg0->unkC == 8) {
        func_801A4D68(21, 16, 0, 0);
        func_801A50EC(21, 0);
        arg0->unk14->pos.vz -= 50;
    } else if (arg0->unkC == 9) {
        arg0->unk14->pos.vz += 50;
    } else if (arg0->unkC == 13) {
        func_801A4D68(22, 16, 0, 0);
        func_801A50EC(22, 0);
        arg0->unk14->pos.vz -= 50;
    } else if (arg0->unkC == 14) {
        arg0->unk14->pos.vz += 50;
    } else if (arg0->unkC == 22) {
        func_801A4D68(21, 16, 1, 0);
        func_801A50EC(21, 1);
        arg0->unk14->pos.vz -= 50;
    } else if (arg0->unkC == 23) {
        arg0->unk14->pos.vz += 50;
    } else if (arg0->unkC >= 32 && arg0->unkC < 34) {
        if (arg0->unkC == 32) {
            func_800BFE1C(D_801D4A90->anims[arg0->unkE].parts);
        }
        if (arg0->unkC == 33) {
            func_800C6D3C(0, 1, 1, 128);
            func_801A4D68(22, 32, 0, 0);
        }
        arg0->unk14->pos.vz -= 200;
    }
    if (arg0->unkC == 8) {
        func_800C4764(D_801D1D04, 0, 128);
    }
}

void func_801A5630(BattleEffectSlot *arg0, s32 arg1) {
    SVECTOR pos;
    func_801A4C2C_arg0 *task;
    s32 radius;
    s32 tilt;
    s32 turn;
    s32 side;
    s32 i;

    func_800B3960(arg0, arg1, 0, &pos);
    // The match needs the loop to count down.
    i = 2;
    do {
        task = func_800B2A84(&D_801D4AB8, func_801A4C2C);
        if (task == NULL) {
            return;
        }
        radius = (arg0->unk026 + 0x1000) >> 4;
        tilt = func_801A472C();
        turn = func_801A472C();
        side = (rcos(tilt) * radius) >> 12;
        task->unkC.vy = pos.vy - ((rsin(tilt) * radius) >> 12);
        task->unkC.vx = pos.vx - ((rsin(turn) * side) >> 12);
        task->unkC.vz = pos.vz + ((rcos(turn) * side) >> 12);
        task->unkC.pad = 0;
        task->unk14.pad = 2;
        task->unk14.vx = task->unk14.vy = task->unk14.vz = task->unk1C.vx = task->unk1C.vy = task->unk1C.vz = 0;
    } while (--i != 0);
}

void func_801A576C(func_801A7D20_arg0 *arg0) {
    func_801A23D0_arg2 req;
    SVECTOR pos;

    if (arg0->unkC == 0) {
        func_801A4770(D_801D4A94->facing + 0x800, (arg0->unk14->unk026 >> 1) + (D_801D4A94->unk026 >> 1) + 128, &arg0->unk28, &D_801D4A94->pos);
        func_800B2A00(&D_801D4AB8, D_801D3A54, sizeof(func_801A4C2C_arg0), 64);
        D_801D3A54 += 64 * sizeof(func_801A4C2C_arg0);
        arg0->unk48 = (s32 *)D_801D3A54;
        D_801D3A54 += 0x5C8;
        arg0->unk50 = (func_801A3EA4_arg1 *)D_801D3A54;
        D_801D3A54 += sizeof(func_801A3EA4_arg1);
        effectPoseInit(&D_801B35AC, arg0->unk48, 0x5C8);
        func_801A41D4(arg0->unk50, 1, 9);
    }
    func_801A3EA4(D_801D4A94, arg0->unk50);
    func_800B2B68(&D_801D4AB8);
    arg0->unk14->facing = D_801D4A94->facing + 0x800;
    if (arg0->unkC >= 31 && arg0->unkC < 45) {
        if (arg0->unkC == 31) {
            func_800B3960(D_801D4A94, 9, 0, &arg0->unk54);
        }
        effectMatrixSetRotY(-0x400, &req.unk0);
        req.unk0.t[0] = arg0->unk54.vx;
        req.unk0.t[1] = arg0->unk54.vy;
        req.unk0.t[2] = arg0->unk54.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = 0;
        req.unk24 = 0;
        req.unk28 = D_801D3A50->unk74;
        effectPoseWalk(arg0->unk48, func_801A23D0, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 9) {
        func_800B3960(D_801D4A94, 22, 0, &arg0->unk60.a.unk0);
    }
    if (arg0->unkC >= 10 && arg0->unkC < 32) {
        func_800B3960(D_801D4A94, 22, 0, &pos);
        arg0->unk14->pos.vx += pos.vx - arg0->unk60.a.unk0.vx;
        arg0->unk14->pos.vy += pos.vy - arg0->unk60.a.unk0.vy;
        arg0->unk14->pos.vz += pos.vz - arg0->unk60.a.unk0.vz;
        arg0->unk60.a.unk0 = pos;
    }
    if (arg0->unkC >= 25 && arg0->unkC < 33) {
        func_801A4260(D_801D4A94, arg0->unk50);
    }
    if (arg0->unkC == 31) {
        func_801A4D68(22, 32, 2, 1);
    }
    if (arg0->unkC == 32) {
        arg0->unk14->pos = arg0->unk30;
        func_800BFE1C(D_801D4A90->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 33) {
        func_800C6D3C(0, 1, 1, 128);
    }
    if (arg0->unkC >= 35 && arg0->unkC < 39) {
        func_801A5630(D_801D4A94, 9);
        func_801A5630(arg0->unk14, 0xF0);
    }
    if (arg0->unkC == 13) {
        func_800C4764(D_801D1EBC, 0, 128);
    }
}

void func_801A5AFC(func_801A7D20_arg0 *arg0) {
    func_801A23D0_arg2 req;
    SVECTOR unused; // never used, but the stack frame only matches the original with it

    func_801A2118(&D_800F02C8, &D_801D3A5C);
    if (arg0->unkC == 0) {
        func_801A4770(D_801D4A94->facing + 0x800, (arg0->unk14->unk026 >> 1) + D_801D4A94->unk026 + 256, &arg0->unk28, &D_801D4A94->pos);
        arg0->unk48 = (s32 *)D_801D3A54;
        D_801D3A54 += 0x360;
        arg0->unk4C = (s32 *)D_801D3A54;
        D_801D3A54 += 0x64;
        arg0->unk50 = (func_801A3EA4_arg1 *)D_801D3A54;
        D_801D3A54 += sizeof(func_801A3EA4_arg1);
        effectPoseInit(&D_801B96B4, arg0->unk48, 0x360);
        effectPoseInit(&D_801BCA8C, arg0->unk4C, 0x64);
        func_801A41D4(arg0->unk50, 3, 12, 16, 20);
    }
    func_801A3EA4(D_801D4A94, arg0->unk50);
    if (arg0->unkC >= 32 && arg0->unkC < 46) {
        if (arg0->unkC == 32) {
            func_800B3960(D_801D4A94, 20, 0, &arg0->unk54);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk54.vx;
        req.unk0.t[1] = arg0->unk54.vy;
        req.unk0.t[2] = arg0->unk54.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -256;
        req.unk24 = 0;
        req.unk28 = D_801D3A50->unk74;
        effectPoseWalk(arg0->unk48, func_801A23D0, (EffectDrawRequest *)&req);
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk54.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unk54.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        effectPoseWalk(arg0->unk4C, func_801A23D0, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC >= 25 && arg0->unkC < 33) {
        func_801A4260(D_801D4A94, arg0->unk50);
    }
    if (arg0->unkC == 32) {
        func_800BFE1C(D_801D4A90->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 33) {
        func_800C6D3C(0, 1, 1, 128);
    }
    if (arg0->unkC == 30) {
        func_800C4764(D_801D2038, 0, 128);
    }
}

void func_801A5D9C(s32 *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    MATRIX m;
    SVECTOR *out;
    s32 count;
    s16 *table;
    s16 *depth;

    effectMatrixSetRotZ(arg3, &m);
    SetRotMatrix(&m);
    arg0++;
    out = (SVECTOR *)(arg0 + 1);
    depth = (s16 *)arg0;
    table = D_801D3A88;
    count = *(s32 *)depth;
    depth += 4;
    do {
        gte_ldv0(arg1);
        gte_mvmva(1, 0, 0, 3, 0);
        arg1++;
        gte_stsv(out);
        out->vx -= (arg2 * table[*depth >> 1]) >> 13;
        *depth = (*depth * arg2) >> 10;
        depth += 4;
        out++;
    } while (--count != 0);
}

void func_801A5E98(func_801A7D20_arg0 *arg0) {
    func_801A23D0_arg2 req;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    VECTOR scale;
    MATRIX m;
    BattleEffectPrim *prim;
    u32 time;

    if (arg0->unkC == 0) {
        func_801A4770(D_801D4A94->facing + 0x800, (arg0->unk14->unk026 >> 1) + D_801D4A94->unk026 + (D_801D4A94->unk026 >> 1), &arg0->unk28, &D_801D4A94->pos);
        arg0->unk60.b.unk0 = (SVECTOR *)D_801D3A54;
        D_801D3A54 += 77 * sizeof(SVECTOR);
        arg0->unk48 = (s32 *)D_801D3A54;
        D_801D3A54 += 0x23C;
        arg0->unk50 = (func_801A3EA4_arg1 *)D_801D3A54;
        D_801D3A54 += sizeof(func_801A3EA4_arg1);
        func_801A4700((s32 *)arg0->unk60.b.unk0, D_801AF3E4, 77 * sizeof(SVECTOR) / 4);
        effectPoseInit(&D_801B6FA4, arg0->unk48, 0x23C);
        func_801A41D4(arg0->unk50, 3, 12, 16, 20);
    }
    func_801A3EA4(D_801D4A94, arg0->unk50);
    if (arg0->unkC >= 32 && arg0->unkC < 46) {
        if (arg0->unkC == 32) {
            func_800B3960(D_801D4A94, 20, 0, &arg0->unk54);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk54.vx;
        req.unk0.t[1] = arg0->unk54.vy;
        req.unk0.t[2] = arg0->unk54.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -256;
        req.unk24 = 0;
        req.unk28 = D_801D3A50->unk74;
        effectPoseWalk(arg0->unk48, func_801A23D0, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 29;
    if (time < 8) {
        if (time < 4) {
            func_800B3960(D_801D4A94, 20, 0, &arg0->unk60.b.unkC);
        }
        scale.vx = arg0->unk60.b.unkC.vx - arg0->unk60.b.unk4.vx;
        scale.vy = arg0->unk60.b.unkC.vy - arg0->unk60.b.unk4.vy;
        scale.vz = arg0->unk60.b.unk4.vz - arg0->unk60.b.unkC.vz;
        func_800B51F8(&scale, &m);
        scale.vx = scale.vy = scale.vz = 0x200;
        ScaleMatrix(&m, &scale);
        m.t[0] = arg0->unk60.b.unkC.vx;
        m.t[1] = arg0->unk60.b.unkC.vy;
        m.t[2] = arg0->unk60.b.unkC.vz;
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801AF3DC;
        if (time < 4) {
            prim->flags = 0x30;
        } else {
            prim->flags = 0xF0;
            prim->unk08.word = 0;
            prim->depth = (time - 4) << 10;
        }
        D_801D3A58 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D3A58);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    time = arg0->unkC - 28;
    if (time < 4) {
        if (time == 0) {
            func_800B3960(D_801D4A94, 20, 0, &arg0->unk60.b.unk4);
        }
        func_801A5D9C(D_801AF3DC, arg0->unk60.b.unk0, (time << 10) | 0x100, time << 10);
    }
    if (arg0->unkC == 37) {
        func_801A4700(D_801AF3E4, (s32 *)arg0->unk60.b.unk0, 77 * sizeof(SVECTOR) / 4);
    }
    if (arg0->unkC >= 25 && arg0->unkC < 33) {
        func_801A4260(D_801D4A94, arg0->unk50);
    }
    if (arg0->unkC == 32) {
        func_800BFE1C(D_801D4A90->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 32) {
        func_800C6D3C(0, 1, 1, 128);
    }
    if (arg0->unkC == 27) {
        func_800C4764(D_801D2118, 0, 128);
    }
}

void *func_801A62A0(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A62A0_rec *rec;
    func_801A62A0_packet *p;
    func_801A62A0_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 otz;
    u32 *verts;
    s32 *data;

    data = arg0->cursor;
    count = *data;
    verts = arg0->verts;
    arg0->cursor = data + 1;
    rec = (func_801A62A0_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        // The match needs the load in a loop of its own.
        do {
            gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        } while (0);
        gte_rtpt();
        setlen(p, 6);
        p->unk4 = rec->unk0;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & (FUNC_801A62A0_GTE_FLAG_20000 | FUNC_801A62A0_GTE_FLAG_40000))) {
            gte_nclip();
            clip = 0;
            gte_stopz(&arg0->nclip);
            if (arg0->nclip >= 0 || (arg0->flags & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
                gte_avsz3();
                if (p->unk8 > FUNC_801A62A0_SCREEN_WIDTH) {
                    clip = FUNC_801A62A0_FLAG_1;
                }
                if (p->unk10 > FUNC_801A62A0_SCREEN_WIDTH) {
                    clip |= FUNC_801A62A0_FLAG_2;
                }
                if (p->unk18 > FUNC_801A62A0_SCREEN_WIDTH) {
                    clip |= FUNC_801A62A0_FLAG_4;
                }
                if (p->unkA > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_10;
                }
                if (p->unk12 > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_20;
                }
                if (p->unk1A > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_40;
                }
                if ((clip & (FUNC_801A62A0_FLAG_1 | FUNC_801A62A0_FLAG_2 | FUNC_801A62A0_FLAG_4)) != (FUNC_801A62A0_FLAG_1 | FUNC_801A62A0_FLAG_2 | FUNC_801A62A0_FLAG_4) &&
                    (clip & (FUNC_801A62A0_FLAG_10 | FUNC_801A62A0_FLAG_20 | FUNC_801A62A0_FLAG_40)) != (FUNC_801A62A0_FLAG_10 | FUNC_801A62A0_FLAG_20 | FUNC_801A62A0_FLAG_40)) {
                    gte_stotz(&arg0->otz);
                    p->unkC = rec->unkC;
                    p->unk14 = rec->unk10;
                    otz = arg0->otz + arg0->depth;
                    arg0->otz = otz;
                    if (otz >= 0) {
                        poly = p;
                        p++;
                        tpage = (DR_TPAGE *)p;
                        p = (func_801A62A0_packet *)(tpage + 1);
                        ot = &arg1[otz >> arg2];
                        setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                        addPrim(ot, tpage);
                        addPrim(ot, poly);
                        tpage = (DR_TPAGE *)p;
                        p = (func_801A62A0_packet *)(tpage + 1);
                        setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(ot, tpage);
                    }
                }
            }
        }
    }
    arg0->cursor = (s32 *)rec;
    return p;
}

void *func_801A65B8(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A65B8_rec *rec;
    func_801A65B8_packet *p;
    func_801A65B8_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 otz;
    u32 *verts;
    s32 *data;

    data = arg0->cursor;
    count = *data;
    verts = arg0->verts;
    arg0->cursor = data + 1;
    rec = (func_801A65B8_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 8);
        p->unk4 = rec->unk0;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & (FUNC_801A62A0_GTE_FLAG_20000 | FUNC_801A62A0_GTE_FLAG_40000))) {
            gte_nclip();
            clip = 0;
            gte_stopz(&arg0->nclip);
            if (arg0->nclip >= 0 || (arg0->flags & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
                gte_ldv0(&verts[rec->unkA]);
                gte_rtps();
                if (p->unk8 > FUNC_801A62A0_SCREEN_WIDTH) {
                    clip = FUNC_801A62A0_FLAG_1;
                }
                if (p->unk10 > FUNC_801A62A0_SCREEN_WIDTH) {
                    clip |= FUNC_801A62A0_FLAG_2;
                }
                if (p->unk18 > FUNC_801A62A0_SCREEN_WIDTH) {
                    clip |= FUNC_801A62A0_FLAG_4;
                }
                if (p->unkA > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_10;
                }
                if (p->unk12 > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_20;
                }
                if (p->unk1A > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_40;
                }
                gte_stsxy(&p->unk20);
                gte_avsz4();
                if (p->unk20 > FUNC_801A62A0_SCREEN_WIDTH) {
                    clip |= FUNC_801A62A0_FLAG_8;
                }
                if (p->unk22 > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_80;
                }
                if ((clip & (FUNC_801A62A0_FLAG_1 | FUNC_801A62A0_FLAG_2 | FUNC_801A62A0_FLAG_4 | FUNC_801A62A0_FLAG_8)) != (FUNC_801A62A0_FLAG_1 | FUNC_801A62A0_FLAG_2 | FUNC_801A62A0_FLAG_4 | FUNC_801A62A0_FLAG_8) &&
                    (clip & (FUNC_801A62A0_FLAG_10 | FUNC_801A62A0_FLAG_20 | FUNC_801A62A0_FLAG_40 | FUNC_801A62A0_FLAG_80)) != (FUNC_801A62A0_FLAG_10 | FUNC_801A62A0_FLAG_20 | FUNC_801A62A0_FLAG_40 | FUNC_801A62A0_FLAG_80)) {
                    gte_stotz(&arg0->otz);
                    p->unkC = rec->unkC;
                    p->unk14 = rec->unk10;
                    p->unk1C = rec->unk14;
                    otz = arg0->otz + arg0->depth;
                    arg0->otz = otz;
                    if (otz >= 0) {
                        poly = p;
                        p++;
                        tpage = (DR_TPAGE *)p;
                        p = (func_801A65B8_packet *)(tpage + 1);
                        ot = &arg1[otz >> arg2];
                        setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                        addPrim(ot, tpage);
                        addPrim(ot, poly);
                        tpage = (DR_TPAGE *)p;
                        p = (func_801A65B8_packet *)(tpage + 1);
                        setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(ot, tpage);
                    }
                }
            }
        }
    }
    arg0->cursor = (s32 *)rec;
    return p;
}

void *func_801A6934(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *data = arg0->stream;

    data = (s32 *)((u8 *)data + *data);
    arg0->cursor = data + 4;
    if (data[4] != 0) {
        arg3 = func_801A62A0(arg0, arg1, arg2, arg3);
    } else {
        arg0->cursor = data + 5;
    }
    data = arg0->cursor;
    if (*data != 0) {
        arg3 = func_801A65B8(arg0, arg1, arg2, arg3);
    } else {
        arg0->cursor = data + 1;
    }
    return arg3;
}

void *func_801A69E4(func_801A6EF4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A69E4_rec *rec;
    func_801A69E4_packet *p;
    func_801A69E4_packet *poly;
    POLY_F3 *shade;
    DR_TWIN *twin;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 *verts;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk4;
    arg0->unk24 = data + 1;
    rec = (func_801A69E4_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        // The match needs the load in a loop of its own.
        do {
            gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        } while (0);
        gte_rtpt();
        setlen(p, 7);
        p->unk4.word = rec->unk0;
        p->unkC.word = rec->unkC;
        p->unk14.word = rec->unk10;
        // The match needs the coordinates read as the upper half of a word.
        p->unk1C.word = *(u32 *)&rec->unk8 >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (FUNC_801A62A0_GTE_FLAG_20000 | FUNC_801A62A0_GTE_FLAG_40000))) {
            gte_nclip();
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 >= 0) {
                gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
                gte_avsz3();
                clip = p->unk8 > FUNC_801A62A0_SCREEN_WIDTH;
                if (p->unk10 > FUNC_801A62A0_SCREEN_WIDTH) {
                    clip |= FUNC_801A62A0_FLAG_2;
                }
                if (p->unk18 > FUNC_801A62A0_SCREEN_WIDTH) {
                    clip |= FUNC_801A62A0_FLAG_4;
                }
                if (p->unkA > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_10;
                }
                if (p->unk12 > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_20;
                }
                if (p->unk1A > FUNC_801A62A0_SCREEN_HEIGHT) {
                    clip |= FUNC_801A62A0_FLAG_40;
                }
                if ((clip & (FUNC_801A62A0_FLAG_1 | FUNC_801A62A0_FLAG_2 | FUNC_801A62A0_FLAG_4)) != (FUNC_801A62A0_FLAG_1 | FUNC_801A62A0_FLAG_2 | FUNC_801A62A0_FLAG_4) &&
                    (clip & (FUNC_801A62A0_FLAG_10 | FUNC_801A62A0_FLAG_20 | FUNC_801A62A0_FLAG_40)) != (FUNC_801A62A0_FLAG_10 | FUNC_801A62A0_FLAG_20 | FUNC_801A62A0_FLAG_40)) {
                    gte_stotz(&arg0->unk30);
                    if (arg0->unkC != 0) {
                        gte_ldrgb(&p->unk4);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&p->unk4);
                        p->unk4.cv.cd = 0x26;
                    }
                    v0 = p->unkC.byte[1] + arg0->unk12;
                    v1 = p->unk14.byte[1] + arg0->unk12;
                    v2 = p->unk1C.byte[1] + arg0->unk12;
                    if ((v0 | v1 | v2) >= 0x100) {
                        p->unkC.byte[1] = v0 - (u8)arg0->unk1C.h;
                        p->unk14.byte[1] = v1 - (u8)arg0->unk1C.h;
                        p->unk1C.byte[1] = v2 - (u8)arg0->unk1C.h;
                    } else {
                        p->unkC.byte[1] = v0;
                        p->unk14.byte[1] = v1;
                        p->unk1C.byte[1] = v2;
                    }
                    poly = p;
                    p++;
                    twin = (DR_TWIN *)p;
                    p = (func_801A69E4_packet *)(twin + 1);
                    ot = &arg1[arg0->unk30 >> arg2];
                    setTexWindow(twin, &arg0->unk14);
                    addPrim(ot, twin);
                    addPrim(ot, poly);
                    twin = (DR_TWIN *)p;
                    p = (func_801A69E4_packet *)(twin + 1);
                    setTexWindow(twin, &arg0->unk1C);
                    addPrim(ot, twin);
                    if (arg0->unkC != 0) {
                        shade = (POLY_F3 *)p;
                        p = (func_801A69E4_packet *)(shade + 1);
                        setlen(shade, 4);
                        setcode(shade, 0x22);
                        *(u32 *)&shade->x0 = *(u32 *)&poly->unk8;
                        *(u32 *)&shade->x1 = *(u32 *)&poly->unk10;
                        *(u32 *)&shade->x2 = *(u32 *)&poly->unk18;
                        shade->r0 = shade->g0 = shade->b0 = 64 - (arg0->unkC >> 6);
                        addPrim(ot, shade);
                        tpage = (DR_TPAGE *)p;
                        p = (func_801A69E4_packet *)(tpage + 1);
                        setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(ot, tpage);
                    }
                }
            }
        }
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}

void *func_801A6EF4(func_801A6EF4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *file = arg0->unk0;

    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 2;
    return func_801A69E4(arg0, arg1, arg2, arg3);
}

void func_801A6F2C(func_801A7D20_arg0 *arg0) {
    func_801A23D0_arg2 req;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    u32 time;

    func_801A2118(&D_800F02C8, &D_801D3A5C);
    if (arg0->unkC == 0) {
        func_801A4770(D_801D4A94->facing + 0x800, (arg0->unk14->unk026 >> 1) + D_801D4A94->unk026 + (D_801D4A94->unk026 >> 1), &arg0->unk28, &D_801D4A94->pos);
        arg0->unk54 = D_801D4A94->pos;
        arg0->unk48 = (s32 *)D_801D3A54;
        D_801D3A54 += 0xE0;
        arg0->unk4C = (s32 *)D_801D3A54;
        D_801D3A54 += 0x388;
        func_800B2A00(&D_801D4AB8, D_801D3A54, sizeof(func_801A4C2C_arg0), 64);
        D_801D3A54 += 64 * sizeof(func_801A4C2C_arg0);
        effectPoseInit(&D_801C41BC, arg0->unk48, 0xE0);
        effectPoseInit(&D_801C7838, arg0->unk4C, 0x388);
    }
    if (arg0->unkC < 16) {
        effectMatrixSetRotY(0x800, &req.unk0);
        req.unk0.t[0] = arg0->unk54.vx;
        req.unk0.t[1] = arg0->unk54.vy;
        req.unk0.t[2] = arg0->unk54.vz - 500;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -256;
        req.unk24 = 1;
        req.unk28 = D_801D3A50->unk74;
        effectPoseWalk(arg0->unk48, func_801A23D0, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 20;
    if (time < 50) {
        effectMatrixSetRotY(0x800, &req.unk0);
        req.unk0.t[0] = arg0->unk54.vx;
        req.unk0.t[1] = arg0->unk54.vy;
        req.unk0.t[2] = arg0->unk54.vz - 1000;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = 0;
        req.unk24 = 2;
        req.unk28 = D_801D3A50->unk74;
        req.unk26 = (time * 8) & 0x7F;
        effectPoseWalk(arg0->unk4C, func_801A23D0, (EffectDrawRequest *)&req);
    }
    func_800B2B68(&D_801D4AB8);
    if (arg0->unkC == 30) {
        func_801A4D68(0xF1, 16, 3, 3);
    }
    if (arg0->unkC >= 32 && arg0->unkC < 40) {
        func_801A4D68(0xF1, 8, 4, 4);
    }
    if (arg0->unkC == 31) {
        func_800C6D3C(0, 1, 0, 128);
    }
    if (arg0->unkC >= 32 && arg0->unkC < 34) {
        if (arg0->unkC == 33) {
            func_800BFE1C(D_801D4A90->anims[arg0->unkE].parts);
        }
        arg0->unk14->pos.vz -= 200;
    }
    if (arg0->unkC == 24) {
        func_800C4764(D_801D2210, 0, 128);
    }
}

void func_801A7264(func_801A7D20_arg0 *arg0) {
    BattleEffectSlot *slot = arg0->unk14;
    BattleEffectSlot *other;
    BattleEffectPrim *prim;
    func_801A4AD0_arg0 *task;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    func_801A23D0_arg2 req;
    u32 time; // also counts the new tasks, which the match needs

    if (arg0->unkC == 0) {
        slot->pos = arg0->unk28;
        func_801A4770(D_801D4A94->facing + 0x800, slot->unk026 >> 1, &arg0->unk28, &D_801D4A94->pos);
        func_800B3960(D_801D4A94, 21, 0, &arg0->unk60.a.unk0);
        func_801A48AC(slot, arg0->unk5C);
        arg0->unk60.a.unk8 = 0;
        arg0->unk48 = (s32 *)D_801D3A54;
        D_801D3A54 += 0x128;
        arg0->unk4C = (s32 *)D_801D3A54;
        D_801D3A54 += 0x9E4;
        func_800B2A00(&D_801D4A98, D_801D3A54, sizeof(func_801A4AD0_arg0), 32);
        D_801D3A54 += 32 * sizeof(func_801A4AD0_arg0);
        effectPoseInit(&D_801BD25C, arg0->unk48, 0x128);
        effectPoseInit(&D_801BE8A0, arg0->unk4C, 0x9E4);
    }
    if (arg0->unkC >= 44 && arg0->unkC < 62) {
        MATRIX m;
        SVECTOR pos;

        func_800B3960(D_801D4A94, 19, 0, &pos);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = pos.vz;
        func_801A47F4(&req.unk0);
        req.unk20 = 0;
        req.unk24 = 0;
        req.unk28 = D_801D3A50->unk74;
        effectPoseWalk(arg0->unk48, func_801A23D0, (EffectDrawRequest *)&req);
        if (arg0->unkC < 53) {
            effectMatrixSetRotY((s16)(arg0->unkC << 7), &m);
            func_800B3960(D_801D4A94, 19, 0, &pos);
            m.m[1][1] = -pos.vy << 1;
            m.t[0] = pos.vx;
            m.t[1] = 0;
            m.t[2] = pos.vz;
            CompMatrix(&D_800F02C8, &m, &m);
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            prim = func_800B3698(sizeof(BattleEffectPrim));
            prim->dispatch = D_801ADCC4;
            if (arg0->unkC >= 44) {
                prim->unk08.word = 0;
                prim->depth = (arg0->unkC - 44) << 9;
                prim->flags = 0xF0;
            } else {
                prim->flags = 0x30;
            }
            D_801D3A58 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D3A58);
            func_800B36B8(sizeof(BattleEffectPrim));
            if (arg0->unkC < 50) {
                // The match needs the loop to count down.
                time = 2;
                do {
                    task = func_800B2A84(&D_801D4A98, func_801A4AD0);
                    if (task == NULL) {
                        break;
                    }
                    task->unkC = pos;
                    task->unkC.pad = 0;
                    task->unkC.vx -= 256 - (func_801A472C() & 0x1FF);
                    task->unkC.vz -= 256 - (func_801A472C() & 0x1FF);
                    task->unkC.vy += func_801A472C() & 0xFF;
                    task->unk14.vx = (func_801A472C() & 0x7F) - 64;
                    task->unk14.vz = (func_801A472C() & 0x7F) - 64;
                    task->unk14.vy = func_801A472C() & 0x1F;
                    task->unk1C.vx = func_801A472C();
                    task->unk1C.vy = func_801A472C();
                    task->unk1C.vz = func_801A472C();
                    task->unk24.vx = (func_801A472C() & 0xFF) - 128;
                    task->unk24.vy = (func_801A472C() & 0xFF) - 128;
                    task->unk24.vz = (func_801A472C() & 0xFF) - 128;
                } while (--time != 0);
            }
        }
    }
    time = arg0->unkC - 60;
    if (time < 16) {
        req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = (slot->unk026 + 0x1000) >> 1;
        req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
        req.unk0.t[0] = slot->pos.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = slot->pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk28 = D_801D3A50->unk74;
        req.unk20 = (slot->unk026 - 0x800) >> 3;
        req.unk24 = 0;
        effectPoseWalk(arg0->unk4C, func_801A23D0, (EffectDrawRequest *)&req);
        if (time < 4) {
            time = 4;
            do {
                task = func_800B2A84(&D_801D4A98, func_801A4AD0);
                if (task == NULL) {
                    break;
                }
                task->unkC = slot->pos;
                task->unkC.pad = 0;
                task->unkC.vy = 0;
                task->unk14.vx = (func_801A472C() & 0x1FF) - 256;
                task->unk14.vz = (func_801A472C() & 0x1FF) - 256;
                task->unk14.vy = -(func_801A472C() & 0x7F) - 64;
                task->unk1C.vx = func_801A472C();
                task->unk1C.vy = func_801A472C();
                task->unk1C.vz = func_801A472C();
                task->unk24.vx = (func_801A472C() & 0xFF) - 128;
                task->unk24.vy = (func_801A472C() & 0xFF) - 128;
                task->unk24.vz = (func_801A472C() & 0xFF) - 128;
            } while (--time != 0);
        }
    }
    time = arg0->unkC;
    if (time < 60) {
        SVECTOR pos;
        SVECTOR home;
        SVECTOR *step;

        func_800B3960(D_801D4A94, 21, 0, &pos);
        step = &D_801D4B3C[arg0->unkC];
        slot->mtx.t[0] = slot->pos.vx = arg0->unk28.vx + step->vx;
        slot->mtx.t[1] = slot->pos.vy = arg0->unk28.vy + step->vy - arg0->unk5C[0];
        slot->mtx.t[2] = slot->pos.vz = arg0->unk28.vz + step->vz;
        arg0->unk60.a.unk0 = pos;
        slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
        if (arg0->unkC == 28) {
            func_800C6DEC(slot, &home);
            arg0->unk60.a.unk0.vx += home.vx - D_801D4A94->pos.vx;
            arg0->unk60.a.unk0.vz += home.vz - D_801D4A94->pos.vz;
            D_801D4A94->pos.vx = home.vx;
            D_801D4A94->pos.vz = home.vz;
        }
    }
    if (arg0->unkC >= 58 && arg0->unkC < 68) {
        D_801D4A94->pos.vz += (arg0->unkC - 57) << 7;
    }
    if (arg0->unkC == 61) {
        func_800C6D3C(0, 1, 1, 128);
    }
    if (arg0->unkC == 70) {
        func_800BFE1C(D_801D4A90->anims[arg0->unkE].parts);
    }
    time = arg0->unkC - 55;
    if (time < 256) {
        SVECTOR pos;
        SVECTOR rot;
        VECTOR scale;

        pos.vx = pos.vz = 0;
        if (time < 4) {
            pos.vy = arg0->unk5C[0] + (((arg0->unk5C[1] - arg0->unk5C[0]) * time) >> 3);
            arg0->unk60.a.unk8 -= 0x200;
            if (arg0->unk60.a.unk8 < -0x800) {
                arg0->unk60.a.unk8 = -0x800;
            }
        } else {
            func_801A48AC(slot, arg0->unk5C);
            pos.vy = (arg0->unk5C[0] + arg0->unk5C[1]) >> 1;
        }
        scale.vx = scale.vz = ONE;
        if (time - 4 < 8) {
            scale.vy = ONE - (rsin((time - 4) << 8) >> 1);
            pos.vy = (pos.vy * scale.vy) >> 12;
        } else {
            scale.vy = ONE;
        }
        pos.vx = pos.vz = 0;
        rot.vx = arg0->unk60.a.unk8;
        rot.vy = rot.vz = 0;
        other = slot;
        do {
            if (other->flags & BATTLE_SLOT_FLAG_UNK02) {
                func_801A33C0(other, &rot, &pos, &scale);
                other->flags |= BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK04;
            }
            other = other->unk08C;
        } while (other != slot && other != NULL);
    }
    func_800B2B68(&D_801D4A98);
    if (arg0->unkC == 43) {
        func_800C4764(D_801D232C, 0, 128);
    }
}

void func_801A7AC8(s32 arg0) {
    DR_TPAGE *tpage;
    POLY_G4 *poly;
    BattleGfx *gfx;
    s32 y = (rsin(arg0 << 4) * 80) >> 12;

    tpage = D_801D3A58;
    D_801D3A58 = tpage + 1;
    gfx = D_800FA5E8;
    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
    addPrim(&gfx->frontOT[3], tpage);
    poly = D_801D3A58;
    D_801D3A58 = poly + 1;
    setXY4(poly, 0, y - 80, 320, y - 80, 0, y, 320, y);
    *(u32 *)&poly->r0 = *(u32 *)&poly->r1 = 0x404040;
    *(u32 *)&poly->r2 = *(u32 *)&poly->r3 = 0;
    setPolyG4(poly);
    setSemiTrans(poly, 1);
    addPrim(&gfx->frontOT[3], poly);
    poly = D_801D3A58;
    D_801D3A58 = poly + 1;
    setXY4(poly, 0, 216 - y, 320, 216 - y, 0, 296 - y, 320, 296 - y);
    *(u32 *)&poly->r0 = *(u32 *)&poly->r1 = 0;
    *(u32 *)&poly->r2 = *(u32 *)&poly->r3 = 0x404040;
    setPolyG4(poly);
    setSemiTrans(poly, 1);
    addPrim(&gfx->frontOT[3], poly);
    tpage = D_801D3A58;
    D_801D3A58 = tpage + 1;
    setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
    addPrim(&gfx->frontOT[3], tpage);
}

void func_801A7CA8(void) {
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK08;
        }
    }
}

void func_801A7CE4(void) {
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
    }
}

s32 func_801A7D20(func_801A7D20_arg0 *arg0) {
    BattleEffectSlot *slot;

    arg0->unkF = D_801D4AE8.unk11;
    slot = arg0->unk14;
    do {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags = (slot->flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801D3A34[slot - D_800EF2D0] & BATTLE_SLOT_FLAG_UNK04);
        }
        slot = slot->unk08C;
    } while (slot != arg0->unk14 && slot != NULL);
    if (arg0->unkF == 0) {
        if (arg0->unkC == 0) {
            D_801D4A90->unk009 = 1;
        }
        arg0->unkC = 1;
        return 0;
    }
    if (arg0->unk12 != 0) {
        if (arg0->unk12 >= 4) {
            if (D_801D4AE8.unk10 != 0) {
                arg0->unk13 -= 16;
                if (arg0->unk13 > 128) {
                    func_801A7CE4();
                    func_800C6DB4(0, 0);
                    arg0->unk13 = 0;
                    arg0->unk12 = 0;
                    goto playing;
                }
            } else {
                func_801A7CA8();
                arg0->unk13 += 16;
                if (arg0->unk13 > 64) {
                    arg0->unk13 = 64;
                }
            }
            func_800C6DB4(0x800, 0);
            func_801A7AC8(arg0->unk13);
        }
        arg0->unk12++;
        if (arg0->unk12 > 4) {
            arg0->unk12 = 4;
        }
        return 0;
    }
playing:
    if (D_801D4AE8.unk10 != 0) {
        D_801D3A54 = D_801D3A50->unk934;
        if (arg0->unk10 != 0) {
            arg0->unk18 = D_801D4A94->pos;
            arg0->unk20 = *(SVECTOR *)&D_801D4A94->unkC;
            arg0->unk30 = arg0->unk14->pos;
            func_800C6DEC(arg0->unk14, &arg0->unk28);
            if (arg0->unk14->unk4 == 0x8C) {
                arg0->unk28.vz -= 3200;
            } else if (arg0->unk14->unk4 == 0x54) {
                D_801D4B28[0] = D_800EF2D0[0].pos.vz;
                D_801D4B28[1] = D_800EF2D0[1].pos.vz;
                D_801D4B28[2] = D_800EF2D0[2].pos.vz;
                D_800EF2D0[0].pos.vz += 1000;
                D_800EF2D0[1].pos.vz += 1000;
                D_800EF2D0[2].pos.vz += 1000;
                arg0->unk28.vz -= 2000;
            }
            arg0->unk28.vy = arg0->unk30.vy;
            func_800B3B54(D_801D4A94, &arg0->unk38, &D_801A8844);
            func_801A4338((D_801D3A84_Struct *)D_801D3A54);
            D_801D3A54 += sizeof(D_801D3A84_Struct) + 2 * sizeof(D_801D3A84_Entry);
            func_801A446C(0x2CB, D_801D3A54, 1);
            func_801A446C(0x2CC, D_801D3A54, 0x10);
            D_801D3A54 += 0x8800;
        }
        if (arg0->unkF == 6) {
            D_801D3A50->unk92C[0] = D_801D3A54;
            D_801D3A54 += 0x14000;
            D_801D3A50->unk92C[1] = D_801D3A54;
            D_801D3A54 += 0x14000;
        } else {
            D_801D3A50->unk92C[0] = D_801D3A54;
            D_801D3A54 += 0xE000;
            D_801D3A50->unk92C[1] = D_801D3A54;
            D_801D3A54 += 0xE000;
        }
        D_801D4A94->facing = 0;
        arg0->unk14->pos = arg0->unk30;
        slot = arg0->unk14;
        do {
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                slot->flags = (slot->flags & ~(BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK04)) | (D_801D3A34[slot - D_800EF2D0] & (BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK04));
            }
            slot = slot->unk08C;
        } while (slot != arg0->unk14 && slot != NULL);
        func_800C2AB0(D_801D4A94, arg0->unkF);
        // The file starts with a word, and its offsets count from that word.
        func_800B789C((u16 *)((u8 *)(D_801D24F8 - 2) + D_801D24F8[0]), ((arg0->unkF - 2) << 4) + arg0->unk14->unk91);
        arg0->unk11 = D_801D4B30[arg0->unkF];
        D_801D4AE8.unk10 = 0;
        arg0->unkC = 0;
    }
    if (arg0->unk10 != 0) {
        func_801A44A4();
    }
    if (arg0->unkC <= arg0->unk11) {
        switch (arg0->unkF) {
        case 2:
            func_801A5184(arg0);
            break;
        case 3:
            func_801A576C(arg0);
            break;
        case 4:
            func_801A5AFC(arg0);
            break;
        case 5:
            func_801A5E98(arg0);
            break;
        case 6:
            func_801A6F2C(arg0);
            break;
        case 7:
            func_801A7264(arg0);
            break;
        case 8:
            if (arg0->unkC == 0) {
                D_801D4A94->pos = arg0->unk18;
                *(SVECTOR *)&D_801D4A94->unkC = arg0->unk20;
                arg0->unk14->pos = arg0->unk30;
                slot = arg0->unk14;
                do {
                    if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                        slot->flags = (slot->flags & ~(BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK04)) | (D_801D3A34[slot - D_800EF2D0] & (BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK04));
                    }
                    slot = slot->unk08C;
                } while (slot != arg0->unk14 && slot != NULL);
                if (arg0->unk14->unk4 == 0x54) {
                    D_800EF2D0[0].pos.vz = D_801D4B28[0];
                    D_800EF2D0[1].pos.vz = D_801D4B28[1];
                    D_800EF2D0[2].pos.vz = D_801D4B28[2];
                }
            }
            if (D_801D4A90->unk00A != 0) {
                goto finished;
            }
            if (arg0->unkC == 0) {
                func_800BFE1C(D_801D4A90->anims[arg0->unkE].parts);
                arg0->unk60.byte = 0;
                func_800B2FF8(D_801D3A50->unk92C[0], &arg0->unk60.byte);
            }
            if (arg0->unk60.byte != 0 && arg0->unkC >= arg0->unk11) {
            finished:
                D_801D4A90->unk009 = 1;
                return 2;
            }
            arg0->unkC++;
            return 0;
        }
    }
    arg0->unkC++;
    if (arg0->unkC == arg0->unk11) {
        if (arg0->unk10 != 0 && func_801A4550() != 0) {
            arg0->unkC--;
            return 0;
        }
        arg0->unk10 = 0;
        arg0->unk12 = 1;
        arg0->unk13 = 0;
        D_801D4A90->unk009 = 1;
    }
    if (arg0->unkC > arg0->unk11) {
        arg0->unkC = arg0->unk11;
    }
    return 0;
}

s32 func_801A8538(func_801A8538_arg0 *arg0) {
    func_801A7D20_arg0 *task;
    s32 busy;

    if (arg0->unk14 != 0) {
        D_801D3A58 = D_801D3A50->unk92C[0];
        arg0->unk14 = 0;
    } else {
        D_801D3A58 = D_801D3A50->unk92C[1];
        arg0->unk14 = 1;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801D4AC8, D_801D3A50, sizeof(func_801A7D20_arg0), 1);
        }
        task = func_800B2A84(&D_801D4AC8, func_801A7D20);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, 26);
            task->unkF = 0;
            task->unkE = arg0->unkE;
            task->unk10 = 1;
            task->unk14 = &D_800EF2D0[D_801D4A90->anims[arg0->unkE].parts->half[0].unk0];
            task->unk14 = func_800B36E8(task->unk14);
            func_801A48AC(task->unk14, task->unk5C);
            arg0->unkE++;
        }
    }
    busy = func_800B2B68(&D_801D4AC8);
    if (arg0->unkF != 0 && busy == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 10;
    }
    return 0;
}

func_800B2A84_List *func_801A86F8(EffectAnimSet *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801A8538_arg0 *task;

    if (arg0->unk008 == 0) {
        func_801A0020();
        func_800BB084(D_801D4D1C);
        D_801D3A50 = (D_801D3A50_Struct *)D_801D4D1C;
        D_801D4A90 = arg0;
        D_801D4A94 = &D_800EF2D0[arg0->slot];
        func_800B2A00(&D_801D4AD8, &D_801D4AE8, sizeof(func_801A8538_arg0), 1);
        task = func_800B2A84(&D_801D4AD8, func_801A8538);
        effectFillWords((s32 *)&task->unkC, 0, 3);
        task->unk11 = D_801D4A90->unk008;
        task->unk10 = 0;
        D_801D4A8C = 0;
        return &D_801D4AD8;
    }
    D_801D4AE8.unk11 = arg0->unk008;
    D_801D4AE8.unk10 = 1;
    return NULL;
}
