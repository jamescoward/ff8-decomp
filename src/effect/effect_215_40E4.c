/**
 * @file effect_215_40E4.c
 * @brief My Final Heaven (Zell's Finisher)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801C1570_Entry;

extern D_801C1570_Entry D_801C1570[];

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A544C_vec;

typedef struct {
    /** 0x0 */ func_801A544C_vec unk0;
    /** 0x6 */ func_801A544C_vec unk6;
} func_801A544C_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801C156C_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801C156C_Entry unk8[0];
} D_801C156C_Struct;

extern D_801C156C_Struct *D_801C156C;

#include "effect/effect_215.h"
#include "effect/lib/fill.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_215_2958.h"
#include "battle/bc_object13.h"
#include "battle/bc_object9.h"
#include "effect/gte_func_801A459C.h"
#include "effect/gte_ldv3_block.h"
#include "effect/effect_215_40E4.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ u32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 padC[0x10 - 0xC];
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A4714_arg0; /* 0x18 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ func_801A4714_arg0 unk40;
} func_801A4A0C_work; /* 0x58 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A4E84_work; /* 0x4C */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_801A4FE8_work; /* 0x5C */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[0x1C - 0x1A];
    /** 0x1C */ s16 unk1C;
    /** 0x20 */ u32 unk20;
} func_801A51D0_work; /* 0x24 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
} func_801A4678_ret; /* 0x16 */

typedef struct {
    /** 0x00 */ BattleEffectSlot *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s16 unk1C[2];
} func_801A5544_entry; /* 0x20 */

#define FUNC_801A4678_COUNT 128

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x10 - 0xE];
    /** 0x010 */ EffectMesh unk10;
    /** 0x020 */ u8 pad20[0x30 - 0x20];
    /** 0x030 */ SVECTOR unk30;
    /** 0x038 */ SVECTOR unk38;
    /** 0x040 */ func_801A5544_entry unk40[10];
    /** 0x180 */ SVECTOR unk180;
    /** 0x188 */ s32 unk188[0x188 / 4];
    /** 0x310 */ s32 unk310[0x27C / 4];
    /** 0x58C */ s32 unk58C[0x370 / 4];
    /** 0x8FC */ func_801A4678_ret unk8FC[FUNC_801A4678_COUNT];
    /** 0x13FC */ func_801A4678_ret *unk13FC;
} func_801A5544_arg0; /* 0x1400 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18[0x27C / 4];
} func_801A4518_arg0; /* 0x294 */

typedef struct {
    /** 0x00000 */ func_801A5544_arg0 unk0;
    /** 0x01400 */ func_801A4518_arg0 unk1400[36];
    /** 0x070D0 */ u32 unk70D0[0x48 / 4]; // a D_801C156C_Struct with eight entries
    /** 0x07118 */ u8 unk7118[0x8800];
    /** 0x0F918 */ SVECTOR unkF918[0x180];
    /** 0x10518 */ u8 unk10518[0x12000];
    /** 0x22518 */ u8 unk22518[0x12000];
    /** 0x34518 */ u8 unk34518[1];
} D_801C154C_Struct;

extern D_801C154C_Struct *D_801C154C;
extern BattleEffectSlot *D_801C14E8;
extern func_800B2A84_List D_801C14EC;
extern u8 D_801A73CC[];
extern s32 D_801A7918[];
extern EffectPoseModel D_801AEE90;

static void func_801A4470(s16 arg0, s16 arg1, MATRIX *arg2);
s32 func_801A4518(func_801A4518_arg0 *arg0);
typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A6C78_arg0; /* 0x10 */

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A6C78_bounds; /* 0xC */

extern D_801C154C_Struct D_801C5570;
extern EffectAnimSet *D_801C14E4;
extern func_800B2A84_List D_801C14FC;
extern func_800B2A84_List D_801C150C;
extern func_801A6C78_arg0 D_801C151C;
extern u8 *D_801C1530;
extern SVECTOR D_801C1534;
extern SVECTOR D_801C153C;
extern SVECTOR D_801C1544;
extern u8 D_801A73D0[];
extern u8 D_801A73D8[];
extern u8 D_801A73DC[];
extern u8 D_801A73E4[];
extern u8 D_801A73E8[];
extern u8 D_801A73EC[];
extern char D_801A73F0[];
extern char D_801A7648[];
extern EffectPoseModel D_801A7A70;
extern EffectPoseModel D_801AD2D8;
extern EffectPoseModel D_801AF3D0;
extern EffectPoseModel D_801B0694;
extern EffectPoseModel D_801B3578;
extern EffectPoseModel D_801B4FA8;
extern EffectPoseModel D_801B9A04;
extern EffectPoseModel D_801BB424;
extern EffectPoseModel D_801BC20C;
extern EffectPoseModel D_801BD6D4;
extern func_800B3B54_arg2 D_801BFB74;

void func_801A40E4(D_801C156C_Struct *arg0) {
    D_801C156C = arg0;
    arg0->unk0 = 0;
    D_801C156C->unk1 = 0;
    D_801C156C->unk3 = D_801C156C->unk4 = 0;
    D_801C156C->unk2 = 1;
}

void func_801A411C(s32 arg0) {
    D_801C156C_Entry *entry = &D_801C156C->unk8[D_801C156C->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801C156C->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801C156C->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801C156C->unk2);
        D_801C156C->unk1 = entry->unk0 - 3;
    } else {
        D_801C156C->unk1 = 0;
    }
    D_801C156C->unk4++;
    D_801C156C->unk0 = 0;
}

void func_801A41E8(s16 arg0, u8 *arg1, s16 arg2) {
    D_801C156C_Struct *queue = D_801C156C;
    s32 index = queue->unk3;
    D_801C156C_Entry *entry;

    queue->unk3 = index + 1;
    entry = &queue->unk8[index];
    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A4220(void) {
    D_801C156C_Entry *entry;

    if (D_801C156C->unk0 == 0) {
        if (D_801C156C->unk4 < D_801C156C->unk3) {
            entry = &D_801C156C->unk8[D_801C156C->unk4];
            if (D_801C156C->unk1 != 0) {
                D_801C156C->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A411C);
                D_801C156C->unk0 = 1;
            }
        } else if (D_801C156C->unk1 != 0) {
            D_801C156C->unk1--;
        }
    }
}

s32 func_801A42C8(void) {
    if (D_801C156C->unk3 != D_801C156C->unk4 || D_801C156C->unk0 != 0 || D_801C156C->unk2 == 0 || D_801C156C->unk1 != 0) {
        func_801A4220();
        return 1;
    }
    D_801C156C->unk3 = D_801C156C->unk4 = 0;
    D_801C156C->unk2 = 1;
    return 0;
}

s32 func_801A4350(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C156C->unk4 && D_801C156C->unk2 != 0 && D_801C156C->unk1 == 0) || arg0 + 1 < D_801C156C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A4220();
    }
    return passed;
}

s32 func_801A43E0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C156C->unk4 && D_801C156C->unk2 != 0 && D_801C156C->unk1 == 0) || arg0 + 1 < D_801C156C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A4220();
    }
    return passed;
}

static void func_801A4470(s16 arg0, s16 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s32 sine;
    s32 cosine;
    s32 angle;
    s32 i = 5;

    do {
        *words = 0;
        i--;
        words++;
    } while (i != 0);
    angle = -arg0;
    sine = (rsin(angle) * arg1) >> 12;
    cosine = (rcos(angle) * arg1) >> 12;
    arg2->m[1][1] = arg1;
    arg2->m[2][0] = sine;
    arg2->m[0][2] = -sine;
    arg2->m[0][0] = cosine;
    arg2->m[2][2] = cosine;
}

s32 func_801A4518(func_801A4518_arg0 *arg0) {
    func_801A2CE0_arg2 req;

    func_801A4470(arg0->unk14, arg0->unkC.pad, &req.unk0);
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk24 = -0x80;
    req.unk20 = D_801A73CC;
    req.unk28 = 0;
    req.unk2C = D_801C154C->unkF918;
    return effectPoseWalk(arg0->unk18, func_801A2CE0, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

void func_801A45BC(s32 arg0, s32 arg1, s16 arg2) {
    func_801A4518_arg0 *task = func_800B2A84(&D_801C14EC, func_801A4518);

    if (task != NULL) {
        func_800B3960(D_801C14E8, arg0, arg1, &task->unkC);
        task->unkC.vy = 0;
        task->unkC.pad = arg2;
        task->unk14 = 0;
        effectPoseInit(&D_801AEE90, task->unk18, 0x40);
    }
}

void func_801A4650(func_801A5544_arg0 *arg0) {
    s32 i;

    // The match needs the count to go down.
    for (i = FUNC_801A4678_COUNT - 1; i != -1; i--) {
        arg0->unk8FC[i].unk6 = 0;
    }
    arg0->unk13FC = arg0->unk8FC;
}

func_801A4678_ret *func_801A4678(func_801A5544_arg0 *arg0) {
    func_801A4678_ret *rec = arg0->unk13FC;
    s32 i;

    if (rec->unk6 == 0) {
    found:
        arg0->unk13FC = rec >= &arg0->unk8FC[FUNC_801A4678_COUNT - 1] ? arg0->unk8FC : rec + 1;
        rec->unk10 = rand();
        rec->unk12 = rand();
        rec->unk14 = rand();
        rec->unk15 = rand();
        return rec;
    }
    rec = arg0->unk8FC;
    for (i = FUNC_801A4678_COUNT; i != 0; i--, rec++) { // the match needs the count to go down
        if (rec->unk6 == 0) {
            goto found;
        }
    }
    return NULL;
}

void *func_801A4714(func_801A4714_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTri *entry;
    EffectGouraudTri *tri;
    u32 *verts;
    s32 *cursor;
    s32 *next;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk4;
    verts = arg0->unk0;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk4 = next;
    entry = (EffectEmitGouraudTri *)next;
    for (i = 0, tri = arg3; i < count; i++, entry++) {
        gte_ldv3_block(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(tri, 6);
        tri->rgb0 = entry->colour0;
        gte_stflg(&arg0->unk14);
        if (!(arg0->unk14 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            gte_stsxy3(&tri->x0, &tri->x1, &tri->x2);
            tri->rgb1 = entry->colour1;
            tri->rgb2 = entry->colour2;
            gte_stopz(&arg0->unk8);
            if (arg0->unk8 >= 0) {
                gte_avsz3();
                reject = tri->x0 >= EFFECT_EMIT_CLIP_X;
                if (tri->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (tri->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (tri->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (tri->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (tri->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk10);
                    addPrim(&arg1[arg0->unk10 >> arg2], tri);
                    tri++;
                }
            }
        }
    }
    arg0->unk4 = (s32 *)entry;
    return tri;
}

void *func_801A493C(void *arg0, u32 *arg1, s32 arg2, void *arg3) {
    return arg3;
}

static void func_801A4944(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801C1570_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801C1570[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

#ifdef NON_MATCHING
static void func_801A49B8(s32 arg0, MATRIX *arg1) {
    s32 *word = (s32 *)arg1;
    D_801C1570_Entry *entry;
    s16 x;
    s16 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801C1570[arg0 & 0xFFF];
    y = entry->unk0;
    x = entry->unk2;
    arg1->m[1][1] = ONE;
    arg1->m[2][0] = y;
    arg1->m[0][0] = x;
    arg1->m[0][2] = -y;
    arg1->m[2][2] = x;
}
#else
INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_40E4", func_801A49B8);
#endif

void func_801A4A0C(func_801A5544_arg0 *arg0) {
    func_801A4A0C_work *work;
    func_801A4678_ret *rec;
    s32 i;
    s32 *head;

    work = func_800B3698(sizeof(func_801A4A0C_work));
    rec = arg0->unk8FC;
    // The match needs the count to go down.
    for (i = FUNC_801A4678_COUNT - 1; i != -1; rec++, i--) {
        if (rec->unk6 != 0) {
            func_801A4944(rec->unk10, rec->unkE, &work->unk0);
            func_801A49B8(rec->unk12, &work->unk20);
            gte_MulMatrix0(&work->unk0, &work->unk20, &work->unk0);
            work->unk0.t[0] = rec->unk0;
            work->unk0.t[1] = rec->unk2;
            work->unk0.t[2] = rec->unk4;
            gte_MulMatrix0(&D_800F02C8, &work->unk0, &work->unk0);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldlv0(work->unk0.t);
            gte_rt();
            gte_stlvnl(work->unk0.t);
            gte_SetRotMatrix(&work->unk0);
            gte_SetTransMatrix(&work->unk0);
            head = D_801A7918;
            work->unk40.unk4 = (s32 *)((u8 *)head + head[0] + 0x10); // the offset is in bytes
            work->unk40.unk0 = (u32 *)(head + 2);
            D_800FA5F0 = (s32)func_801A4714(&work->unk40, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
        }
    }
    func_800B36B8(sizeof(func_801A4A0C_work));
}

void func_801A4D9C(func_801A5544_arg0 *arg0) {
    func_801A4678_ret *rec = arg0->unk8FC;
    s32 i;

    // The match needs the count to go down.
    for (i = FUNC_801A4678_COUNT - 1; i != -1; rec++, i--) {
        if (rec->unk6 != 0) {
            rec->unk6--;
            if (rec->unk6 == 0) {
                arg0->unk13FC = rec;
            } else {
                rec->unk10 += rec->unk14 << 2;
                rec->unk12 += rec->unk15 << 2;
                rec->unk0 += rec->unk8;
                rec->unk4 += rec->unkC;
                rec->unk2 += rec->unkA;
                rec->unkA -= 10;
                if (rec->unk2 >= 0) {
                    rec->unkA = -rec->unkA / 2;
                }
            }
        }
    }
}

void func_801A4E84(BattleEffectSlot *arg0) {
    func_801A4E84_work *work = func_800B3698(sizeof(func_801A4E84_work));
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment *other;

    D_800FA5F0 = func_800BC060(arg0, &D_800FA5E8->ot[16], 6, D_800FA5F0);
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk20.unk04 = (func_800BB368_out *)D_800F085C;
    *(s32 *)&work->unk20.unk1C = arg0->unk028.word;
    *(s32 *)&work->unk20.unk28 = 0; // the original clears all four bytes at once
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 6, D_800FA5F0);
    func_800BC420(attach);
    other = arg0->unk078;
    if (other != NULL) {
        work->unk20.unk20 = -1;
        func_800BD1B4(other, &work->unk0);
        D_800FA5F0 = func_800BB1B4(other->mesh, &work->unk20, D_800FA5E8->ot, 6, D_800FA5F0);
        func_800BC420(other);
    }
    func_800B36B8(sizeof(func_801A4E84_work));
}

void func_801A4FE8(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    func_801A4FE8_work *work = func_800B3698(sizeof(func_801A4FE8_work));
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment *other;

    D_800FA5F0 = func_800BC060(arg0, &D_800FA5E8->ot[16], 4, D_800FA5F0);
    RotMatrixYXZ(arg1, &work->unk0);
    work->unk0.t[0] = arg2->vx;
    work->unk0.t[1] = arg2->vy;
    work->unk0.t[2] = arg2->vz;
    CompMatrix(&arg0->mtx, &work->unk0, &work->unk0);
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    ApplyMatrix(&work->unk0, arg2, &work->unk20);
    work->unk0.t[0] -= work->unk20.vx;
    work->unk0.t[1] -= work->unk20.vy;
    work->unk0.t[2] -= work->unk20.vz;
    func_800BD1B4(attach, &work->unk0);
    work->unk30.unk18 = 320;
    work->unk30.unk14 = 0;
    work->unk30.unk16 = 0;
    work->unk30.unk1A = 216;
    work->unk30.unk04 = (func_800BB368_out *)D_800F085C;
    *(s32 *)&work->unk30.unk1C = arg0->unk028.word;
    *(s32 *)&work->unk30.unk28 = 0;
    work->unk30.unk20 = arg0->unk07C;
    work->unk30.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    other = arg0->unk078;
    if (other != NULL) {
        work->unk30.unk20 = -1;
        func_800BD1B4(other, &work->unk0);
        D_800FA5F0 = func_800BB1B4(other->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(other);
    }
    func_800B36B8(sizeof(func_801A4FE8_work));
}

#ifdef NON_MATCHING
void func_801A51D0(BattleEffectSlot *arg0, s16 *arg1) {
    func_801A51D0_work *work;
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

    work = func_800B3698(sizeof(func_801A51D0_work));
    work->unk8.vx = arg0->mtx.t[0];
    work->unk8.vy = arg0->mtx.t[1];
    work->unk8.vz = arg0->mtx.t[2];
    arg0->mtx.t[0] = arg0->pos.vx;
    arg0->mtx.t[1] = arg0->pos.vy;
    arg0->mtx.t[2] = arg0->pos.vz;
    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    arg0->mtx.t[0] = work->unk8.vx;
    arg0->mtx.t[1] = work->unk8.vy;
    arg0->mtx.t[2] = work->unk8.vz;
    work->unk4 = -0x10000;
    work->unk0 = 0x10000;
    work->unk20 = arg0->unk07C;
    joints = arg0->unk060.mesh->skeleton->joints;
    work->unk8.pad = 0;
    work->unk18 = ONE;
    mesh = arg0->unk060.mesh;
    part = mesh->parts;
    parts = *part++;
    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *part++);
        if (work->unk20 & (1 << i)) {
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
                    gte_stsv(&out);
                    work->unk1C = out.vy;
                    if (work->unk1C < work->unk0) {
                        work->unk0 = work->unk1C;
                    }
                    if (work->unk1C > work->unk4) {
                        work->unk4 = work->unk1C;
                    }
                }
            }
        }
    }
    arg1[0] = work->unk4;
    arg1[1] = work->unk0;
    func_800B36B8(sizeof(func_801A51D0_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_40E4", func_801A51D0);
#endif

void func_801A544C(func_801A544C_arg0 *arg0, func_801A544C_arg0 *arg1, s32 arg2) {
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

s32 func_801A5544(func_801A5544_arg0 *arg0) {
    func_801A2CE0_arg2 req;
    func_801A3164_arg2 aura;
    SVECTOR pos;
    func_801A3164_arg2 trail;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    func_801A544C_arg0 cameraA;
    func_801A544C_arg0 cameraB;
    func_801A544C_arg0 cameraC;
    func_801A544C_arg0 cameraD;
    s32 level;
    u32 time;

    if (arg0->unkC < 12) {
        level = arg0->unkC * 2300 / 12;
    } else if (arg0->unkC >= 270) {
        level = (282 - arg0->unkC) * 2300 / 12;
    } else {
        level = 2300;
    }
    func_800C6DB4(level, 0);
    time = arg0->unkC - 1;
    if (time < 61) {
        if (time == 0) {
            effectPoseInit(&D_801A7A70, arg0->unk58C, 0x370);
        }
        func_800C6DEC(D_801C14E8, &aura.unk0);
        aura.unkC = -0x80;
        aura.unk8 = D_801A73D0;
        aura.unkE = time * 32;
        aura.unk0.vy = 0;
        aura.unk10 = 0;
        aura.unk14 = D_801C154C->unkF918;
        effectPoseWalk(arg0->unk58C, func_801A3164, (EffectDrawRequest *)&aura);
    }
    time = arg0->unkC - 62;
    if (time < 14) {
        if (time == 0) {
            effectPoseInit(&D_801BB424, arg0->unk188, 0xB0);
        }
        D_801C14E8->pos.vz -= 0x100;
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = D_801C14E8->pos.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = D_801C14E8->pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = -0x80;
        req.unk20 = D_801A73D8;
        req.unk26 = time * 32;
        req.unk28 = 0;
        req.unk2C = D_801C154C->unkF918;
        effectPoseWalk(arg0->unk188, func_801A2CE0, (EffectDrawRequest *)&req);
        if (time % 6 == 2) {
            func_801A45BC(20, ONE, ONE);
        } else if (time % 6 == 5) {
            func_801A45BC(19, ONE, ONE);
        }
    }
    time = arg0->unkC - 76;
    if (time < 40) {
        if (time == 0) {
            D_801C14EC.unk4 = 0;
            D_801C14EC.unk0 = NULL;
            effectPoseInit(&D_801B3578, arg0->unk188, 0x188);
            D_801C14E8->pos.vz = arg0->unk180.vz + 0x1800;
            D_801C14E8->mtx.t[2] = D_801C14E8->pos.vz;
        }
        if (time < 10) {
            D_801C14E8->pos.vz -= 0x4CC;
        } else {
            D_801C14E8->flags |= BATTLE_SLOT_FLAG_UNK08;
        }
        if (time >= 20) {
            s32 i;

            for (i = 0; i < D_801C14E4->anims->unk010; i++) {
                func_801A5544_entry *entry = &arg0->unk40[i];
                BattleEffectSlot *slot = entry->unk0;
                s32 turn = (slot->pos.vx - D_801C14E8->pos.vx) >> 2;

                if (turn > -0x400 && turn < 0x400) {
                    s16 facing;

                    if (turn > 0) {
                        facing = slot->facing - 0x400;
                    } else {
                        facing = slot->facing + 0x400;
                    }
                    slot->facing = facing + turn;
                }
            }
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = D_801C14E8->pos.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = D_801C14E8->pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = -0x80;
        req.unk20 = D_801A73D8;
        req.unk26 = time * 64;
        req.unk28 = 0;
        req.unk2C = D_801C154C->unkF918;
        effectPoseWalk(arg0->unk188, func_801A2CE0, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 116;
    if (time < 48) {
        if (time == 0) {
            s32 i;
            s32 j;

            for (j = 0; j < 4; j++) {
                D_800EF738[j].unk001_1 = 0;
            }
            if (g_battleConfig.battleSceneId == 0x3F) {
                func_801A0058();
            }
            for (i = 0; i < D_801C14E4->anims->unk010; i++) {
                func_801A5544_entry *entry = &arg0->unk40[i];
                BattleEffectSlot *slot = entry->unk0;

                slot->flags |= BATTLE_SLOT_FLAG_UNK04;
                *(SVECTOR *)&slot->unkC = entry->unkC;
            }
            effectPoseInit(&D_801B4FA8, arg0->unk188, 0x94);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = 0;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = 0xAF0;
        req.unk20 = D_801A73DC;
        req.unk24 = 0;
        req.unk2C = D_801C154C->unkF918;
        req.unk26 = (time << 12) / 48 + 0x4D;
        if (time >= 45) {
            req.unk28 = ((time - 44) << 10) + 0x200;
        } else {
            req.unk28 = 0;
        }
        effectPoseWalk(arg0->unk188, func_801A2CE0, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 164;
    if (time < 18) {
        if (time == 0) {
            if (g_battleConfig.battleSceneId == 0x3F) {
                func_801A0058();
            }
            effectPoseInit(&D_801BC20C, arg0->unk188, 0x154);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = D_801C14E8->pos.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unk180.vz + 24000;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801A73E4;
        req.unk24 = 0;
        req.unk28 = 0;
        req.unk2C = D_801C154C->unkF918;
        effectPoseWalk(arg0->unk188, func_801A2CE0, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 182;
    if (time < 40) {
        req.unk24 = 0;
        if (time == 0 && g_battleConfig.battleSceneId == 0x3F) {
            func_801A0098();
        }
        if (time < 8) {
            req.unk28 = ONE - (time << 9);
        } else if (time >= 23) {
            req.unk28 = (time - 22) << 9;
        } else {
            req.unk28 = 0;
        }
        if (time == 0) {
            D_801C14E8->pos.vz = arg0->unk180.vz + 23200;
            effectPoseInit(&D_801B9A04, arg0->unk188, 0xBC);
            effectPoseInit(&D_801B0694, arg0->unk310, 0x27C);
            func_800B2A00(&D_801C14EC, D_801C154C->unk1400, sizeof(func_801A4518_arg0), 36);
        }
        if (time < 30) {
            func_801A4E84(D_801C14E8);
            D_801C14E8->flags |= BATTLE_SLOT_FLAG_UNK04;
            req.unk24 = -0x800;
        } else if (time == 30) {
            D_801C14E8->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
        if (time < 20) {
            D_801C14E8->pos.vz -= 800;
        } else if (time < 25) {
            D_801C14E8->pos.vz -= 1600;
        } else if (time < 29) {
            s32 step = time - 25;

            if (time == 25) {
                D_801C14E8->pos.vz -= 0x400;
            }
            step = 0xE00 - (step << 12) / 4;
            D_801C14E8->pos.vz -= step * 600 >> 12;
        }
        if (time == 26) {
            s32 i;

            for (i = 0; i < D_801C14E4->anims->unk010; i++) {
                BattleEffectSlot *slot = &D_800EF2D0[D_801C14E4->anims->parts[i].half[0].unk0];
                func_801A4518_arg0 *burst = func_800B2A84(&D_801C14EC, func_801A4518);

                if (burst == NULL) {
                    break;
                }
                func_800C6DEC(slot, &burst->unkC);
                burst->unkC.pad = (slot->unk026 / 2 + 0x400) * 2;
                burst->unk14 = 0x800;
                effectPoseInit(&D_801AF3D0, burst->unk18, 0x160);
            }
        }
        if (time < 25) {
            s32 i;

            // The match needs the count to go down.
            for (i = 4; i != 0; i--) {
                func_801A4678_ret *rock = func_801A4678(arg0);

                if (rock == NULL) {
                    break;
                }
                rock->unk0 = D_801C14E8->pos.vx;
                rock->unk2 = 0;
                rock->unk4 = D_801C14E8->pos.vz + 0x400;
                rock->unk6 = 15;
                rock->unk8 = (rand() & 0x3F) + 63;
                if (i & 1) {
                    rock->unk8 = -rock->unk8;
                }
                rock->unkA = -(rand() & 0x3F) - 80;
                rock->unkC = (rand() & 0x3F) + 63;
                rock->unkE = (rand() & 0xFFF) + 0x400;
            }
        }
        if (time == 10) {
            D_801C14E8->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
        if (time < 29) {
            func_801A4518_arg0 *burst = func_800B2A84(&D_801C14EC, func_801A4518);

            if (burst != NULL) {
                burst->unkC.vx = D_801C14E8->pos.vx;
                if (time & 1) {
                    burst->unkC.vx += 200;
                } else {
                    burst->unkC.vx -= 200;
                }
                burst->unkC.vy = 0;
                burst->unkC.vz = D_801C14E8->pos.vz + 0x400;
                burst->unkC.pad = 0x2000;
                burst->unk14 = 0;
                effectPoseInit(&D_801AEE90, burst->unk18, 0x40);
            }
        }
        if (time == 10) {
            s32 i;

            for (i = 0; i < 4; i++) {
                D_800EF738[i].unk001_1 = 1;
            }
        }
        if (time - 10 < 17) {
            func_800C6DB4(ONE - ((s32)((time - 10) << 8) * 1796 >> 12), 0);
        }
        if (req.unk28 < ONE) {
            effectMatrixSetRotY(0, &req.unk0);
            req.unk0.t[0] = D_801C14E8->pos.vx;
            req.unk0.t[1] = 0;
            req.unk0.t[2] = D_801C14E8->pos.vz;
            CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
            req.unk20 = D_801A73E8;
            req.unk26 = time * 32;
            req.unk2C = D_801C154C->unkF918;
            effectPoseWalk(arg0->unk188, func_801A2CE0, (EffectDrawRequest *)&req);
            if (time >= 10) {
                func_800B3960(D_801C14E8, 22, 0, &pos);
                effectMatrixSetRotY(0, &req.unk0);
                req.unk0.t[0] = pos.vx;
                req.unk0.t[1] = pos.vy;
                req.unk0.t[2] = pos.vz;
                CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
                req.unk20 = D_801A73E4;
                effectPoseWalk(arg0->unk310, func_801A2CE0, (EffectDrawRequest *)&req);
            }
        }
    }
    time = arg0->unkC - 222;
    if (time < 32) {
        if (time == 0) {
            effectPoseInit(&D_801BD6D4, arg0->unk58C, 0x154);
        }
        effectMatrixSetRotY(0x800, &req.unk0);
        req.unk0.t[0] = arg0->unk180.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unk180.vz + 0x400;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = -0x80;
        req.unk20 = D_801A73EC;
        req.unk26 = time * 32;
        req.unk28 = 0;
        req.unk2C = D_801C154C->unkF918;
        effectPoseWalk(arg0->unk58C, func_801A2CE0, (EffectDrawRequest *)&req);
    } else if (time == 32) {
        D_801C14E8->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
    time = arg0->unkC - 222;
    if (time < 40) {
        s32 angle = (time << 12) / 40;
        s32 height;
        s32 lift;
        s32 i;
        if (angle < 0xC00) {
            height = -SquareRoot12(rsin(angle >> 1));
        } else {
            lift = (ONE - angle) * 3444 / 1024;
            height = -lift;
        }
        lift = height * 2;
        pos.vx = pos.vz = 0;
        if (time == 0) {
            effectPoseInit(&D_801BD6D4, arg0->unk58C, 0x154);
            for (i = 0; i < D_801C14E4->anims->unk010; i++) {
                func_801A5544_entry *entry = &arg0->unk40[i];

                func_801A51D0(entry->unk0, entry->unk1C);
                entry->unk0->flags |= BATTLE_SLOT_FLAG_UNK08;
            }
        }
        for (i = 0; i < D_801C14E4->anims->unk010; i++) {
            func_801A5544_entry *entry = &arg0->unk40[i];

            entry->unk0->pos.vy = entry->unk4.vy + lift - entry->unk1C[0] * angle / ONE;
            pos.vy = (entry->unk1C[0] + entry->unk1C[1]) >> 1;
            func_801A4FE8(entry->unk0, &entry->unk14, &pos);
            if (i & 1) {
                entry->unk14.vx += 204;
            } else {
                entry->unk14.vx -= 204;
            }
            entry->unk0->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    } else {
        s32 i;

        if (time < 59) {
            for (i = 0; i < D_801C14E4->anims->unk010; i++) {
                func_801A5544_entry *entry = &arg0->unk40[i];

                entry->unk0->pos.vy = entry->unk4.vy;
                func_801A51D0(entry->unk0, entry->unk1C);
                entry->unk0->pos.vy = entry->unk4.vy - entry->unk1C[0];
                func_801A4FE8(entry->unk0, &D_801C1534, &D_801C1534);
                entry->unk0->flags |= BATTLE_SLOT_FLAG_UNK04;
            }
        }
        if (time == 40) {
            for (i = 0; i < D_801C14E4->anims->unk010; i++) {
                func_801A5544_entry *entry = &arg0->unk40[i];

                entry->unk0->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            }
            func_801A41E8(0x168, D_801C154C->unk7118, 1);
            func_801A41E8(0x169, D_801C154C->unk7118, 1);
            func_801A41E8(0x16A, D_801C154C->unk7118, 0);
        }
    }
    D_801C14E8->mtx.t[0] = D_801C14E8->pos.vx;
    D_801C14E8->mtx.t[1] = D_801C14E8->pos.vy;
    D_801C14E8->mtx.t[2] = D_801C14E8->pos.vz;
    time = arg0->unkC - 24;
    if (time < 92) {
        if (time == 0) {
            effectPoseInit(&D_801AD2D8, arg0->unk310, 0x1B4);
        }
        func_800B3960(D_801C14E8, 22, 0, &trail.unk0);
        trail.unkC = -0x80;
        trail.unk8 = D_801A73E4;
        trail.unk10 = 0;
        trail.unk14 = D_801C154C->unkF918;
        effectPoseWalk(arg0->unk310, func_801A3164, (EffectDrawRequest *)&trail);
    }
    func_801A4A0C(arg0);
    func_801A4D9C(arg0);
    if (arg0->unkC == 5) {
        func_800C4764(D_801A73F0, 0, 128);
    } else if (arg0->unkC == 162) {
        func_800C4764(D_801A7648, 0, 128);
    } else if (arg0->unkC == 264) {
        func_800C00D8(D_801C14E4->anims->parts, D_801C14E4->anims->unk010);
    }
    if (arg0->unkC == 163) {
        s32 shift = -arg0->unk180.vz;
        s32 i;

        arg0->unk180.vx = 0;
        for (i = 0; i < D_801C14E4->anims->unk010; i++) {
            func_801A5544_entry *entry = &arg0->unk40[i];
            BattleEffectSlot *slot = entry->unk0;

            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->pos.vz += shift;
        }
    }
    if (arg0->unkC == 0) {
        func_800BD594();
        D_800FA500 = 288;
        D_800F02A0 = 0;
    }
    time = arg0->unkC;
    if (time < 24) {
        s32 weight = (time << 12) / 23;

        D_800F02A0 = (weight - ONE) / 14;
        cameraA.unk0.unk0 = D_801C153C.vx - 118;
        cameraA.unk0.unk2 = -591;
        cameraA.unk0.unk4 = D_801C153C.vz - 768;
        cameraA.unk6.unk0 = D_801C153C.vx + 397;
        cameraA.unk6.unk2 = -572;
        cameraA.unk6.unk4 = D_801C153C.vz - 5144;
        cameraB.unk0.unk0 = D_801C153C.vx - 137;
        cameraB.unk0.unk2 = -794;
        cameraB.unk0.unk4 = D_801C153C.vz - 136;
        cameraB.unk6.unk0 = D_801C153C.vx - 121;
        cameraB.unk6.unk2 = -767;
        cameraB.unk6.unk4 = D_801C153C.vz - 755;
        func_801A544C(&cameraA, &cameraB, weight);
    }
    time = arg0->unkC - 61;
    if (time < 14) {
        s32 zoom = (time << 12) / 14;

        if (time == 0) {
            D_800F02A0 = 0;
            D_800E3D78.vx = D_801C153C.vx - 118;
            D_800E3D78.vy = -848;
            D_800E3D78.vz = D_801C153C.vz - 792;
            D_800E3D70.vx = D_801C153C.vx - 148;
            D_800E3D70.vy = -1027;
            D_800E3D70.vz = D_801C153C.vz + 1287;
        }
        D_800F02A0 = zoom * 1365 / ONE;
    }
    if (arg0->unkC == 75) {
        D_800F02A0 = 0;
        D_800E3D78.vx = D_801C1544.vx - 47;
        D_800E3D78.vy = -455;
        D_800E3D78.vz = D_801C1544.vz - 694;
        D_800E3D70.vx = D_801C1544.vx + 2899;
        D_800E3D70.vy = -2850;
        D_800E3D70.vz = D_801C1544.vz + 939;
    }
    if (arg0->unkC == 163) {
        D_800F02A0 = 0x200;
        D_800E3D78.vx = D_801C1544.vx - 261;
        D_800E3D78.vy = -1707;
        D_800E3D78.vz = D_801C1544.vz + 1436;
        D_800E3D70.vx = D_801C1544.vx + 30;
        D_800E3D70.vy = -543;
        D_800E3D70.vz = D_801C1544.vz - 4709;
    }
    time = arg0->unkC - 221;
    if (time < 4) {
        s32 weight;

        D_800F02A0 -= 0x80;
        weight = (time << 12) / 3;
        cameraC.unk0.unk0 = D_801C1544.vx - 261;
        cameraC.unk0.unk2 = -1707;
        cameraC.unk0.unk4 = D_801C1544.vz + 1436;
        cameraC.unk6.unk0 = D_801C1544.vx + 30;
        cameraC.unk6.unk2 = -543;
        cameraC.unk6.unk4 = D_801C1544.vz - 4709;
        cameraD.unk0.unk0 = D_801C1544.vx + 206;
        cameraD.unk0.unk2 = -1002;
        cameraD.unk0.unk4 = D_801C1544.vz - 3145;
        cameraD.unk6.unk0 = D_801C1544.vx + 859;
        cameraD.unk6.unk2 = 60;
        cameraD.unk6.unk4 = D_801C1544.vz - 5589;
        func_801A544C(&cameraC, &cameraD, weight);
    }
    arg0->unkC++;
    if (arg0->unkC >= 282) {
        s32 i;

        for (i = 0; i < D_801C14E4->anims->unk010; i++) {
            func_801A5544_entry *entry = &D_801C154C->unk0.unk40[i];

            entry->unk0->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
        }
        D_800EF2D0[0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[1].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[2].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        func_800C6DB4(0, 0);
        return 2;
    }
    return; // the match needs the bare return: the original sets no return value here
}

#ifdef NON_MATCHING
s32 func_801A6BA4(s32 arg0, s32 arg1, s32 arg2) {
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    BattleEffectSlot *slot;
    s32 count;
    s32 left;
    s32 right;
    s32 low;
    s32 high;
    s32 i;

    arg1 >>= 1;
again:
    count = D_801C14E4->anims->unk010;
    low = arg0 - arg1;
    high = arg0 + arg1;
    for (i = 0; i < count; i++) {
        slot = &D_800EF2D0[D_801C14E4->anims->parts[i].half[0].unk0];
        if (arg2 >= slot->unk03C) {
            continue;
        }
        left = slot->pos.vx + (slot->unk034 >> 1);
        right = slot->pos.vx + (slot->unk03A >> 1);
        if (low < left) {
            if (left >= high) {
                continue;
            }
        } else if (low >= right) {
            continue;
        }
        arg0 += 128;
        goto again;
    }
    return arg0;
}
#else
INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_40E4", func_801A6BA4);
#endif

s32 func_801A6C78(func_801A6C78_arg0 *arg0) {
    func_801A6C78_bounds bounds;
    SVECTOR pos;
    func_801A5544_arg0 *task;
    func_801A5544_entry *entry;
    s32 tasks;
    s32 count;
    s32 i;

    if (arg0->unkF != 0) {
        D_801C152C = D_801C154C->unk10518;
        D_801C1530 = D_801C154C->unk22518;
        arg0->unkF = 0;
    } else {
        D_801C152C = D_801C154C->unk22518;
        D_801C1530 = D_801C154C->unk34518;
        arg0->unkF = 1;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkE == 0) {
            arg0->unkE = 1;
            func_800B2A00(&D_801C14FC, D_801C154C, sizeof(func_801A5544_arg0), 1);
            func_800B2A00(&D_801C14EC, D_801C154C->unk1400, sizeof(func_801A4518_arg0), 36);
        }
        task = func_800B2A84(&D_801C14FC, func_801A5544);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A5544_arg0) - sizeof(func_800B2A84_Node)) / 4);
            bounds.unk0 = bounds.unk4 = 0x7FFF;
            bounds.unk6 = bounds.unkA = -0x7FFF;
            count = D_801C14E4->anims->unk010;
            for (i = 0; i < count; i++) {
                entry = &task->unk40[i];
                entry->unk0 = &D_800EF2D0[D_801C14E4->anims->parts[i].half[0].unk0];
                entry->unk4 = entry->unk0->pos;
                entry->unkC = *(SVECTOR *)&entry->unk0->unkC;
                entry->unk14 = D_801C1534;
                func_800C6DEC(entry->unk0, &pos);
                if (pos.vx < bounds.unk0) {
                    bounds.unk0 = pos.vx;
                }
                if (pos.vx > bounds.unk6) {
                    bounds.unk6 = pos.vx;
                }
                if (pos.vz < bounds.unk4) {
                    bounds.unk4 = pos.vz;
                }
                if (pos.vz > bounds.unkA) {
                    bounds.unkA = pos.vz;
                }
            }
            task->unk180.vx = (bounds.unk0 + bounds.unk6) / 2;
            task->unk180.vy = 0;
            task->unk180.vz = bounds.unkA;
            task->unk180.vx = func_801A6BA4(task->unk180.vx, D_801C14E8->unk026, D_801C14E8->unk092);
            task->unk30 = D_801C14E8->pos;
            task->unk38 = *(SVECTOR *)&D_801C14E8->unkC;
            D_801C14E8->pos.vx = task->unk180.vx;
            D_801C14E8->pos.vz = task->unk180.vz + 0x1000;
            D_801C14E8->facing = 0;
            D_801C153C = D_801C14E8->pos;
            D_801C1544 = task->unk180;
            func_801A4650(task);
            func_800B3B54(D_801C14E8, &task->unk10, &D_801BFB74);
            func_800C2AB0(D_801C14E8, 1);
            func_801A40E4((D_801C156C_Struct *)D_801C154C->unk70D0);
            D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
            D_801C14E8->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    }
    tasks = func_800B2B68(&D_801C14FC);
    func_800B2B68(&D_801C14EC);
    if (arg0->unkE != 0) {
        func_801A4220();
    }
    if (arg0->unkE != 0 && tasks == 0) {
        if (func_801A4350(2) != 0) {
            s32 i;

            for (i = 0; i < D_801C14E4->anims->unk010; i++) {
                func_801A5544_entry *saved = &D_801C154C->unk0.unk40[i];
                BattleEffectSlot *slot = saved->unk0;

                slot->pos = saved->unk4;
                *(SVECTOR *)&slot->unkC = saved->unkC;
            }
            func_800C2AB0(D_801C14E8, 2);
            D_801C14E8->pos = D_801C154C->unk0.unk30;
            *(SVECTOR *)&D_801C14E8->unkC = D_801C154C->unk0.unk38;
            D_801C14E8->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            D_800FA500 = D_800F02EA;
            D_800E3D70 = D_800E3D80;
            D_800E3D78 = D_800E3D88;
            return 2;
        }
        return 0;
    }
    if (arg0->unkC++ > 0x100) {
        arg0->unkC = 0x100;
    }
    return 0;
}

func_800B2A84_List *func_801A72C0(EffectAnimSet *arg0) {
    func_801A6C78_arg0 *task;

    func_800BB084(&D_801C5570);
    D_801C154C = &D_801C5570;
    func_801A0020();
    D_801C14E4 = arg0;
    D_801C14E8 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801C150C, &D_801C151C, sizeof(D_801C151C), 1);
    task = func_800B2A84(&D_801C150C, func_801A6C78);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    return &D_801C150C;
}
