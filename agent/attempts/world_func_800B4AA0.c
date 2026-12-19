#include "common.h"
#include "game.h"
#include "psxsdk/libgte.h"
#include "world.h"
#include "world/we_object6.h"
#include "world/we_object7.h"
#include "world/we_object2.h"
#include "world/we_object3.h"
#include "world/we_object4.h"
#include "world/we_object9.h"
#include "world/we_object1.h"
#include "world/we_object5.h"
#include "snd_init.h"
#include "world/we_object10.h"

#define D_800C4D38_RANGE_10_COUNT 7
#define D_800C4D38_RANGE_40_COUNT 3

#define D_800C4D38_IS_RANGE_20_OR_84(x) \
    (((x) >= VEHICLE_CAR && \
      (x) <= VEHICLE_UNK28) || \
     (x) == VEHICLE_UNK84)

#define D_800C4D38_IS_ANY_STATE(x) \
    (((x) >= 0 && (x) < 10) || (x) == VEHICLE_UNK80 || \
     ((x) >= VEHICLE_TRAIN && \
      (x) < VEHICLE_TRAIN + D_800C4D38_RANGE_10_COUNT) || \
     ((x) >= VEHICLE_BOAT && \
      (x) < VEHICLE_BOAT + D_800C4D38_RANGE_40_COUNT) || \
     (x) == VEHICLE_CHOCOBO || D_800C4D38_IS_RANGE_20_OR_84(x) || \
     (x) == VEHICLE_RAGNAROK || (x) == VEHICLE_BALAMB_GARDEN)

#define D_800C4D38_IS_RANGE_0_OR_80(x) (((x) >= 0 && (x) < 10) || (x) == VEHICLE_UNK80)

// A code outside every vehicle range.
#define FUNC_800B4AA0_CODE_NONE -1

void func_800B4AA0(void) {
    VECTOR hitPos;
    s32 hitSlot;
    s32 hitSlot2;
    s32 kind;
    u8 marker;

    D_800C5C04 = -1;
    D_800C4DC8 = 0;
    if (((WorldFlags *)D_800D23D8)->opParam == 0 && (D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & WORLD_PAD_FLAG_2)) {
        if (D_800C4D38_IS_ANY_STATE(D_800C4D38) && D_800C9878 == NULL) {
            D_800C4D3C = D_800C4D3C == 0;
            if (D_800C4D38_IS_RANGE_0_OR_80(D_800C4D38) || D_800C4D38 == VEHICLE_CHOCOBO) {
                D_800C4D2C = D_800C4D2C_FLAG_40000000;
            }
            func_800B3FD4(D_800D226C, g_worldTransfer.mode);
            D_800C9762 = 1;
        }
    }
    if (((D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & WORLD_PAD_FLAG_40) &&
            ((WorldFlags *)D_800D23D8)->opParam == 0 && D_800C4D2C == 0 && D_800C4DBC == 0 && D_800C4D88 == -1) ||
        ((D_800C4D38 == VEHICLE_RAGNAROK || D_800C4D38 == VEHICLE_BALAMB_GARDEN) &&
            (((WorldFlags *)D_800D23D8)->flags & WORLD_FLAGS_FLAGS_FLAG_40))) {
        func_8009D814();
        if (D_800C4D38_IS_RANGE_0_OR_80(D_800C4D38) && D_800C4D7C >= 0 && D_800C5C24 == D_800C4D7C &&
            func_800BD09C(&D_800DBFB8[D_800C5C24], VEHICLE_RAGNAROK, D_800C4D64, D_800C97F4)) {
            func_800BD22C(&D_800DBFB8[D_800C5C24].position, &D_800DBFB8[D_800C5C24].vec, VEHICLE_RAGNAROK, 0);
            func_800A40C0();
            ((WorldFlags *)D_800D23D8)->opParam = 6;
            D_800C4D2C = D_800C4D2C_FLAG_80000000;
            D_800C4D88 = pickAudioTransition(VEHICLE_RAGNAROK, ((WorldFlags *)D_800D23D8)->unk6A);
            if (D_800C4D88 >= 0) {
                sndCmdC1(0, 30, 0);
            }
            D_800C4DBC = 1;
        } else if (D_800C4D38_IS_RANGE_0_OR_80(D_800C4D38) &&
                   ((D_800C4D7C >= 0 && D_800C5C28 == D_800C4D7C) ||
                       func_800B2B6C(&D_800DBFB8[D_800C5C18], &D_800DBFB8[D_800C5C28], 200) >= 0) &&
                   func_800BD09C(&D_800DBFB8[D_800C5C28], func_800B00D8(D_800DBFB8[D_800C5C28].marker), D_800C4D64,
                       D_800C97F4)) {
            func_800BD22C(&D_800DBFB8[D_800C5C28].position, &D_800DBFB8[D_800C5C28].vec,
                func_800B00D8(D_800DBFB8[D_800C5C28].marker), 0);
            func_800A40C0();
            D_800C4D2C = D_800C4D2C_FLAG_80000000;
            marker = D_800DBFB8[D_800C4D7C].marker;
            if ((marker >= 0x51 && marker < 0x58) || marker == 0x4A) {
                func_800BED90(NULL, NULL);
            }
            D_800C4DBC = 1;
        } else if (D_800C4D38_IS_RANGE_0_OR_80(D_800C4D38) && D_800C4D7C >= 0 &&
                   (D_800C5C30 == D_800C4D7C || D_800C5C2C == D_800C4D7C) &&
                   func_800BD09C(&D_800DBFB8[D_800C5C2C], VEHICLE_BALAMB_GARDEN, D_800C4D64, D_800C97F4)) {
            func_800BD22C(&D_800DBFB8[D_800C5C2C].position, &D_800DBFB8[D_800C5C2C].vec, VEHICLE_BALAMB_GARDEN,
                0);
            func_800A40C0();
            D_800C4D2C = D_800C4D2C_FLAG_80000000;
            D_800C4DBC = 1;
        } else if (D_800C4D38_IS_RANGE_20_OR_84(D_800C4D38) && D_800C5C18 >= 0 &&
                   !(((WorldFlags *)D_800D23D8)->unk67 & WORLD_FLAGS_UNK67_FLAG_80)) {
            hitSlot = -1;
            kind = func_800B00D8(D_800DBFB8[D_800C5C18].marker);
            if (func_800A2D50(func_800B00D8(D_800DBFB8[D_800C5C28].marker), 0, D_800C9778, NULL, 0, NULL)) {
                if (func_800A2D50(kind, (s16)func_800BEC1C(D_800C4D38), D_800C9778, &hitPos, 0, &hitSlot)) {
                    func_800BD22C(&hitPos, D_800C9778, kind, 0);
                    func_800A40C0();
                    D_800C4D2C = D_800C4D2C_FLAG_80000000;
                    func_8009D8A8(1);
                    D_800C4DBC = 1;
                } else if (func_800BEAF4(hitSlot) &&
                           func_800BD09C(&D_800DBFB8[hitSlot], func_800B00D8(D_800DBFB8[hitSlot].marker), D_800C4D64,
                               D_800C97F4)) {
                    func_800BD22C(&D_800DBFB8[hitSlot].position, &D_800DBFB8[hitSlot].vec,
                        func_800B00D8(D_800DBFB8[hitSlot].marker), 0);
                    func_800A40C0();
                    D_800C4D2C = D_800C4D2C_FLAG_80000000;
                    func_8009D8A8(1);
                    if (D_800C5C24 == hitSlot) {
                        D_800C4D88 = pickAudioTransition(VEHICLE_RAGNAROK, ((WorldFlags *)D_800D23D8)->unk6A);
                        if (D_800C4D88 >= 0) {
                            sndCmdC1(0, 30, 0);
                        }
                    }
                    D_800C4DBC = 1;
                }
            }
        } else if (D_800C4D38 == VEHICLE_RAGNAROK && D_800C5C18 >= 0) {
            D_800DCAF8 = func_800B00D8(D_800DBFB8[D_800C5C18].marker);
            if (func_800A2D50(D_800DCAF8, (s16)func_800BEC1C(D_800C4D38), D_800C9778, &D_800DCAE8, 0, NULL) &&
                func_800A2D50(D_800C4D38, 0, D_800C9778, NULL, 0, NULL)) {
                D_800C4D2C = D_800C4D2C_FLAG_80000000;
                D_800C4D88 = pickAudioTransition(VEHICLE_UNK80, ((WorldFlags *)D_800D23D8)->unk6A);
                if (D_800C4D88 >= 0) {
                    sndCmdC1(0, 30, 0);
                }
                ((WorldFlags *)D_800D23D8)->opParam = 5;
                D_800C4DBC = 1;
            }
        } else if (D_800C4D38 == VEHICLE_BALAMB_GARDEN && D_800C5C18 >= 0) {
            hitSlot2 = -1;
            D_800DCAF8 = func_800B00D8(D_800DBFB8[D_800C5C18].marker);
            if (func_800A2D50(VEHICLE_BALAMB_GARDEN, 0, D_800C9778, NULL, 0, NULL)) {
                // The original passes a register it never sets as the first argument.
                if (func_800A2D50(FUNC_800B4AA0_CODE_NONE, (s16)func_800BEC1C(D_800C4D38), D_800C9778, &D_800DCAE8, 0,
                        &hitSlot2)) {
                    D_800C4D2C = D_800C4D2C_FLAG_80000000;
                    ((WorldFlags *)D_800D23D8)->opParam = 8;
                    D_800C4DBC = 1;
                } else if (func_800BEAF4(hitSlot2) &&
                           func_800BD09C(&D_800DBFB8[hitSlot2], func_800B00D8(D_800DBFB8[hitSlot2].marker),
                               D_800C4D64, D_800C97F4)) {
                    D_800DCAF8 = func_800B00D8(D_800DBFB8[hitSlot2].marker);
                    D_800C4D2C = D_800C4D2C_FLAG_80000000;
                    D_800C4DBC = 1;
                    D_800DCAE8 = D_800DBFB8[hitSlot2].position;
                    ((WorldFlags *)D_800D23D8)->opParam = 8;
                }
            }
        } else if (D_800C4D38 == VEHICLE_CHOCOBO && D_800C5C18 >= 0) {
            D_800DCAF8 = func_800B00D8(D_800DBFB8[D_800C5C18].marker);
            if (func_800A2D50(D_800DCAF8, (s16)func_800BEC1C(D_800C4D38), D_800C9778, &D_800DCAE8, 0, NULL) &&
                func_800A3EE4(&D_800DCAE8, D_800C9778[0].vy, 200)) {
                D_800C4D2C = D_800C4D2C_FLAG_80000000;
                ((WorldFlags *)D_800D23D8)->opParam = 7;
                D_800C4D88 = pickAudioTransition(VEHICLE_UNK80, ((WorldFlags *)D_800D23D8)->unk6A);
                if (D_800C4D88 >= 0) {
                    sndCmdC1(0, 30, 0);
                }
                D_800C5BFC = 1;
                D_800C4DBC = 1;
            }
        }
    }
}
