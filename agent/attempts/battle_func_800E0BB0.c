#include "common.h"
#include "battle.h"
#include "battle/bc_object4.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"
#include "battle/bc_object18.h"
#include "battle/bc_object20.h"
#include "battle/bc_object21.h"
#include "battle/bc_object22.h"
#include "battle_results/number.h"
#include "btl_anim.h"
#include "game.h"
#include "numstr.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libetc.h"
#include "snd_sfx.h"

extern u8 D_8010334C[];
extern u8 D_80103340[];

#define FUNC_800E0A5C_UNK_44 0x4E

typedef struct {
    /** 0x00 */ u8 pad0[0x2D];
    /** 0x2D */ u8 unk2D;
} func_800E1218_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[0xC];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800E0A5C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
} func_800E075C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[6];
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 pad2B[4];
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_800E0AD8_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x44];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800E1640_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ u8 pad3C[8];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800E173C_scratch;

typedef struct {
    /** 0x00 */ u8 *unk00;
    /** 0x04 */ u8 pad04[2];
    /** 0x06 */ s16 unk06;
    /** 0x08 */ u8 pad08[4];
    /** 0x0C */ u8 unk0C;
    /** 0x0D */ u8 unk0D;
    /** 0x0E */ u8 unk0E;
    /** 0x0F */ u8 unk0F;
} func_800E07F8_arg2;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ RECT unk34;
} func_800E07F8_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x12];
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[0xB];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[9];
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 pad2C;
    /** 0x2D */ s8 unk2D;
} func_800E0BB0_scratch;

static TSPRT *func_800E07F8(u32 *arg0, TSPRT *arg1, func_800E07F8_arg2 *arg2);
static TSPRT *func_800E0A5C(u32 *arg0, TSPRT *arg1, void *arg2);
static TSPRT *func_800E0AD8(u32 *arg0, TSPRT *arg1);
static void func_800E0BB0(void);

u8 *func_800E071C(s32 a0);
static void func_800E0BB0(void) {
    func_800E0BB0_scratch *spad;
    D_801032A0_Struct *obj;
    D_80103420_Struct *entry;
    s32 pressed;
    s32 held;
    s32 current;
    u8 state;

    spad = (func_800E0BB0_scratch *)getScratchAddr(0xE4);
    obj = &D_801032A0;
    entry = &D_80103420[obj->unk08.bytes.unk09];
    if (func_800DD238() != 0) {
        return;
    }
    if (spad->unk2D == 2) {
        pressed = spad->unk12;
        held = spad->unk14;
    } else {
        pressed = 0;
        held = 0;
    }
    current = func_800D40EC();
    if (current != obj->unk08.bytes.unk09 || current < 0) {
        obj->unk04.sv.unk04 = 0;
        entry->unk54[4] = obj->unk08.bytes.unk08;
        spad->unk2D = 4;
        func_800D5D08(4, 2);
        func_800D5D08(2, 2);
        func_800D5DD8(7);
        func_800D0760(0, 0, 0, -1);
        D_80103338 = NULL;
        spad->unk2B = -1;
        func_800D5D84(4);
        func_800D5D84(2);
        func_800D5C28(2, NULL, NULL, NULL);
        func_800D3D10();
        return;
    }
    state = obj->unk08.bytes.unk0B;
    while (1) {
        switch (state) {
        case 0:
            func_800D5D08(2, 3);
            func_800D5D08(4, 2);
            func_800D5DD8(7);
            func_800A9084(&obj->unk0C.unk0[0], &obj->unk0C.unk0[1]);
            obj->unk04.sv.unk04 = 0;
            obj->unk08.bytes.unk0B = 1;
            // fallthrough
        case 1:
            obj->unk04.sv.unk04 += 0x199;
            if (obj->unk04.sv.unk04 < 0x1000) {
                return;
            }
            obj->unk04.sv.unk04 = 0x1000;
            func_800D5D08(2, 2);
            func_800D5DD8(2);
            state = 2;
            obj->unk08.bytes.unk0B = state;
            continue;
        case 2:
            if (pressed & 0x4000) {
                sendSpuCommand(1);
                obj->unk08.bytes.unk08++;
                if ((s8)obj->unk08.bytes.unk08 >= 2) {
                    obj->unk08.bytes.unk08 = 0;
                }
            }
            if (pressed & 0x1000) {
                sendSpuCommand(1);
                obj->unk08.bytes.unk08--;
                if ((s8)obj->unk08.bytes.unk08 < 0) {
                    obj->unk08.bytes.unk08 = 1;
                }
            }
            D_80103338 = func_800E071C(obj->unk00.ptr[(s8)obj->unk08.bytes.unk08 + 1].id);
            func_800D0760(0x34, (s8)obj->unk08.bytes.unk08 * 13 + 0xBB, 1, 0);
            func_800D0760(0, 0, 0, 2);
            if (held & 0x40) {
                sendSpuCommand(2);
                if ((s8)obj->unk08.bytes.unk08 == 0) {
                    state = 6;
                } else {
                    state = 8;
                }
                continue;
            }
            if (held & 0x10) {
                func_800D11D4(3);
                state = 4;
                continue;
            }
            if (!(held & 0x20)) {
                return;
            }
            if (func_800D1344() == 0) {
                return;
            }
            func_800D11D4(7);
            obj->unk04.sv.unk04 = -obj->unk04.sv.unk04;
            entry->unk54[4] = obj->unk08.bytes.unk08;
            func_800D5D84(4);
            func_800D5D84(3);
            func_800DBC88(-1);
            obj->unk08.bytes.unk0B = 3;
            return;
        case 3:
            if (spad->unk21 == 0) {
                return;
            }
            func_800D5DD8(7);
            obj->unk08.bytes.unk09 = 0xFE;
            func_800D5C28(2, NULL, NULL, NULL);
            func_800D3EE8();
            return;
        case 4:
            func_800D0760(0, 0, 0, -1);
            func_800D5D84(2);
            func_800D5DD8(7);
            obj->unk08.bytes.unk0B = 5;
            return;
        case 5:
            func_800D0760(0, 0, 0, -1);
            func_800D5DD8(7);
            spad->unk2B = -1;
            func_800D3D10();
            entry->unk54[4] = obj->unk08.bytes.unk08;
            if (spad->unk21 == 0) {
                return;
            }
            func_800D3F78();
            obj->unk08.bytes.unk09 = 0xFE;
            spad->unk2B = -1;
            return;
        case 6:
            func_800D5D08(2, 3);
            obj->unk0C.unk0[2] = obj->unk0C.unk0[0];
            obj->unk0C.unk0[3] = obj->unk0C.unk0[1];
            func_800A9084(&obj->unk0C.unk0[0], &obj->unk0C.unk0[1]);
            obj->unk04.sv.unk06 = 0xF00;
            obj->unk08.bytes.unk0B = 7;
            return;
        case 7:
            obj->unk04.sv.unk06 -= 0x100;
            if (obj->unk04.sv.unk06 > 0) {
                return;
            }
            func_800D5D08(2, 2);
            func_800D5DD8(2);
            obj->unk04.sv.unk06 = 0;
            obj->unk08.bytes.unk0B = 2;
            return;
        case 8:
            // The original sets no fifth argument here, so the callee stores whatever its stack
            // slot held.
            func_800D3E58(obj->unk0C.unk4, 0, 0, 0, 0);
            func_800D3E18(obj->unk08.bytes.unk09);
            D_80103338 = NULL;
            func_800D0760(0, 0, 0, -1);
            func_800D5D08(2, 3);
            func_800D5D08(4, 3);
            func_800D5D84(4);
            func_800D5D84(2);
            func_800DBC88(0);
            func_800D32E8(0, 0);
            obj->unk08.bytes.unk0B = 9;
            return;
        case 9:
            func_800D15B4(obj->unk08.bytes.unk09, 0x12, 0x80, 0);
            func_800D5DD8(7);
            func_800D0760(0, 0, 0, -1);
            func_800D32E8(0, 0);
            obj->unk08.bytes.unk0B = 10;
            return;
        case 10:
            func_800D32E8(0, 0);
            if (spad->unk21 != 0) {
                spad->unk2B = -1;
            }
            func_800D0760(0, 0, 0, -1);
            func_800D5DD8(7);
            return;
        }
        return;
    }
}
