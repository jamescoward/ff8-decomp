#include "common.h"
#include "world.h"
#include "world/we_object6.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"

#define gte_ldsz3(r0, r1, r2) __asm__ volatile (          \
    "mtc2 %0, $17;"                                       \
    "mtc2 %1, $18;"                                       \
    "mtc2 %2, $19"                                        \
    : : "r"(r0), "r"(r1), "r"(r2))

#define FUNC_800B1174_ARG1_UNK6_FLAG_1 0x1
#define FUNC_800B1174_ARG1_UNK6_FLAG_100 0x100
#define FUNC_800B1174_REC_UNK3_FLAG_1 0x1

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
} func_800B1174_arg1;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
} func_800B1174_rec;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[2];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ func_800B1174_rec unk8[1];
} func_800B1174_arg0;

POLY_FT3 *func_800B1174(func_800B1174_arg0 *arg0, func_800B1174_arg1 *arg1, POLY_FT3 *prim, POLY_FT3 *end) {
    s32 opz;
    s32 otz;
    s32 i;
    func_800B1174_rec *rec;
    func_800B1174_arg1 *a;
    func_800B1174_arg1 *b;
    func_800B1174_arg1 *c;

    rec = arg0->unk8;
    for (i = 0; i < arg0->unk0; i++, rec++) {
        if (!(prim < end - 1)) {
            break;
        }
            a = &arg1[rec->unk0];
        b = &arg1[rec->unk1];
        c = &arg1[rec->unk2];
        gte_ldsxy3(a->unk0, b->unk0, c->unk0);
        gte_nclip();
        if ((s16)(a->unk6 | b->unk6 | c->unk6) != (FUNC_800B1174_ARG1_UNK6_FLAG_100 | FUNC_800B1174_ARG1_UNK6_FLAG_1)) {
            continue;
        }
        prim->r0 = D_800DB0DC.r;
        prim->g0 = D_800DB0DC.g;
        prim->b0 = D_800DB0DC.b;
        setSemiTrans(prim, rec->unk3 & FUNC_800B1174_REC_UNK3_FLAG_1);
        gte_stopz(&opz);
        if (opz <= 0) {
            continue;
        }
        gte_ldsz3(a->unk4, b->unk4, c->unk4);
        gte_avsz3();
        gte_stotz(&otz);
        if ((u32)otz >= 0x2000) {
            continue;
        }
        gte_stsxy3_ft3(prim);
        *(u32 *)&prim->u0 = (rec->unkA << 16) | rec->unk4;
        *(u32 *)&prim->u1 = (arg0->unk4 << 16) | rec->unk6;
        *(u32 *)&prim->u2 = rec->unk8;
        addPrim(&D_800D244C->primList[otz >> 1], prim);
        prim++;
    }
    return prim;
}
