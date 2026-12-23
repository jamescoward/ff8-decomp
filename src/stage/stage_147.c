#define STAGE_D_800EF7F0 0
#define STAGE_FUNC_8013E53C static void
#define STAGE_OWN_FUNC_8013E540
#define STAGE_HAS_FUNC_8013E620

#include "stage/stage_code.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object17.h"

#define FUNC_8013E620_DISTANCE 6000
#define FUNC_8013E620_FRAMES 20

extern u8 D_8013F0F0[];
extern u8 D_800EEC54;
extern s16 D_800F02E8;

static s32 func_8013E540(func_8013E540_arg0 *arg0) {
    switch (arg0->unkC) {
    case 0:
        arg0->unkC++;
        break;
    case 1:
        func_8013E53C(0);
        func_8013E53C(1);
        func_8013E2E0();
        break;
    }
    return 0;
}

static s32 func_8013E620(func_8013E540_arg0 *arg0) {
    s32 slot;
    s32 i;
    s32 offset;

    switch (arg0->unkC) {
    case 0:
        arg0->unkE = 0;
        arg0->unkC++;
        return 0;
    case 1:
        func_8013E53C(0);
        func_8013E53C(1);
        func_8013E2E0();
        switch (arg0->unkE) {
        case 0:
            D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
            if (D_800EF2D0[0].flags & BATTLE_SLOT_FLAG_UNK02) {
                arg0->unkE++;
            }
            break;
        case 1:
            D_800EEC54 = 1;
            if (func_800C5A94(0, 64) == 0) {
                arg0->unkE++;
            }
            break;
        case 2:
            slot = 0;
            for (i = 0; i < 2; i++) {
                D_800EF2D0[slot].facing = 2048;
                D_800EF2D0[slot].pos.vz += FUNC_8013E620_DISTANCE;
                func_800C2AB0(&D_800EF2D0[slot], 26);
                slot = 2;
            }
            arg0->unk10 = 0;
            arg0->unkE++;
            break;
        case 3:
            D_800EF2D0[0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[2].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            arg0->unk10 = 0;
            arg0->unkE++;
            break;
        case 4:
            arg0->unk10++;
            offset = -((arg0->unk10 << 12) / FUNC_8013E620_FRAMES * FUNC_8013E620_DISTANCE) >> 12;
            slot = 0;
            for (i = 0; i < 2; i++) {
                D_800EF2D0[slot].pos.vz = D_800EF2D0[slot].unk18 + FUNC_8013E620_DISTANCE + offset;
                slot = 2;
            }
            if ((arg0->unk10 & 7) == 3) {
                func_800C4900(2, 0, 128);
            } else if ((arg0->unk10 & 7) == 7) {
                func_800C4900(3, 0, 128);
            }
            if (arg0->unk10 >= FUNC_8013E620_FRAMES) {
                func_800D3090(0, 1);
                func_800D3090(2, 1);
                func_800C2AB0(&D_800EF2D0[0], func_800B5604(&D_800EF2D0[0]));
                func_800C2AB0(&D_800EF2D0[2], func_800B5604(&D_800EF2D0[2]));
                D_800EF2D0[0].facing = 0;
                D_800EF2D0[2].facing = 0;
                arg0->unk10 = 0;
                arg0->unkE++;
            }
            break;
        case 5:
            if (arg0->unk10 < 5) {
                D_800EEC54 = 1;
                arg0->unk10++;
            } else {
                func_800C3BE0(D_8013F0F0);
                func_800C2AB0(&D_800EF2D0[3], 16);
                arg0->unkE++;
            }
            break;
        case 6:
            if (D_800F02F4.b[0] == 0) {
                D_800F02E8 = ONE;
                arg0->unkE = -1;
            }
            break;
        }
    }
    return 0;
}
