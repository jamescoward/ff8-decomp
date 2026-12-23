#define STAGE_D_800EF7F0 0
#define STAGE_HAS_D_8013E9A0
#define STAGE_OWN_FUNC_8013E540

#include "stage/stage_code.h"

/** The packets for one of the two display buffers. */
typedef struct {
    /** 0x00 */ func_800C6AA4_arg2 unk0;
    /** 0x18 */ TILE unk18;
    /** 0x28 */ func_800C6AA4_arg2 unk28;
    /** 0x40 */ DR_TPAGE unk40;
    /** 0x48 */ u8 pad48[0xB8];
} D_8013E780_Struct;

static void func_8013E55C(void);

extern s32 D_8013E770;
extern CVECTOR D_8013E774;
extern RECT D_8013E778;
extern D_8013E780_Struct D_8013E780[2];

static void func_8013E55C(void) {
    TILE *prim;
    s32 level;
    s32 buffer;

    func_800BB024(&D_8013E778, D_8013E9A0);
    buffer = D_800E3F78;
    prim = (TILE *)func_800C6AA4((P_TAG *)&D_800FA5E8->unk4064[264], &D_800FA508[buffer ^ 1].clip,
                                 &D_8013E780[buffer].unk0);
    // The match needs a whole-word store here instead of setlen: 3 words with a null link.
    prim->tag = 0x03000000;
    level = (rsin(D_8013E770) + ONE) / 2;
    SetFarColor(0, 0, 0);
    DpqColor(&D_8013E774, level, (CVECTOR *)&prim->r0);
    // Battle clears the whole word, and the match needs a struct here.
    ((CVECTOR *)&D_800EF7E8)->r = prim->r0;
    prim->code = 0x62; // a semi-transparent TILE
    prim->x0 = 1;
    prim->y0 = 0;
    prim->w = 255;
    prim->h = 16;
    AddPrim(&D_800FA5E8->unk4064[264], prim);
    prim = (TILE *)func_800C6AA4((P_TAG *)&D_800FA5E8->unk4064[264], &D_8013E778, (func_800C6AA4_arg2 *)(prim + 1));
    SetDrawTPage(prim, 1, 1, 32);
    AddPrim(&D_800FA5E8->unk4064[264], prim);
    D_8013E770 += 128;
}

static s32 func_8013E540(func_8013E540_arg0 *arg0) {
    switch (arg0->unkC) {
    case 0:
        arg0->unkC++;
        break;
    case 1:
        if (!(D_800EF734 & D_800EF734_FLAG_8)) {
            func_8013E55C();
        }
        func_8013E2E0();
        break;
    }
    return 0;
}
