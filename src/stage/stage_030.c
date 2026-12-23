#define STAGE_D_800EF7F0 16
#define STAGE_FUNC_8013E53C static void
#define STAGE_OWN_FUNC_8013E540

#include "stage/stage_code.h"
#include "ui/sprite.h"

#define FUNC_8013E57C_STRIP_COUNT 5
#define FUNC_8013E57C_STRIP_WIDTH 64
#define FUNC_8013E57C_STRIP_HEIGHT 216

/** The strips for one of the two display buffers. */
typedef struct {
    /** 0x00 */ TSPRT unk0[FUNC_8013E57C_STRIP_COUNT];
    /** 0x78 */ u8 pad78[0x88];
} D_8013E714_Struct;

static void func_8013E57C(void);

extern D_8013E714_Struct D_8013E714[2];

static void func_8013E57C(void) {
    TSPRT *prim;
    s32 i;
    s32 j;

    prim = D_8013E714[D_800E3F78].unk0;
    // The original loops, though only once.
    for (i = 0; i < 1; i++) {
        for (j = 0; j < FUNC_8013E57C_STRIP_COUNT; j++) {
            /**
             * The match needs whole-word stores here instead of setlen, setSprt and setDrawTPage: 5 words
             * with a null link, the colour with the semi-transparent SPRT code 0x66 on top, and the
             * texture page of the other display buffer in 15-bit colour.
             */
            prim->tag = 0x05000000;
            prim->x0 = j * FUNC_8013E57C_STRIP_WIDTH;
            prim->y0 = -1;
            prim->w = FUNC_8013E57C_STRIP_WIDTH;
            *(u32 *)&prim->r0 = 0x66808080;
            prim->u0 = 0;
            prim->v0 = 0;
            prim->h = FUNC_8013E57C_STRIP_HEIGHT;
            prim->drawMode = 0xE1000600 + (((D_800E3F78 ^ 1) * 5 + j) | 0x100);
            AddPrim(&D_800FA5E8->unk0000[4], prim);
            prim++;
        }
    }
}

static s32 func_8013E540(func_8013E540_arg0 *arg0) {
    switch (arg0->unkC) {
    case 0:
        arg0->unkC++;
        break;
    case 1:
        func_8013E53C(0);
        if (!(D_800EF734 & D_800EF734_FLAG_8)) {
            func_8013E57C();
        }
        func_8013E2E0();
        break;
    }
    return 0;
}
