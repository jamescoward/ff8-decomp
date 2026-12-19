#include "common.h"
#include "world.h"
#include "world/we_object6.h"
#include "world/we_object10.h"
#include "world/we_object9.h"
#include "world/we_object7.h"
#include "world/we_object5.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"
#include "world/we_object1.h"
#include "world/we_object4.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u16 unk6;
} func_800B0EAC_model;

typedef struct {
    /** 0x0 */ u16 unk0;
    /** 0x2 */ u16 unk2;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u16 unk6;
} func_800B0EAC_vert;

#define FUNC_800B0EAC_FLAG_1 0x1
#define FUNC_800B0EAC_FLAG_100 0x100

#define gte_stsz3(r0, r1, r2) __asm__ volatile ( \
    "swc2   $17, 0( %0 );" \
    "swc2   $18, 0( %1 );" \
    "swc2   $19, 0( %2 )" \
    : \
    : "r"(r0), "r"(r1), "r"(r2) \
    : "memory")

MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
POLY_FT3 *func_800B1174(func_800B0EAC_model *arg0, func_800B0EAC_vert *arg1, POLY_FT3 *arg2, POLY_FT3 *arg3);
POLY_FT4 *func_800B13B8(func_800B0EAC_model *arg0, func_800B0EAC_vert *arg1, POLY_FT4 *arg2, POLY_FT4 *arg3);

void func_800B0EAC(s8 arg0, MATRIX *arg1, SVECTOR *arg2, SVECTOR *arg3, WorldPrimBank *arg4) {
    MATRIX mat;
    SVECTOR offset;
    func_800B0EAC_vert stackVerts[0x100];
    func_800B0EAC_model *model;
    SVECTOR *src;
    func_800B0EAC_vert *dst;
    func_800B0EAC_vert *verts;
    s32 i;
    s32 flag;

    model = (func_800B0EAC_model *)(D_800C973C + ((s32 *)D_800C973C)[arg0]);
    src = (SVECTOR *)((u8 *)model + (model->unk0 * 12 + 8) + model->unk2 * 16);
    ApplyMatrixSV(arg1, arg2, &offset);
    if (arg0 == 0x10) {
        RotMatrixYXZ(arg3, &mat);
    } else {
        RotMatrix(arg3, &mat);
    }
    MulMatrix2(arg1, &mat);
    mat.t[0] = arg1->t[0] + offset.vx;
    mat.t[1] = arg1->t[1] + offset.vy;
    mat.t[2] = arg1->t[2] + offset.vz;
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    if (model->unk6 > 0x80) {
        dst = verts = stackVerts;
    } else {
        dst = verts = (func_800B0EAC_vert *)getScratchAddr(0);
    }
    for (i = 0; i < model->unk6; i += 3, src += 3, dst += 3) {
        gte_ldv3c(src);
        gte_rtpt();
        if (i != 0) {
            flag = dst[-3].unk0 < 320;
            if (dst[-3].unk2 < 240) {
                flag |= FUNC_800B0EAC_FLAG_100;
            }
            dst[-3].unk6 = flag;
            flag = dst[-2].unk0 < 320;
            if (dst[-2].unk2 < 240) {
                flag |= FUNC_800B0EAC_FLAG_100;
            }
            dst[-2].unk6 = flag;
            flag = dst[-1].unk0 < 320;
            if (dst[-1].unk2 < 240) {
                flag |= FUNC_800B0EAC_FLAG_100;
            }
            dst[-1].unk6 = flag;
        }
        gte_stsxy3(&dst[0].unk0, &dst[1].unk0, &dst[2].unk0);
        gte_stsz3(&dst[0].unk4, &dst[1].unk4, &dst[2].unk4);
    }
    flag = dst[-3].unk0 < 320;
    if (dst[-3].unk2 < 240) {
        flag |= FUNC_800B0EAC_FLAG_100;
    }
    dst[-3].unk6 = flag;
    flag = dst[-2].unk0 < 320;
    if (dst[-2].unk2 < 240) {
        flag |= FUNC_800B0EAC_FLAG_100;
    }
    dst[-2].unk6 = flag;
    flag = dst[-1].unk0 < 320;
    if (dst[-1].unk2 < 240) {
        flag |= FUNC_800B0EAC_FLAG_100;
    }
    dst[-1].unk6 = flag;
    arg4->ft3.base = func_800B1174(model, verts, arg4->ft3.base, arg4->ft3.end);
    arg4->ft4.base = func_800B13B8(model, verts, arg4->ft4.base, arg4->ft4.end);
    SetRotMatrix(arg1);
    SetTransMatrix(arg1);
}
