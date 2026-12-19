#include "common.h"
#include "world.h"
#include "world/we_object6.h"
#include "world/we_object2.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"

#define gte_ldsz4(r0, r1, r2, r3) __asm__ volatile ( \
    "mtc2 %0, $16;" \
    "mtc2 %1, $17;" \
    "mtc2 %2, $18;" \
    "mtc2 %3, $19" \
    : : "r"(r0), "r"(r1), "r"(r2), "r"(r3))

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
} func_800B13B8_arg1;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_800B13B8_quad;

typedef struct {
    /** 0x00 */ u8 unk0[0xC];
} func_800B13B8_tri;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ func_800B13B8_tri unk8[1];
} func_800B13B8_arg0;

POLY_FT4 *func_800B13B8(func_800B13B8_arg0 *arg0, func_800B13B8_arg1 *arg1, POLY_FT4 *arg2, POLY_FT4 *arg3) {
    func_800B13B8_quad *quad;
    func_800B13B8_arg1 *v0;
    func_800B13B8_arg1 *v1;
    func_800B13B8_arg1 *v2;
    func_800B13B8_arg1 *v3;
    s32 opz;
    s32 otz;
    s32 i;

    quad = (func_800B13B8_quad *)&arg0->unk8[arg0->unk0];
    for (i = 0; i < arg0->unk2; i++, quad++) {
        if (arg2 >= arg3 - 1) {
            break;
        }
        v0 = &arg1[quad->unk0];
        v1 = &arg1[quad->unk1];
        v2 = &arg1[quad->unk2];
        v3 = &arg1[quad->unk3];
        gte_ldsxy3(v0->unk0, v1->unk0, v2->unk0);
        gte_nclip();
        if ((s16)(v0->unk6 | v1->unk6 | v2->unk6 | v3->unk6) == 0x101) {
            arg2->r0 = D_800DB0DC.r;
            arg2->g0 = D_800DB0DC.g;
            arg2->b0 = D_800DB0DC.b;
            setSemiTrans(arg2, quad->unkE & 1);
            gte_stopz(&opz);
            if (opz > 0) {
                gte_ldsz4(v0->unk4, v1->unk4, v2->unk4, v3->unk4);
                gte_avsz4();
                gte_stsxy3_ft3(arg2);
                gte_stotz(&otz);
                if ((u32)otz < 0x2000) {
                    *(s32 *)&arg2->x3 = v3->unk0;
                    *(u32 *)&arg2->u0 = (quad->unkC << 16) | quad->unk4;
                    *(u32 *)&arg2->u1 = (arg0->unk4 << 16) | quad->unk6;
                    *(u32 *)&arg2->u2 = quad->unk8;
                    *(u32 *)&arg2->u3 = quad->unkA;
                    addPrim(&D_800D244C->primList[otz >> 1], arg2);
                    arg2++;
                }
            }
        }
    }
    return arg2;
}
