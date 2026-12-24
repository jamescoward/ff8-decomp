/**
 * @file effect_338_2FF8.c
 * @brief Friendship (MoombaMoomba)
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object12.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "effect/effect_338_20E0.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A459C.h"
#include "psxsdk/libgpu.h"
#include "effect/lib/rot.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A0020.h"
#include "peripherals/vibration.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "effect/effect_338_2FF8.h"
#include "battle/bc_object1.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_801A4D6C_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4F90_arg0;

// A model file: byte offsets of the four tables an EffectMesh points at.
typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801A2FF8_arg2;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A3104_work;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ EffectPrimBuild unk20;
} func_801A368C_work;

typedef struct {
    /** 0x00 */ BattleSpriteAnim *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ u8 pad17;
} D_801B0188_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s8 unk18;
    /** 0x19 */ s8 unk19;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ s8 unk1B;
    /** 0x1C */ s8 unk1C;
    /** 0x1D */ s8 unk1D;
    /** 0x1E */ s8 unk1E;
    /** 0x1F */ s8 unk1F;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 pad22[0x2];
} func_801A4188_arg0;

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ MATRIX unk58;
    /** 0x78 */ MATRIX unk78;
} func_801A4188_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[97];
} func_801A4344_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 unk14[2];
    /** 0x18 */ BattleEffectSlot *unk18;
    /** 0x1C */ u8 pad1C[0x8];
    /** 0x24 */ BattleEffectSlot unk24;
    /** 0xC0 */ EffectMesh unkC0;
} func_801A45CC_arg0;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801B0240_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801B0240_Struct_Unk8 unk8[8];
} D_801B0240_Struct;

typedef struct {
    /** 0x0000 */ D_801B0188_Struct unk0[64];
    /** 0x0600 */ func_801A4188_arg0 unk600[64];
    /** 0x0F00 */ func_801A4344_arg0 unkF00[8];
    /** 0x1BC0 */ func_801A45CC_arg0 unk1BC0;
    /** 0x1C90 */ SVECTOR unk1C90[2048];
    /** 0x5C90 */ D_801B0240_Struct unk5C90;
    /** 0x5CD8 */ u8 unk5CD8[3][0x10000];
} D_801B0244_Struct;

extern func_801A2FF8_arg2 D_801A5448;
extern u8 D_801AA218[];
extern u8 D_801AA9E0[];
extern u8 D_801AABF0[];
extern BattleSpriteAnim D_801AAD20;
extern BattleSpriteAnim D_801AAE30;
extern BattleSpriteAnim D_801AAF88;
extern s32 D_801AB164[];
extern s32 D_801AC80C[];
extern EffectPoseModel D_801AC984;
extern EffectPoseModel D_801ADD30;
extern EffectPoseModel D_801AF0DC;
extern s32 D_801B0178;
extern EffectAnimSet *D_801B017C;
extern BattleEffectSlot *D_801B0180;
extern BattleEffectSlot *D_801B0184;
extern D_801B0188_Struct *D_801B0188;
extern func_800B2A84_List D_801B018C;
extern func_800B2A84_List D_801B019C;
extern func_800B2A84_List D_801B01AC;
extern func_800B2A84_List D_801B01BC;
extern func_801A4F90_arg0 D_801B01CC;
extern s32 D_801B01E4;
extern s32 D_801B01E8;
extern SVECTOR D_801B01EC;
extern SVECTOR D_801B01F4;
extern SVECTOR D_801B01FC;
extern SVECTOR D_801B0204;
extern SVECTOR D_801B020C;
extern SVECTOR D_801B0214;
extern SVECTOR D_801B021C;
extern SVECTOR D_801B0224;
extern SVECTOR D_801B022C;
extern SVECTOR D_801B0234;
extern D_801B0244_Struct *D_801B023C;
extern D_801B0240_Struct *D_801B0240;
extern D_801B0244_Struct D_801B0244;
extern u8 D_801B4464[];
extern u8 D_801D5484[];

void func_801A3234(s32 arg0);
void func_801A333C(void);
void func_801A2FF8(BattleEffectSlot *arg0, EffectMesh *arg1, func_801A2FF8_arg2 *arg2);
void func_801A3074(BattleEffectSlot *arg0, s16 arg1);
void func_801A30A4(BattleEffectSlot *arg0);
void *func_801A3104(BattleEffectSlot *arg0, func_800BB368_out *arg1, void *arg2, s32 arg3);
static s32 func_801A3470(s32 arg0);
void func_801A3598(SVECTOR *arg0, SVECTOR *arg1);
void func_801A368C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5);
void func_801A3780(void);
void *func_801A37B0(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A3C28(void);
D_801B0188_Struct *func_801A3E00(void);
void func_801A3E80(void);
void func_801A3F30(SVECTOR *arg0);
void func_801A40DC(s16 arg0, s16 arg1, MATRIX *arg2);
s32 func_801A4188(func_801A4188_arg0 *arg0);
s32 func_801A4344(func_801A4344_arg0 *arg0);
void func_801A43D4(SVECTOR *arg0, EffectPoseModel *arg1, s32 arg2);
void func_801A4480(SVECTOR *arg0);
s32 func_801A45CC(func_801A45CC_arg0 *arg0);
void func_801A4D6C(BattleEffectSlot *arg0, s16 *arg1);
s32 func_801A4F90(func_801A4F90_arg0 *arg0);

#define FUNC_801A37B0_GTE_FLAGS 0x60000

void func_801A2FF8(BattleEffectSlot *arg0, EffectMesh *arg1, func_801A2FF8_arg2 *arg2) {
    arg0->flags = 2;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.unk008 = arg1;
    arg0->unk060.mesh = arg1;
    *((u8 *)&arg0->unk060.unk00C + 1) = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

void func_801A3074(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

void func_801A30A4(BattleEffectSlot *arg0) {
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment_unk00C *state = &arg0->unk060.unk00C;

    if (func_800BCA3C(attach, state) == 1) {
        func_800BCF6C(attach, state, arg0->unk060.unk00C.unk0.b);
    }
}

void *func_801A3104(BattleEffectSlot *arg0, func_800BB368_out *arg1, void *arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_801A3104_work *work = func_800B3698(sizeof(func_801A3104_work));

    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk04 = arg1;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    // The match needs the store through a cast; assigning unk1C.word moves it.
    *(s32 *)&work->unk20.unk1C = arg0->unk028.word;
    *(u32 *)&work->unk20.unk28 = 0; // the original clears all four bytes at once
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;

    arg2 = (void *)func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, (s32)arg2);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A3104_work));
    return arg2;
}

void func_801A31FC(D_801B0240_Struct *arg0) {
    D_801B0240 = arg0;
    arg0->unk0 = 0;
    D_801B0240->unk1 = 0;
    D_801B0240->unk3 = D_801B0240->unk4 = 0;
    D_801B0240->unk2 = 1;
}

void func_801A3234(s32 arg0) {
    D_801B0240_Struct_Unk8 *entry = &D_801B0240->unk8[D_801B0240->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B0240->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B0240->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B0240->unk2);
        D_801B0240->unk1 = entry->unk0 - 3;
    } else {
        D_801B0240->unk1 = 0;
    }
    D_801B0240->unk4++;
    D_801B0240->unk0 = 0;
}

void func_801A3304(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B0240_Struct *list = D_801B0240;
    D_801B0240_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A333C(void) {
    D_801B0240_Struct_Unk8 *entry;

    if (D_801B0240->unk0 != 0) {
        return;
    }
    if (D_801B0240->unk4 < D_801B0240->unk3) {
        entry = &D_801B0240->unk8[D_801B0240->unk4];
        if (D_801B0240->unk1 != 0) {
            D_801B0240->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A3234);
            D_801B0240->unk0 = 1;
        }
    } else if (D_801B0240->unk1 != 0) {
        D_801B0240->unk1--;
    }
}

s32 func_801A33E8(void) {
    if (D_801B0240->unk3 != D_801B0240->unk4 || D_801B0240->unk0 != 0 || D_801B0240->unk2 == 0 || D_801B0240->unk1 != 0) {
        func_801A333C();
        return 1;
    }
    D_801B0240->unk3 = D_801B0240->unk4 = 0;
    D_801B0240->unk2 = 1;
    return 0;
}

static s32 func_801A3470(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B0240->unk4 && D_801B0240->unk2 != 0 && D_801B0240->unk1 == 0) || arg0 + 1 < D_801B0240->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A333C();
    }
    return ready;
}

static s32 func_801A3504(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B0240->unk4 && D_801B0240->unk2 != 0 && D_801B0240->unk1 == 0) || arg0 + 1 < D_801B0240->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A333C();
    }
    return ready;
}

void func_801A3598(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801B023C->unk1BC0.unk24.unk060.mesh->skeleton->joints;

    func_800BC420(&D_801B023C->unk1BC0.unk24.unk060);
    CompMatrix(&D_801B023C->unk1BC0.unk24.mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

void func_801A368C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5) {
    func_801A368C_work *work;

    work = func_800B3698(sizeof(func_801A368C_work));
    effectMatrixSetRotX(arg3, &work->unk0);
    work->unk0.t[0] = arg0;
    work->unk0.t[1] = arg1;
    work->unk0.t[2] = arg2;
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    SetRotMatrix(&work->unk0);
    SetTransMatrix(&work->unk0);
    work->unk20.flags = 0xF0;
    work->unk20.unk018 = -0x80;
    *(u32 *)&work->unk20.color = 0;
    work->unk20.stream = arg5;
    work->unk20.depth = arg4;
    D_801B01E0 = func_801A1C88(&work->unk20, D_800FA5E8->ot, 2, D_801B01E0);
    func_800B36B8(sizeof(func_801A368C_work));
}

void func_801A3780(void) {
    D_801B0188_Struct *point = D_801B023C->unk0;
    s32 i = 64;

    do {
        point->unk4.pad = 0;
        i--;
        point++;
    } while (i != 0);
    D_801B0188 = D_801B023C->unk0;
}

void *func_801A37B0(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        if (!(arg0->gteFlag & FUNC_801A37B0_GTE_FLAGS)) {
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

void func_801A3C28(void) {
    BattleSpritePrim *prim;
    D_801B0188_Struct *point;
    BattleSpriteAnim *anim;
    s32 *words;
    u16 *offsets;
    s32 count;
    s32 frame;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    i = 64;
    point = D_801B023C->unk0;
    prim->corners[0].vz = prim->corners[1].vz = prim->corners[2].vz = prim->corners[3].vz = 0;
    do {
        if (point->unk4.pad != 0) {
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldv0(&point->unk4);
            gte_rt();
            gte_stlvnl(prim->mtx.t);
            words = (s32 *)&prim->mtx;
            j = 5;
            do {
                *words = 0;
                j--;
                words++;
            } while (j != 0);
            prim->mtx.m[0][0] = prim->mtx.m[1][1] = prim->mtx.m[2][2] = 0x800;
            anim = point->unk0;
            prim->anim = anim;
            offsets = anim->offsets;
            count = (s16)anim->frameCount;
            frame = (point->unk4.pad - 1) % count;
            frame++;
            count -= frame;
            anim = (BattleSpriteAnim *)((u8 *)anim + (s16)offsets[count]);
            prim->sprites = (BattleSprite *)anim;
            prim->spriteCount = *(s32 *)anim;
            if (prim->spriteCount < 0) {
                prim->spriteCount &= ~BATTLE_SPRITE_COUNT_FLAG;
                prim->flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
            }
            prim->sprites = (BattleSprite *)((s32 *)prim->sprites + 1);
            D_801B01E0 = func_801A37B0(prim, D_800FA5E8->ot, 2, D_801B01E0);
        }
        point++;
        i--;
    } while (i != 0);
    func_800B36B8(sizeof(BattleSpritePrim));
}

D_801B0188_Struct *func_801A3E00(void) {
    D_801B0188_Struct *point = D_801B0188;
    s32 i;

    if (point->unk4.pad == 0) {
found:
        if (point >= &D_801B023C->unk0[63]) {
            D_801B0188 = D_801B023C->unk0;
        } else {
            D_801B0188 = point + 1;
        }
        return point;
    }
    point = D_801B023C->unk0;
    i = 64;
    do {
        i--;
        if (point->unk4.pad == 0) {
            goto found;
        }
        point++;
    } while (i != 0);
    return NULL;
}

void func_801A3E80(void) {
    D_801B0188_Struct *point = D_801B023C->unk0;
    s32 i = 64;

    do {
        if (point->unk4.pad != 0) {
            point->unk4.pad--;
            point->unk4.vx += point->unkC;
            point->unk4.vy += point->unkE;
            point->unk4.vz += point->unk10;
            point->unkC += point->unk14 << 2;
            point->unkE += point->unk15 << 2;
            point->unk4.vz += point->unk16 << 2;
        }
        i--;
        point++;
    } while (i != 0);
}

void func_801A3F30(SVECTOR *arg0) {
    SVECTOR pos;
    D_801B0188_Struct *point;
    s32 speed;
    s32 i;
    s32 value;

    func_801A3598(arg0, &pos);
    point = func_801A3E00();
    if (point == NULL) {
        return;
    }
    value = *(s32 *)&pos;
    *(s32 *)&point->unk4 = value;
    value = (u16)pos.vz;
    point->unk4.pad = 7;
    point->unk12 = 3000;
    point->unk10 = 0;
    *(s32 *)&point->unkC = 0;
    *(s32 *)&point->unk14 = 0;
    point->unk0 = &D_801AAF88;
    point->unk4.vz = value -= 500;
    i = 7;
    do {
        point = func_801A3E00();
        if (point == NULL) {
            return;
        }
        *(s32 *)&point->unk4 = *(s32 *)&pos;
        value = (u16)pos.vz;
        point->unk4.pad = 10;
        point->unk4.vz = value -= 500;
        point->unkC = (rand() & 0x7F) + 0x80;
        speed = (rand() & 0x7F) - 0x40;
        point->unkE = speed;
        point->unk4.vy += speed * 2;
        if (rand() & 1) {
            point->unkC = -point->unkC;
        }
        point->unk16 = 0;
        point->unk10 = 0;
        point->unk12 = 0xC00;
        point->unk14 = -(s16)(point->unkC / 10) >> 2;
        point->unk15 = -(s16)(point->unkE / 10) >> 2;
        point->unk0 = &D_801AAD20;
        i--;
    } while (i != 0);
}

void func_801A40DC(s16 arg0, s16 arg1, MATRIX *arg2) {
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

s32 func_801A4188(func_801A4188_arg0 *arg0) {
    func_801A4188_work *work;

    work = func_800B3698(sizeof(func_801A4188_work));
    func_801A40DC(arg0->unk1D << 4, arg0->unk20, &work->unk78);
    effectMatrixSetRotX(arg0->unk1C << 4, &work->unk58);
    MulMatrix(&work->unk58, &work->unk78);
    work->unk58.t[0] = arg0->unkC;
    work->unk58.t[1] = arg0->unkE;
    work->unk58.t[2] = arg0->unk10;
    CompMatrix(&D_800F02C8, &work->unk58, &work->unk58);
    SetRotMatrix(&work->unk58);
    SetTransMatrix(&work->unk58);
    work->unk0.dispatch = D_801AC80C;
    work->unk0.flags = 0;
    D_801B01E0 = (void *)func_800CBC68(&work->unk0, D_800FA5E8->ot, 2, (s32)D_801B01E0);
    func_800B36B8(sizeof(func_801A4188_work));
    if (--arg0->unk1B == 0) {
        return 2;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1D += arg0->unk1F;
    arg0->unkC += arg0->unk12;
    arg0->unkE += arg0->unk14;
    arg0->unk10 += arg0->unk16;
    arg0->unk12 += arg0->unk18;
    arg0->unk14 += arg0->unk19;
    arg0->unk16 += arg0->unk1A;
    return 0;
}

s32 func_801A4344(func_801A4344_arg0 *arg0) {
    func_801A2274_arg2 req;

    effectMatrixSetRotY(arg0->unkC.pad, &req.unk0);
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801B023C->unk1C90;
    return effectPoseWalk(arg0->unk14, func_801A2274, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

void func_801A43D4(SVECTOR *arg0, EffectPoseModel *arg1, s32 arg2) {
    func_801A4344_arg0 *task;

    task = func_800B2A84(&D_801B019C, func_801A4344);
    if (task != NULL) {
        task->unkC.vx = arg0->vx + D_801B01F4.vx;
        task->unkC.vy = arg0->vy + D_801B01EC.vy + arg2;
        task->unkC.vz = arg0->vz + D_801B01F4.vz;
        task->unkC.pad = 0;
        effectPoseInit(arg1, task->unk14, 0x184);
    }
}

void func_801A4480(SVECTOR *arg0) {
    SVECTOR pos;
    func_801A4344_arg0 *ring;
    func_801A4188_arg0 *shard;
    s32 i;

    ring = func_800B2A84(&D_801B019C, func_801A4344);
    if (ring == NULL) {
        return;
    }
    func_801A3598(arg0, &pos);
    ring->unkC.vx = pos.vx;
    ring->unkC.vy = 0;
    ring->unkC.vz = pos.vz;
    ring->unkC.pad = 0;
    effectPoseInit(&D_801AF0DC, ring->unk14, 0xF8);
    i = 8;
    do {
        shard = func_800B2A84(&D_801B018C, func_801A4188);
        if (shard == NULL) {
            return;
        }
        *(s32 *)&shard->unk18 = 0;
        shard->unk19 = 20;
        shard->unk20 = (rand() & 0x7FF) + 0x800;
        shard->unkC = pos.vx;
        shard->unkE = pos.vy;
        shard->unk10 = pos.vz;
        shard->unk1B = (rand() & 3) + 7;
        shard->unk12 = (rand() & 0x7F) - 0x40;
        shard->unk16 = -(rand() & 0x7F) - 0x80;
        shard->unk14 = -(rand() & 0x7F) - 0x80;
        shard->unk1C = rand();
        shard->unk1D = rand();
        shard->unk1E = rand();
        shard->unk1F = rand();
        i--;
    } while (i != 0);
}

#ifdef NON_MATCHING
s32 func_801A45CC(func_801A45CC_arg0 *arg0) {
    func_801A2274_arg2 unused; // the original reserves this stack space
    SVECTOR pos;
    u32 time;
    s32 level;
    s32 count;

    if (arg0->unkC < 8) {
        level = arg0->unkC << 8;
    } else if (arg0->unkC >= 69) {
        level = (76 - arg0->unkC) << 8;
    } else {
        level = 0x800;
    }
    func_800C6DB4(level, 0);
    count = arg0->unkC;
    if (count == 7) {
        func_801A43D4(&D_801B021C, &D_801AC984, arg0->unk14[1]);
        func_800C2AB0(D_801B0184, 4);
    }
    count = arg0->unkC;
    time = count - 8;
    if (time < 48) {
        switch (count) {
        case 15:
            func_801A43D4(&D_801B022C, &D_801AC984, arg0->unk14[1]);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 12:
            func_801A43D4(&D_801B0224, &D_801ADD30, arg0->unk14[1]);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 18:
            func_801A43D4(&D_801B0234, &D_801ADD30, arg0->unk14[1]);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 23:
        case 29:
            func_801A3F30(&D_801B0214);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 26:
        case 32:
            func_801A3F30(&D_801B020C);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 39:
            func_800C2AB0(D_801B0184, 4);
        case 45:
            func_801A4480(&D_801B0204);
            break;
        case 48:
            func_800BFE1C(D_801B017C->anims->parts);
        case 42:
            func_801A4480(&D_801B01FC);
            break;
        }
        if (time - 32 < 11) {
            s32 i;

            // The match needs the count to go down.
            for (i = 2; i != 0; i--) {
                D_801B0188_Struct *point = func_801A3E00();

                if (point == NULL) {
                    return 0;
                }
                point->unk4.pad = 12;
                func_800B3960(D_801B0184, (rand() * D_801B0184->unk060.mesh->skeleton->count) >> 15, 0, &point->unk4);
                *(s32 *)&point->unkC = 0;
                point->unk10 = 0;
                *(s32 *)&point->unk14 = 0;
                point->unk12 = (rand() & 0xFFF) + 0x800;
                point->unk0 = &D_801AAE30;
            }
        }
        if (time - 24 < 5) {
            s32 weight = rsin(0x400 - ((time - 24) << 8));

            LoadAverageShort12(&D_801B01EC, &D_801B01F4, ONE - weight, weight, &pos);
            arg0->unk24.mtx.t[1] = pos.vy;
            arg0->unk24.mtx.t[2] = pos.vz;
        }
    }
    time = arg0->unkC;
    if (time < 8) {
        s32 weight = (time << 10) / 7;
        s32 angle = 0x400 - weight;

        arg0->unk24.mtx.t[1] = D_801B01F4.vy + rsin(angle) * -2000 / ONE;
        arg0->unk24.mtx.t[2] = D_801B01F4.vz + angle * 4000 / 1024;
        weight = ONE - rcos(weight);
        func_801A368C(arg0->unk24.mtx.t[0], arg0->unk24.mtx.t[1], arg0->unk24.mtx.t[2], time << 8,
                      ONE - rcos(weight >> 2), D_801AB164);
    }
    time = arg0->unkC - 56;
    if (time < 4) {
        s32 weight = (time << 10) / 3;
        s32 i = 9;

        // The match needs the count to go down.
        while (--i != -1) {
            D_801B0188_Struct *point = func_801A3E00();
            s32 angle;
            s32 speed;

            if (point == NULL) {
                break;
            }
            angle = rand();
            speed = (rand() & 0x3F) + 0x20;
            point->unkC = rsin(angle) * speed / ONE;
            point->unkE = 0;
            point->unk10 = rcos(angle) * speed / ONE;
            point->unk4.vx = D_801B01EC.vx + point->unkC;
            point->unk4.vy = D_801B01EC.vy;
            point->unk4.vz = D_801B01EC.vz + point->unk10;
            point->unk14 = point->unk15 = point->unk16 = 0;
            point->unk4.pad = 12;
            point->unk12 = (rand() & 0xFFF) + 3000;
            point->unk0 = &D_801AAE30;
        }
        arg0->unk24.mtx.t[1] = D_801B01EC.vy + rsin(weight) * -2000 / ONE;
        arg0->unk24.mtx.t[2] = D_801B01EC.vz + weight * 1000 / 1024;
    }
    time = arg0->unkC - 60;
    if (time < 8) {
        s32 angle = (arg0->unkC - 59) << 7;

        arg0->unk24.mtx.t[1] = D_801B01EC.vy + rsin(angle) * -4000 / ONE - 2000;
        arg0->unk24.mtx.t[2] = D_801B01EC.vz + angle * 4000 / 1024 + 1000;
    }
    time = arg0->unkC - 56;
    if (time < 12) {
        s32 weight = rsin((time << 12) / 12 >> 2);

        weight = ONE - rsin(weight >> 2);
        func_801A368C(arg0->unk24.mtx.t[0], arg0->unk24.mtx.t[1], arg0->unk24.mtx.t[2], time << 8, weight, D_801AB164);
    }
    time = arg0->unkC;
    if (time < 68) {
        func_801A30A4(&arg0->unk24);
        D_801B01E0 = func_801A3104(&arg0->unk24, (func_800BB368_out *)D_801B023C->unk1C90, D_801B01E0, D_801B01E4);
    }
    effectMatrixSetRotY(0, &D_800F1A30);
    D_800F1A30.t[0] = arg0->unk24.mtx.t[0];
    D_800F1A30.t[1] = arg0->unk24.mtx.t[1];
    D_800F1A30.t[2] = arg0->unk24.mtx.t[2];
    func_801A3C28();
    func_801A3E80();
    if (arg0->unkC == 0) {
        func_800C4764(D_801AA9E0, 0, 128);
    }
    if (arg0->unkC == 8) {
        func_801A3074(&arg0->unk24, 1);
    } else if (arg0->unkC == 56) {
        func_801A3074(&arg0->unk24, 2);
    } else if (arg0->unkC == 60) {
        func_801A3074(&arg0->unk24, 3);
    }
    if (arg0->unkC == 72) {
        stopVibration(arg0->unk10);
    }
    arg0->unkC++;
    if (arg0->unkC >= 76) {
        D_801B01E8 = 0;
        func_801A3304(362, D_801B023C->unk5CD8[0], 0);
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A45CC);
#endif

#ifdef NON_MATCHING
void func_801A4D6C(BattleEffectSlot *arg0, s16 *arg1) {
    func_801A4D6C_work *work;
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
    work = func_800B3698(sizeof(func_801A4D6C_work));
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
    func_800B36B8(sizeof(func_801A4D6C_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4D6C);
#endif

s32 func_801A4F90(func_801A4F90_arg0 *arg0) {
    func_801A45CC_arg0 *task;
    s32 running;
    s32 unused[4]; // the original reserves this stack space

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801B01E0 = D_801B023C->unk5CD8[0];
        D_801B01E4 = (s32)D_801B023C->unk5CD8[1];
    } else {
        arg0->unk10 = 1;
        D_801B01E0 = D_801B023C->unk5CD8[1];
        D_801B01E4 = (s32)D_801B023C->unk5CD8[2];
    }
    D_801B01E8 = 0;
    if (arg0->unkC == 2) {
        if (arg0->unkF == 0) {
            func_801A3780();
            arg0->unkF = 1;
            func_800B2A00(&D_801B018C, D_801B023C->unk600, sizeof(D_801B023C->unk600[0]), 64);
            func_800B2A00(&D_801B01AC, &D_801B023C->unk1BC0, sizeof(D_801B023C->unk1BC0), 1);
            func_800B2A00(&D_801B019C, D_801B023C->unkF00, sizeof(D_801B023C->unkF00[0]), 8);
            task = func_800B2A84(&D_801B01AC, func_801A45CC);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A45CC_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk18 = D_801B0180;
            func_801A4D6C(D_801B0184, task->unk14);
            task->unk10 = startVibration(D_801AABF0, 1, 0x80);
            func_801A2FF8(&task->unk24, &task->unkC0, &D_801A5448);
            func_801A3074(&task->unk24, 0);
            effectMatrixSetRotY(0, &task->unk24.mtx);
            D_801B01EC.vx = D_801B0184->pos.vx;
            D_801B01EC.vy = D_801B0184->pos.vy;
            D_801B01EC.vz = D_801B0184->pos.vz + D_801B0184->unk026 / 4 + 0x400;
            D_801B01F4.vx = D_801B0184->pos.vx;
            D_801B01F4.vy = D_801B0184->pos.vy + task->unk14[1];
            D_801B01F4.vz = D_801B0184->pos.vz + D_801B0184->unk026 / 4;
            task->unk24.pos.vx = task->unk24.mtx.t[0] = D_801B01F4.vx;
            task->unk24.pos.vy = task->unk24.mtx.t[1] = 0;
            task->unk24.pos.vz = task->unk24.mtx.t[2] = D_801B01F4.vz;
            func_801A31FC(&D_801B023C->unk5C90);
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801B01AC);
        func_800B2B68(&D_801B019C);
        func_800B2B68(&D_801B018C);
        if (arg0->unkF != 0 && running == 0) {
            func_801A333C();
            return func_801A3470(0) != 0 ? 2 : 0;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A5294(EffectAnimSet *arg0) {
    func_801A4F90_arg0 *task;

    D_801B0178 = rand();
    func_800BB084(&D_801B0244);
    func_800BB084(D_801B4464);
    func_800BB084(D_801D5484);
    D_801B023C = &D_801B0244;
    D_801B017C = arg0;
    D_801B0180 = &D_800EF2D0[arg0->slot];
    D_801B0184 = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    func_800B2A00(&D_801B01BC, &D_801B01CC, sizeof(D_801B01CC), 1);
    task = func_800B2A84(&D_801B01BC, func_801A4F90);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AA218);
    return &D_801B01BC;
}
