#include "common.h"
#include "battle/bc_object8.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"
#include "battle/bc_object18.h"
#include "battle/bc_object19.h"
#include "battle/bc_object20.h"
#include "battle/bc_object21.h"
#include "battle.h"
#include "gamestate.h"
#include "battle/bc_object7.h"
#include "ui/display.h"
#include "game.h"
#include "status.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libetc.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object10.h"
#include "battle/bc_object9.h"
#include "ui/icon.h"
#include "ui/text.h"

extern s32 D_80103050;
extern s32 D_80103054;
extern u16 D_80103060;
extern s16 D_80103062;
extern u8 D_80103070[];
extern u16 D_80103162;
extern u16 D_80103168;

#define FUNC_800DCAA0_GTE_FLAG_MASK 0x66000

#define FUNC_800DC41C_SCRATCH_FLAG_10 0x10
#define FUNC_800DC41C_ARG1_FLAG_1 0x1
#define FUNC_800DC41C_ARG1_FLAG_40 0x40
#define FUNC_800DC41C_ARG3_FLAG_1 0x1

#define FUNC_800DBCBC_FLAG_0B_1 0x1
#define FUNC_800DBCBC_FLAG_0B_2 0x2

#define FUNC_800D9018_FLAG_40000 0x40000
#define FUNC_800D9018_FLAG_20000 0x20000

#define FUNC_800DA778_ARG3_FLAG_80000000 0x80000000

#define FUNC_800DB140_FLAG_1 0x1
#define FUNC_800DB140_FLAG_2 0x2
#define FUNC_800DB140_FLAG_80 0x80
#define FUNC_800DB140_FLAG_2000 0x2000
#define FUNC_800DB140_FLAG_4000 0x4000
#define FUNC_800DB140_FLAG_8000 0x8000

#define FUNC_800DC0CC_SCRATCH_FLAG_1E_1 0x1
#define FUNC_800DC0CC_SCRATCH_FLAG_1E_800 0x800
#define FUNC_800DC0CC_FLAG_04_80 0x80
#define FUNC_800DC0CC_FLAG_04_40 0x40
#define FUNC_800DC0CC_FIELD_04_MASK 0x30
#define FUNC_800DC0CC_FIELD_04_SHIFT 4
#define FUNC_800DC0CC_FIELD_04_VALUE_0 0
#define FUNC_800DC0CC_FIELD_04_VALUE_1 1
#define FUNC_800DC0CC_FIELD_04_VALUE_2 2

#define D_80103060_FLAG_1 0x1
#define D_80103060_FLAG_2 0x2
#define D_80103060_FLAG_4 0x4


#define FUNC_800DA650_WIDTH_PADDING 18
#define FUNC_800DA650_MIN_WIDTH 108

typedef struct {
    /** 0x00 */ u8 unk00[32];
} func_800DC664_name;

extern func_800DC664_name D_80103010[];
extern func_800DA984_buf_entry D_800EF718[];
extern s32 D_800EC9FC;

typedef struct {
    /** 0x00 */ u8 *unk00;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ s16 unk06;
    /** 0x08 */ s16 unk08;
    /** 0x0A */ s16 unk0A;
    /** 0x0C */ u8 unk0C;
    /** 0x0D */ u8 unk0D;
    /** 0x0E */ u8 unk0E;
    /** 0x0F */ u8 pad0F;
} D_801030F0_entry;

extern D_801030F0_entry D_801030F0[];

typedef struct {
    /** 0x00 */ u8 pad00[0x2B];
    /** 0x2B */ u8 unk2B;
} func_800DBF9C_scratch;

typedef struct {
    /** 0x00 */ s8 unk00;
    /** 0x01 */ s8 unk01;
    /** 0x02 */ s8 unk02;
    /** 0x03 */ s8 unk03;
} func_800DA778_node;

typedef struct {
    /** 0x00 */ s16 unk00;
    /** 0x02 */ u8 pad02[6];
} func_800DA778_entry;

typedef union {
    /** 0x00 */ s32 word;
    /** 0x00 */ DVECTOR xy;
} func_800DCAA0_sxy;

typedef struct {
    /** 0x00 */ func_800DA984_buf_entry unk00[7];
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 unk20[2];
    /** 0x22 */ u8 unk22;
    /** 0x23 */ s8 unk23;
    /** 0x24 */ func_800DA778_node unk24[7];
} func_800DC334_entry;

typedef struct {
    /** 0x00 */ u32 unk00;
    /** 0x04 */ u8 pad04[0x1A];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20[0xB];
    /** 0x2B */ s8 unk2B;
} func_800DC0CC_scratch;

extern func_800DC334_entry D_80102F50[];
extern func_800DC334_entry *D_80103058;
extern func_800DC334_entry *D_8010305C;

void func_800DA650(D_80103248_entry *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x20];
    /** 0x20 */ s32 unk20;
} func_800DC41C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22;
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[7];
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 pad2C[8];
    /** 0x34 */ RECT unk34;
    /** 0x3C */ u8 pad3C[0xA];
    /** 0x46 */ s16 unk46;
} func_800DBCBC_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ RECT unk34;
} func_800DB1BC_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[6];
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u8 pad1E[2];
    /** 0x20 */ u8 unk20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[6];
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A;
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 pad2C;
    /** 0x2D */ s8 unk2D;
    /** 0x2E */ u8 pad2E[6];
    /** 0x34 */ union {
        /** 0x00 */ D_801032A0_unkC bytes;
        /** 0x00 */ RECT rect;
    } unk34;
} func_800D90B4_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x28];
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A;
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 pad2C;
    /** 0x2D */ u8 unk2D;
} func_800DA3F0_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[0xA];
    /** 0x20 */ union {
        /** 0x00 */ s32 word;
        /** 0x00 */ struct {
            /** 0x00 */ u8 unk20;
            /** 0x01 */ u8 unk21;
        } byte;
    } unk20;
    /** 0x24 */ u8 pad24[9];
    /** 0x2D */ s8 unk2D;
} func_800DB280_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x14];
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ u8 pad1C[0x9C - 0x1C];
} func_800DC9E4_slot;

#define FUNC_800DCC08_POINT_COUNT 5
#define FUNC_800DCC08_FACE_COUNT 6
#define FUNC_800DCC08_FLASH_STEPS 0x7 // the brightness cycles through 8 steps
#define FUNC_800DCC08_SPIN_STEP 0x70
#define FUNC_800DCC08_GTE_FLAG_MASK 0x66000
#define FUNC_800DCC08_TPAGE 0x20

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} func_800DCC08_offset;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
} func_800DCC08_face;

typedef struct {
    /** 0x00 */ s32 sxy;
    /** 0x04 */ s32 flag;
} func_800DCC08_screen;

/** Each point is first a position in the world, then where the GTE projected it. */
typedef union {
    /** 0x00 */ SVECTOR world;
    /** 0x00 */ func_800DCC08_screen screen;
} func_800DCC08_point;

/** The GTE's V0 with VZ loaded as a whole word, as the original does. */
typedef struct {
    /** 0x00 */ s16 vx;
    /** 0x02 */ s16 vy;
    /** 0x04 */ s32 vz;
} func_800DCC08_centre;

extern func_800DCC08_offset D_800ECA00[FUNC_800DCC08_POINT_COUNT];
extern u32 D_800ECA28[];
extern s8 D_800ECA64[];
extern u32 *D_800ECA68[];
extern func_800DCC08_face D_800ECA74[FUNC_800DCC08_FACE_COUNT];
extern s16 D_80103170;
extern u16 D_80103172;
extern u16 D_80103174;
extern u32 *D_80103178;

void func_800DADB4(D_80103248_entry *arg0, u16 arg1);
void func_800DC928(void);
void func_800DC41C(s32 arg0, u32 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5);
static void func_800DB1BC(D_80103248_entry *arg0);
static void func_800DBF9C(s32 arg0);
static s32 func_800D9018(s32 arg0, s32 arg1);
static s32 func_800D8F90(s32 arg0);
static void func_800D9060(D_801032A0_Struct *a0);

static s32 func_800D8F90(s32 arg0) {
    BattleCommandArgument *entry;
    s32 result;
    s32 i;

    entry = D_801032A0.unk00.fn(arg0);
    result = 0;
    for (i = 0; i < D_801032A0.unk24.b.unk24; i++, entry++) {
        if (entry->id != 0 && entry->count != 0) {
            result = i;
        }
    }
    return result;
}

static s32 func_800D9018(s32 arg0, s32 arg1) {
    if (arg1 == 3) {
        if (arg0 & FUNC_800D9018_FLAG_40000) {
            return 1;
        }
    }
    if (arg1 == 2) {
        if (arg0 & FUNC_800D9018_FLAG_20000) {
            return 1;
        }
    }
    if (arg1 == 1) {
        return 1;
    }
    return 0;
}

/**
 * @brief Adjust and dispatch entity action based on field 0x27.
 *
 * If the byte at a0+0x27 is >= 2, subtracts the byte at a0+0x26
 * and calls func_800D0814 twice with channels 0 and 2.
 *
 * @param a0 Entity pointer with action fields at 0x26 and 0x27.
 */
static void func_800D9060(D_801032A0_Struct *a0) {
    s32 val = a0->unk24.b.unk27;
    if (val >= 2) {
        val -= a0->unk24.b.unk26;
        func_800D0814(0, val);
        func_800D0814(2, val);
    }
}

#ifdef NON_MATCHING
void func_800D90B4(void) {
    func_800D90B4_scratch *spad;
    D_801032A0_Struct *obj;
    D_80103420_Struct *entry;
    BattleCharData *character;
    BattleCommandArgument *argument;
    u16 buttons10;
    u16 buttons12;
    u16 buttons14;
    u16 lastResult;
    s16 scroll;
    s32 current;
    s32 last;
    s32 value;
    s32 row;
    s32 rows;
    s32 lastPage;
    s32 page;
    s32 count;
    s32 index;
    s32 groupMask;
    s32 result;
    s32 color;
    s32 x;
    s32 y;
    s32 i;
    u16 lastGroupMask;
    u8 state;

    spad = (func_800D90B4_scratch *)getScratchAddr(0xE4);
    obj = &D_801032A0;
    result = 0;
    entry = &D_80103420[obj->unk1B];
    if (func_800DD238() != 0) {
        return;
    }
    if (spad->unk2D == 2) {
        buttons10 = spad->unk10;
        buttons12 = spad->unk12;
        buttons14 = spad->unk14;
    } else {
        buttons10 = 0;
        buttons12 = 0;
        buttons14 = 0;
    }
    if (buttons10 & (PADLright | PADLleft)) {
        buttons12 &= ~(PADLup | PADLdown);
        buttons14 &= ~(PADLup | PADLdown);
    }
    current = func_800D40EC();
    if (obj->unk20.b.unk22 != 4) {
        if (obj->unk18.sv == 0x1000) {
            spad->unk1C |= BATTLE_SCRATCH_UNK1C_FLAG_UNK4;
        } else {
            spad->unk1C &= ~BATTLE_SCRATCH_UNK1C_FLAG_UNK4;
        }
    }
    if (current != obj->unk1B || current < 0) {
        obj->unk18.sv = 0;
        entry->unk54[obj->unk20.b.unk22] = obj->unk1C[obj->unk24.b.unk26];
        obj->unk30 = 0;
        spad->unk2D = 4;
        spad->unk1C &= ~BATTLE_SCRATCH_UNK1C_FLAG_UNK4;
        func_800D5D08(4, 2);
        func_800D5D08(3, 2);
        func_800D5D08(2, 2);
        func_800D5DD8(7);
        func_800D0760(0, 0, 0, -1);
        D_80103338 = NULL;
        spad->unk2B = -1;
        func_800D5D84(4);
        func_800D5D84(3);
        func_800D5D84(2);
        func_800CED0C(0);
        func_800D5C28(2, NULL, NULL, NULL);
        func_800D3D10();
        func_800D8F54();
        return;
    }
    character = &g_battleChars.chars[current];
    last = func_800D8F90(current);
    obj->unk20.b.unk20 = last;
    page = obj->unk20.b.unk20;
    if (page == 0) {
        page = 1;
    }
    obj->unk20.b.unk21 = (page + 4) / 4;
    state = obj->unk14;
    while (1) {
        switch (state) {
        case 0:
            obj->unk18.sv = 0;
            if (obj->unk20.b.unk22 == 4) {
                obj->unk17 = 1;
            }
            row = obj->unk1C[obj->unk24.b.unk26] % 4;
            x = obj->unk2C + 7;
            y = row * 13 + obj->unk2E + 9;
            func_800D5D08(2, 3);
            func_800D5D08(3, 2);
            func_800D5D08(4, 2);
            func_800D5DD8(7);
            func_800CED0C(1);
            func_800D0760(x, y, 1, 0);
            func_800D0760(0, 0, 0, 2);
            func_800D9060(obj);
            obj->unk14 = 1;
            // fallthrough
        case 1:
            func_800D9060(obj);
            obj->unk18.sv += 0x199;
            func_800CED0C(1);
            if (obj->unk18.sv >= 0x1000) {
                func_800D5D08(2, 2);
                func_800D5DD8(2);
                obj->unk18.sv = 0x1000;
                obj->unk14 = 3;
            }
            if (buttons14 & PADRup) {
                func_800D11D4(3);
                state = 5;
                continue;
            }
            break;
        case 2:
            func_800CED0C(1);
            func_800D9060(obj);
            obj->unk28.uv.unk28 += obj->unk28.uv.unk2A;
            scroll = obj->unk28.uv.unk28;
            if (scroll >= 0x1000 || scroll <= -0x1000) {
                func_800D5D08(2, 2);
                func_800D5DD8(2);
                obj->unk28.uv.unk28 = 0;
                spad->unk29 = spad->unk28;
                obj->unk14 = 4;
            }
            if (buttons14 & PADRup) {
                func_800D11D4(3);
                state = 5;
                continue;
            }
            if (obj->unk20.b.unk21 >= 2) {
                if (buttons14 & PADLright) {
                    func_800D11D4(6);
                    state = 25;
                    continue;
                }
                if (buttons14 & PADLleft) {
                    func_800D11D4(6);
                    state = 26;
                    continue;
                }
            }
            break;
        case 3:
            func_800D5D08(2, 2);
            func_800CED0C(1);
            if (obj->unk17 != 0 && (buttons10 & PADLright)) {
                buttons10 &= ~PADLright;
                buttons12 &= ~PADLright;
                buttons14 &= ~PADLright;
            } else {
                obj->unk17 = 0;
                obj->unk14 = 4;
            }
            // fallthrough
        case 4:
            value = obj->unk1C[obj->unk24.b.unk26];
            row = value % 4;
            if (buttons12 & PADRdown) {
                state = 22;
                continue;
            }
            if (buttons14 & PADRup) {
                func_800D11D4(3);
                state = 5;
                continue;
            }
            if (obj->unk24.b.unk24 >= 2) {
                rows = obj->unk15;
                if (buttons12 & PADLdown) {
                    row++;
                    if (row >= rows) {
                        row = 0;
                    }
                    func_800D11D4(1);
                }
                if (buttons12 & PADLup) {
                    row--;
                    if (row < 0) {
                        row = rows - 1;
                    }
                    func_800D11D4(1);
                }
            }
            if (obj->unk20.b.unk21 >= 2) {
                if (buttons12 & PADLright) {
                    func_800D11D4(6);
                    state = 25;
                    continue;
                }
                if (buttons12 & PADLleft) {
                    func_800D11D4(6);
                    state = 26;
                    continue;
                }
            }
            if (obj->unk20.b.unk22 == 1 &&
                (func_800D9018(character->battleStatus, obj->unk1A) == 0 ||
                    (character->persistentStatus & STATUS_SILENCE))) {
                state = 6;
                continue;
            }
            if (obj->unk20.b.unk22 == 3 && (character->persistentStatus & STATUS_SILENCE)) {
                state = 6;
                continue;
            }
            if ((buttons14 & PADRright) && func_800D1344() != 0) {
                func_800D5D84(4);
                func_800D5D84(3);
                func_800DBC88(-1);
                obj->unk18.sv = -obj->unk18.sv;
                func_800D11D4(7);
                entry->unk54[obj->unk20.b.unk22] = obj->unk1C[obj->unk24.b.unk26];
                func_800D5DD8(7);
                obj->unk14 = 21;
                break;
            }
            value = value / 4 * 4 + row;
            obj->unk1C[obj->unk24.b.unk26] = value;
            func_800D0760(obj->unk2C + 7, row * 13 + obj->unk2E + 9, 1, 0);
            func_800D0760(0, 0, 0, 2);
            func_800D9060(obj);
            argument = &obj->unk00.fn(obj->unk1B)[value];
            if (!(argument->flags & BTL_CMD_ARG_EMPTY)) {
                D_80103338 = obj->unk08.fn(argument->id);
            } else {
                D_80103338 = NULL;
            }
            break;
        case 5:
            if (obj->unk24.b.unk26 == 0) {
                state = 6;
                continue;
            }
            obj->unk24.b.unk26--;
            index = func_800D3C5C(func_800D3D3C() - 1);
            obj->unk34[index]--;
            func_800D3D1C();
            spad->unk28 = obj->unk1C[obj->unk24.b.unk26] >> 2;
            state = 8;
            continue;
        case 6:
            func_800D0760(0, 0, 0, -1);
            func_800D5D84(2);
            func_800D5DD8(7);
            obj->unk14 = 7;
            break;
        case 7:
            func_800D0760(0, 0, 0, -1);
            func_800D5DD8(7);
            spad->unk2B = -1;
            spad->unk1C &= ~BATTLE_SCRATCH_UNK1C_FLAG_UNK4;
            func_800D3D10();
            func_800D8F54();
            entry->unk54[obj->unk20.b.unk22] = obj->unk1C[obj->unk24.b.unk26];
            obj->unk30 = 0;
            func_800D3F70();
            if (spad->unk21 != 0) {
                func_800D3F78();
                obj->unk1B = -2;
                spad->unk2B = -1;
            }
            break;
        case 8:
            D_80103338 = NULL;
            value = obj->unk1C[obj->unk24.b.unk26];
            argument = &obj->unk00.fn(obj->unk1B)[value];
            func_800DC75C(spad->unk20 & 0xF, argument->targetInfo, argument->statusWindowFlags, argument->flags,
                obj->unk2C + 7, value % 4 * 13 + obj->unk2E + 9);
            obj->unk14 = 9;
            func_800D5D08(2, 2);
            func_800D5D08(4, 2);
            func_800D5D08(3, 2);
            func_800CED0C(0);
            break;
        case 9:
            result = func_800DB280();
            if ((result & 0x7F) == 0) {
                func_800D11D4(5);
                state = 12;
                continue;
            }
            if (obj->unk20.b.unk22 == 1) {
                count = obj->unk1A;
                if (count >= 2) {
                    count -= func_800D3D3C();
                    func_800D0814(2, count);
                    if (func_800DA574() == 1) {
                        func_800D0814(0, count);
                    }
                }
                value = obj->unk1C[obj->unk24.b.unk26];
                if (obj->unk00.fn(obj->unk1B)[value].count <= 0) {
                    func_800D3D10();
                    func_800D8F54();
                    state = 12;
                    continue;
                }
            }
            if (func_800DA574() == 0 && obj->unk24.b.unk27 >= 2) {
                func_800D0814(0, obj->unk24.b.unk27 - obj->unk24.b.unk26);
            }
            if (buttons12 & PADRdown) {
                func_800D11D4(2);
                state = 14;
                continue;
            }
            if (result & FUNC_800DB140_FLAG_80) {
                result &= ~FUNC_800DB140_FLAG_80;
                spad->unk2B = -1;
                state = 14;
                continue;
            }
            if ((obj->unk20.b.unk22 == 1 &&
                    (func_800D9018(character->battleStatus, obj->unk1A) == 0 ||
                        (character->persistentStatus & STATUS_SILENCE))) ||
                (obj->unk20.b.unk22 == 3 && (character->persistentStatus & STATUS_SILENCE))) {
                func_800D3D10();
                func_800D8F54();
                state = 12;
                continue;
            }
            if (buttons14 & PADRup) {
                func_800D11D4(3);
                state = 11;
                continue;
            }
            if ((buttons14 & PADRright) && func_800D1344() != 0) {
                func_800D11D4(7);
                func_800D5D84(4);
                func_800D5D84(3);
                func_800DBC88(-1);
                obj->unk18.sv = -obj->unk18.sv;
                func_800D5DD8(7);
                obj->unk14 = 10;
            }
            break;
        case 10:
            func_800D5DD8(7);
            if (spad->unk21 != 0) {
                spad->unk2B = -1;
                obj->unk1B = -2;
                obj->unk30 = 0;
                func_800D3EE8();
                func_800D5C28(2, NULL, NULL, NULL);
            }
            break;
        case 11:
            if (obj->unk20.b.unk22 != 1) {
                state = 12;
                continue;
            }
            count = func_800D3D3C();
            if (count == 0) {
                func_800D3D10();
                func_800D8F54();
                state = 12;
                continue;
            }
            index = func_800D3C5C(count - 1);
            obj->unk34[index]--;
            func_800D3D1C();
            D_80103338 = NULL;
            value = obj->unk1C[obj->unk24.b.unk26];
            argument = &obj->unk00.fn(obj->unk1B)[value];
            x = obj->unk2C + 7;
            y = value % 4 * 13 + obj->unk2E + 9;
            color = spad->unk20 & 0xF;
            lastResult = func_800D3C98(func_800D3D3C());
            lastGroupMask = func_800D3CD4(func_800D3D3C());
            func_800DC820(color, argument->targetInfo, argument->statusWindowFlags, argument->flags, x, y, lastResult,
                lastGroupMask);
            break;
        case 12:
            func_800D5D08(2, 2);
            func_800D5D08(4, 2);
            func_800D5D08(3, 2);
            func_800D5D84(5);
            func_800D0760(0, 0, 0, -1);
            func_800D32E8(0, 0);
            func_800D5DD8(7);
            func_800DBC88(0);
            obj->unk14 = 13;
            break;
        case 14:
            value = obj->unk1C[obj->unk24.b.unk26];
            argument = &obj->unk00.fn(obj->unk1B)[value];
            groupMask = func_800DB248();
            func_800D3E58(obj->unk24.b.unk25, argument->id, result, value, groupMask);
            obj->unk34[value]++;
            if (obj->unk20.b.unk22 == 1 && func_800D3D3C() < obj->unk1A) {
                break;
            }
            state = 15;
            continue;
        case 15:
            obj->unk24.b.unk26++;
            obj->unk1C[obj->unk24.b.unk26] = obj->unk1C[obj->unk24.b.unk26 - 1];
            if (obj->unk24.b.unk26 < obj->unk24.b.unk27) {
                state = 16;
                continue;
            }
            entry->unk54[obj->unk20.b.unk22] = obj->unk1C[obj->unk24.b.unk26 - 1];
            if (obj->unk24.b.unk25 == 2 || obj->unk24.b.unk25 == 3) {
                func_800D8F54();
            }
            if (obj->unk20.b.unk22 == 4) {
                func_800D8F54();
            }
            func_800D3E18(obj->unk1B);
            argument = obj->unk00.fn(obj->unk1B);
            for (i = 0; i < obj->unk24.b.unk24; i++) {
                count = argument[i].count - obj->unk34[i];
                if (count < 0) {
                    count = 0;
                }
                if (count == 0) {
                    argument[i].id = 0;
                }
                argument[i].count = count;
            }
            func_800D8F54();
            func_800D0760(0, 0, 0, -1);
            func_800D5DD8(7);
            obj->unk14 = 18;
            state = 18;
            continue;
        case 16:
            func_800D5D84(5);
            func_800D0760(0, 0, 0, -1);
            func_800D32E8(0, 0);
            func_800D5DD8(7);
            func_800DBC88(0);
            obj->unk14 = 17;
            break;
        case 13:
        case 17:
            func_800D0760(0, 0, 0, -1);
            func_800D5DD8(7);
            func_800D32E8(0, 0);
            if (spad->unk21 != 0) {
                spad->unk2B = -1;
                obj->unk14 = 3;
            }
            break;
        case 18:
            func_800D0760(0, 0, 0, -1);
            func_800D5D08(2, 3);
            func_800D5D08(4, 3);
            func_800D5D08(3, 3);
            func_800D5D84(4);
            func_800D5D84(3);
            func_800D5D84(2);
            func_800DBC88(0);
            func_800D32E8(0, 0);
            obj->unk14 = 19;
            break;
        case 19:
            func_800D15B4(obj->unk1B, 0x12, 0x80, 0);
            func_800D5DD8(7);
            func_800D0760(0, 0, 0, -1);
            func_800D32E8(0, 0);
            obj->unk14 = 20;
            break;
        case 20:
            func_800D32E8(0, 0);
            if (spad->unk21 != 0) {
                spad->unk2B = -1;
            }
            func_800D0760(0, 0, 0, -1);
            func_800D5DD8(7);
            break;
        case 21:
            func_800D5DD8(7);
            if (spad->unk21 != 0) {
                obj->unk1B = -2;
                obj->unk30 = 0;
                func_800D3EE8();
                func_800D5C28(2, NULL, NULL, NULL);
            }
            break;
        case 22:
            value = obj->unk1C[obj->unk24.b.unk26];
            argument = &obj->unk00.fn(obj->unk1B)[value];
            count = argument->count;
            if (obj->unk20.b.unk22 != 1 && obj->unk20.b.unk22 != 3) {
                count -= obj->unk34[value];
            }
            if (count > 0 && !(argument->flags & BTL_CMD_ARG_UNAVAILABLE)) {
                obj->unk1C[obj->unk24.b.unk26] = value;
                func_800D11D4(2);
                state = 8;
                continue;
            }
            func_800D11D4(5);
            state = 23;
            continue;
        case 23:
            obj->unk30 = 180;
            func_800D0760(0, 0, 0, -1);
            obj->unk14 = 24;
            break;
        case 24:
            obj->unk30--;
            if (buttons14 & (PADRup | PADRdown | PADLup |
                    PADLright | PADLdown | PADLleft)) {
                obj->unk30 = 0;
                func_800D5DD8(7);
                obj->unk14 = 4;
            }
            if (obj->unk30 < 2) {
                obj->unk30 = 0;
                func_800D5DD8(7);
                obj->unk14 = 4;
            }
            break;
        case 25:
            D_80103338 = NULL;
            value = obj->unk1C[obj->unk24.b.unk26];
            func_800D9060(obj);
            spad->unk29 = value / 4;
            value += 4;
            page = (value + 4) / 4;
            lastPage = last;
            if (lastPage == 0) {
                lastPage = 1;
            }
            lastPage = (lastPage + 4) / 4;
            if (lastPage < page) {
                value %= 4;
            }
            obj->unk28.uv.unk28 = -0x199;
            obj->unk28.uv.unk2A = -0x199;
            spad->unk28 = value / 4;
            func_800D5D08(2, 3);
            func_800D5DD8(2);
            obj->unk14 = 2;
            obj->unk1C[obj->unk24.b.unk26] = value;
            break;
        case 26:
            value = obj->unk1C[obj->unk24.b.unk26];
            spad->unk29 = value / 4;
            value -= 4;
            D_80103338 = NULL;
            func_800D9060(obj);
            if (value < 0) {
                value += 4 + (obj->unk20.b.unk21 - 1) * 4;
            }
            obj->unk28.uv.unk28 = 0x199;
            obj->unk28.uv.unk2A = 0x199;
            spad->unk28 = value / 4;
            func_800D5D08(2, 3);
            func_800D5DD8(2);
            obj->unk14 = 2;
            obj->unk1C[obj->unk24.b.unk26] = value;
            break;
        }
        break;
    }
    spad->unk34.bytes = obj->unk0C;
    func_800D5C60(&spad->unk34.rect);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800D90B4);
#endif

void func_800DA3C0(D_801032A0_unkC *arg0) {
    D_801032A0.unk0C = *arg0;
}

#ifdef NON_MATCHING
void func_800DA3F0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, BattleCommandArgument *(*arg5)(s32)) {
    D_801032A0_Struct *obj;
    func_800DA3F0_scratch *spad;
    D_80103420_Struct *entry;
    s32 x;
    s32 y;

    obj = &D_801032A0;
    spad = (func_800DA3F0_scratch *)getScratchAddr(0xE4);
    obj->unk20.b.unk22 = arg1;
    obj->unk24.b.unk24 = arg3;
    obj->unk24.b.unk25 = arg2;
    obj->unk24.b.unk26 = 0;
    obj->unk00.fn = arg5;
    if (arg3 >= 4) {
        arg3 = 4;
    }
    obj->unk24.b.unk27 = arg4;
    entry = &D_80103420[arg0];
    obj->unk15 = arg3;
    obj->unk1B = arg0;
    obj->unk18.sv = 0;
    obj->unk1C[0] = entry->unk54[arg1];
    obj->unk20.b.unk20 = func_800D8F90(arg0);
    x = obj->unk20.b.unk20;
    if (x == 0) {
        x = 1;
    }
    obj->unk20.b.unk21 = (x + 4) / 4;
    func_800D8F54();
    x = obj->unk1C[obj->unk24.b.unk26];
    if (x == 0) {
        x = 1;
    }
    x = (x + 4) / 4;
    y = obj->unk20.b.unk20;
    if (y == 0) {
        y = 1;
    }
    y = (y + 4) / 4;
    if (y < x) {
        obj->unk1C[obj->unk24.b.unk26] = 0;
    }
    obj->unk14 = 0;
    spad->unk2B = -1;
    obj->unk28.uv.unk28 = 0;
    obj->unk28.uv.unk2A = 0;
    x = obj->unk1C[obj->unk24.b.unk26];
    spad->unk2D = 2;
    x >>= 2;
    spad->unk28 = x;
    spad->unk29 = x;
    obj->unk2C = 0x1A;
    obj->unk2E = 0x98;
    obj->unk30 = 0;
    obj->unk08.fn = getSpellDesc;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DA3F0);
#endif

/**
 * @brief Read byte at offset 0x27 from current entity table entry.
 *
 * Reads D_80103238 to get the current index, computes D_80103248 + index * 44,
 * and returns the byte at offset 0x27.
 *
 * @return Byte value at the computed address.
 */
s32 func_800DA574(void) {
    u8 idx = D_80103238;
    D_80103248_entry *entry = &D_80103248[idx];
    return entry->unk27;
}

/**
 * @brief Advance render buffer index and update pointer (buffer A).
 *
 * Increments D_80103050 mod 4, computes the new buffer pointer
 * as D_80102F50 + index * 64, and stores it to D_80103058.
 */
void func_800DA5AC(void) {
    s32 idx = (D_80103050 + 1) & 3;
    D_80103058 = &D_80102F50[idx];
    D_80103050 = idx;
}

/**
 * @brief Advance render buffer index and update pointer (buffer B).
 *
 * Increments D_80103054 mod 4, computes the new buffer pointer
 * as D_80102F50 + index * 64, and stores it to D_8010305C.
 */
void func_800DA5DC(void) {
    s32 idx = (D_80103054 + 1) & 3;
    D_8010305C = &D_80102F50[idx];
    D_80103054 = idx;
}

func_800DC334_entry *func_800DA60C(void) {
    return D_80103058;
}

func_800DC334_entry *func_800DA61C(void) {
    return D_8010305C;
}

s32 func_800DA62C(s32 arg0) {
    if (arg0 == 0) {
        return D_80103160;
    }
    return D_80103162;
}

void func_800DA650(D_80103248_entry *arg0) {
    u32 width;
    s32 i;
    s32 mask;
    u32 w;

    width = 0;
    mask = D_80103160 | D_80103162;
    for (i = 3; i < 7; i++) {
        if ((mask >> i) & 1) {
            w = getFirstLineWidth(D_80103010[i].unk00);
            if (width < w) {
                width = w;
            }
        }
    }
    // The do-while is needed for the match: it changes which registers hold width and i.
    do {
        width = ((width + FUNC_800DA650_WIDTH_PADDING) >> 1) << 1;
        if (width < FUNC_800DA650_MIN_WIDTH) {
            width = FUNC_800DA650_MIN_WIDTH;
        }
    } while (0);
    arg0->unk10 = width;
}

/**
 * @brief Check if bit 15 of a halfword at offset 0x1C is clear.
 *
 * Calls func_800DA61C to get a base pointer, reads the halfword at +0x1C,
 * and returns whether bit 15 (0x8000) is zero.
 *
 * @return 1 if bit 15 is clear, 0 if set.
 */
s32 func_800DA718(void) {
    s32 val = func_800DA61C()->unk1C & 0x8000;
    return val == 0;
}

/**
 * @brief Find the position of the lowest set bit in a value.
 *
 * @param val Bitmask to search.
 * @return Bit position of the lowest set bit, or 0 if val is 0.
 */
s32 func_800DA744(s32 val) {
    s32 mask = 1;
    s32 i;

    if (val == 0) {
        return 0;
    }
    i = 0;
    top:
    if (val & mask) {
        return i;
    }
    mask <<= 1;
    i++;
    goto top;
}

s32 func_800DA778(func_800DA778_node *arg0, func_800DA778_entry *arg1, u32 arg2, u32 arg3) {
    u32 i;
    s32 first;
    s32 node;
    s32 child;
    s32 next;
    u32 end;
    u16 mask;
    u32 flag;
    s32 key;
    s32 head;
    s32 tail;

    mask = arg2 & 0xFFFF;
    arg2 >>= 16;
    end = arg3 >> 16;
    flag = arg3 >> 31;
    arg3 &= 0xFF;
    end &= 0xFF;
    first = -1;
    if ((mask & arg2) != 0) {
        for (i = arg3; i < end; i++) {
            if ((mask >> i) & 1) {
                first = i;
                break;
            }
        }
        i++;
        for (; i < end; i++) {
            key = arg1[i].unk00;
            node = first;
            if ((mask >> i) & 1) {
                if (key < arg1[first].unk00) {
                    while (1) {
                        child = arg0[node].unk00;
                        if (child == -1 || key >= arg1[child].unk00) {
                            arg0[i].unk01 = node;
                            arg0[i].unk00 = child;
                            arg0[node].unk00 = i;
                            if (child >= 0) {
                                arg0[child].unk01 = i;
                            }
                            break;
                        }
                        if (node == child) {
                            break;
                        }
                        node = child;
                    }
                } else {
                    while (1) {
                        child = arg0[node].unk01;
                        if (child == -1 || key < arg1[child].unk00) {
                            arg0[i].unk01 = child;
                            arg0[i].unk00 = node;
                            arg0[node].unk01 = i;
                            if (child >= 0) {
                                arg0[child].unk00 = i;
                            }
                            break;
                        }
                        if (node == child) {
                            break;
                        }
                        node = child;
                    }
                }
            }
        }
    }
    if (flag != 0) {
        return first;
    }
    head = first;
    if (head >= 0) {
        tail = first;
        while (1) {
            next = arg0[head].unk00;
            if (next < 0) {
                break;
            }
            head = next;
        }
        while (1) {
            next = arg0[tail].unk01;
            if (next < 0) {
                break;
            }
            tail = next;
        }
        arg0[head].unk00 = tail;
        arg0[tail].unk01 = head;
    }
    return first;
}

void func_800DA984(func_800DA984_buf_entry *arg0, s32 *arg1, u16 arg2, u16 arg3) {
    func_800DC334_entry *buf;
    s32 i;

    if (arg0 == NULL) {
        arg0 = D_800EF718;
    }
    buf = func_800DA60C();
    for (i = 0; i < 7; i++) {
        buf->unk00[i] = arg0[i];
    }
    buf->unk22 = D_800EC9FC;
    buf->unk1C = arg2;
    buf->unk1E = arg3;
    D_800EC9FC++;
}

#ifdef NON_MATCHING
void func_800DAA30(u16 arg0) {
    SVECTOR pos[7];
    SVECTOR screen[7];
    SVECTOR dir;
    s32 in[2];
    VECTOR left;
    VECTOR right;
    func_800DA778_entry *keys;
    func_800DC334_entry *buf;
    func_800DA778_node *nodes;
    s32 sumX;
    s32 sumY;
    s32 sumZ;
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 angle;
    s32 kind;
    s32 next;
    s32 last;

    func_800DC9E4(arg0, pos, screen);
    sumX = 0;
    sumY = 0;
    sumZ = 0;
    count = 0;
    for (i = 0; i < 7; i++) {
        if (((arg0 >> i) & 1) && screen[i].vz < 0) {
            count++;
            sumX += pos[i].vx;
            sumZ += pos[i].vz;
            sumY += pos[i].vy;
        }
    }
    kind = 0;
    if (count != 0) {
        sumX /= count;
        sumY /= count;
        sumZ /= count;
        func_800DC928();
        // The original loads VXY0 and VZ0 from registers, so VZ0 gets all 32 bits.
        in[0] = ((sumX - 0x80) & 0xFFFF) | (sumY << 16);
        in[1] = sumZ;
        gte_ldv0(in);
        gte_rt();
        gte_stlvnl(&left);
        in[0] = ((sumX + 0x80) & 0xFFFF) | (sumY << 16);
        gte_ldv0(in);
        gte_rt();
        gte_stlvnl(&right);
        dir.vx = right.vx - left.vx;
        dir.vy = right.vy - left.vy;
        dir.vz = right.vz - left.vz;
        VectorNormalSS(&dir, &dir);
        z = dir.vz;
        x = dir.vx;
        y = dir.vy;
        if ((double)(z < 0 ? -z : z) < 2896.7468175388967) {
            angle = -ratan2(y, x);
        } else {
            angle = ratan2(z, x);
        }
        angle &= 0xFFF;
        D_80103062 = angle;
        angle = (angle + 0x200) & 0xFFF;
        if (angle < 0x400) {
            kind = 3;
        } else if (angle < 0x801) {
            kind = 4;
        } else if (angle < 0xC00) {
            kind = 5;
        } else {
            kind = 0;
        }
    }
    D_80103060 = kind;
    // func_800DA778 reads one halfword of each 8-byte record: vx here, vz below.
    keys = (func_800DA778_entry *)&screen[0].vx;
    if (!(kind & 1)) {
        keys = (func_800DA778_entry *)&screen[0].vz;
    }
    buf = func_800DA60C();
    for (i = 0; i < 7; i++) {
        buf->unk24[i].unk00 = -1;
        buf->unk24[i].unk01 = -1;
        buf->unk24[i].unk02 = -1;
        buf->unk24[i].unk03 = -1;
    }
    buf = func_800DA60C();
    nodes = buf->unk24;
    func_800DA778(nodes, keys, arg0 | 0x70000, 0x30000);
    func_800DA778(nodes, keys, arg0 | 0x780000, 0x70003);
    // The third pass links the records through their second pair of bytes.
    next = func_800DA778((func_800DA778_node *)&buf->unk24[0].unk02, keys, arg0 | 0x7F0000, FUNC_800DA778_ARG3_FLAG_80000000 | 0x70000);
    last = -1;
    while (next >= 0) {
        last = next;
        next = nodes[last].unk03;
        if (last == next) {
            break;
        }
    }
    buf = func_800DA60C();
    buf->unk23 = last;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DAA30);
#endif

/**
 * @brief Walk a bitmask low-to-high (start at 0x10000) and return the
 *        first set bit ANDed with @p a0 (truncated to 16 bits).
 *
 * If @p a0 is zero, walking starts at bit 0x10000 and shifts left; once
 * the walker exceeds 0xFFFF it restarts at 1. The caller is responsible
 * for ensuring @p a1 has at least one bit set in 0x0..0xFFFF, otherwise
 * the loop never terminates.
 *
 * @param a0 Initial bit-walker value (or 0 to start from 0x10000).
 * @param a1 Bitmask to scan.
 * @return First matching bit (low 16 bits), or 0 if @p a1 is zero.
 */
u32 func_800DAD34(u32 a0, u32 a1) {
    if (a1 == 0) return a0 & 0xFFFF;
    if (a0 == 0) a0 = 0x10000;
    while (1) {
        if (a0 & a1) return a0 & 0xFFFF;
        a0 <<= 1;
        if (a0 > 0xFFFF) a0 = 1;
    }
}

/**
 * @brief Walk a bitmask high-to-low (start at 0x10000) and return the
 *        first set bit ANDed with @p a0 (truncated to 16 bits).
 *
 * If @p a0 is zero, walking starts at bit 0x10000 and shifts right; once
 * the walker reaches 0 it restarts at 0x8000. The caller is responsible
 * for ensuring @p a1 has at least one bit set in 0x0..0xFFFF, otherwise
 * the loop never terminates.
 *
 * @param a0 Initial bit-walker value (or 0 to start from 0x10000).
 * @param a1 Bitmask to scan.
 * @return First matching bit (low 16 bits), or 0 if @p a1 is zero.
 */
u32 func_800DAD78(u32 a0, u32 a1) {
    if (a1 == 0) return a0 & 0xFFFF;
    if (a0 == 0) a0 = 0x10000;
    while (1) {
        if (a0 & a1) return a0 & 0xFFFF;
        a0 >>= 1;
        if (a0 == 0) a0 = 0x8000;
    }
}

void func_800DADB4(D_80103248_entry *arg0, u16 arg1) {
    u16 sel;
    u16 mask;
    func_800DC334_entry *buf;
    D_801030F0_entry *p;
    s32 i;
    s32 num1;
    s32 num2;
    D_80103420_Struct *e;
    s32 h;
    u8 state;
    u8 flag;
    s32 bits;
    s32 bits2;

    buf = func_800DA61C();
    mask = buf->unk1C;
    sel = arg1;
    // Masking in two steps is needed for the match.
    bits = sel & 0x7F;
    bits &= 7;
    p = D_801030F0;
    num1 = 0;
    e = D_80103420;
    /**
     * Walking e and p is needed for the match. Indexing both arrays with i
     * gives different code.
     */
    for (i = 0; i < 3; i++, e++, p++) {
        p->unk0D = 0;
        state = e->unk49;
        if (state == 1) {
            if ((mask >> i) & 1) {
                p->unk0D = state;
                p->unk04 = buf->unk00[i].half.unk00;
                p->unk06 = buf->unk00[i].half.unk02 - 3;
            }
            p->unk08 = arg0->unk18 + 7;
            p->unk0A = num1 * 13 + 9;
            p->unk00 = getBattleCharName(i);
            p->unk0C = 2;
            if ((bits >> i) & 1) {
                p->unk0E = state;
            } else {
                p->unk0E = 0;
            }
            num1++;
        }
    }
    /**
     * Adding 3 in a second statement is needed for the match, here and before
     * the last loop. &D_801030F0[3] folds the offset into the address.
     */
    p = D_801030F0;
    p += 3;
    num2 = 0;
    // The copy of sel and the mask on it below are both needed for the match.
    bits2 = sel;
    for (i = 3; i < 7; i++, p++) {
        p->unk0D = 0;
        if (((bits2 & 0x78) >> i) & 1) {
            if ((mask >> i) & 1) {
                p->unk0D = 1;
                p->unk04 = buf->unk00[i].half.unk00;
                p->unk06 = buf->unk00[i].half.unk02 - 3;
            }
            p->unk08 = 25;
            /**
             * Reading D_80103238 here, before the unk0A store, is needed for
             * the match.
             */
            flag = D_80103238;
            p->unk0A = num2 * 13 + 9;
            p->unk00 = D_80103010[i].unk00;
            p->unk0C = flag != 0 ? 6 : 3;
            num2++;
        } else {
            p->unk08 = -128;
            p->unk0A = -128;
        }
    }
    if (arg0->unk08 != num2 || arg0->unk09 != num1) {
        func_800D5DD8(7);
    }
    if (arg0->unk08 < num2) {
        func_800DA650(arg0);
    }
    arg0->unk08 = num2;
    arg0->unk09 = num1;
    if (num2 < 3) {
        num2 = 3;
    }
    if (num1 < 3) {
        num1 = 3;
    }
    /**
     * Keeping each product in h is needed for the match. Writing num2 * 13
     * and num1 * 13 out in each store gives different code.
     */
    h = num2 * 13;
    arg0->unk14 = 203 - h;
    arg0->unk12 = h + 13;
    h = num1 * 13;
    arg0->unk1A = 203 - h;
    arg0->unk16 = h + 13;
    // Walking p is needed for the match in these two loops too.
    p = D_801030F0;
    for (i = 0; i < 3; i++, p++) {
        p->unk0A += arg0->unk1A;
    }
    p = D_801030F0;
    p += 3;
    for (i = 3; i < 7; i++, p++) {
        p->unk0A += arg0->unk14;
    }
}

/**
 * @brief Extract bits from entity byte and call func_800D32E8.
 *
 * Reads byte at a0+0x24, passes bit 7 inverted as first arg
 * and bit 6 as second arg to func_800D32E8.
 *
 * @param a0 Pointer to entity data.
 */
void func_800DB110(D_80103248_entry *a0) {
    s32 val = a0->unk24;
    s32 bit = val & 0x80;
    func_800D32E8(bit == 0, val & 0x40);
}

s32 func_800DB140(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 & FUNC_800DB140_FLAG_1) {
        arg1 |= FUNC_800DB140_FLAG_4000;
    } else {
        arg1 &= ~FUNC_800DB140_FLAG_4000;
    }
    switch ((arg0 & 0x30) >> 4) {
    case 0:
        arg1 |= arg2 & arg3;
        arg1 |= FUNC_800DB140_FLAG_8000;
        break;
    case 1:
        break;
    case 2:
        arg1 |= arg2;
        arg1 |= FUNC_800DB140_FLAG_8000;
        break;
    }
    if (arg0 & FUNC_800DB140_FLAG_2) {
        arg1 |= FUNC_800DB140_FLAG_2000;
    }
    if (arg0 & FUNC_800DB140_FLAG_80) {
        arg1 |= FUNC_800DB140_FLAG_80;
    }
    return arg1;
}

#ifdef NON_MATCHING
static void func_800DB1BC(D_80103248_entry *arg0) {
    func_800DB1BC_scratch *spad;
    u8 flags;

    spad = (func_800DB1BC_scratch *)getScratchAddr(0xE4);
    flags = arg0->unk0B;
    if (arg0->unk2A == 0) {
        return;
    }
    if (flags & FUNC_800DBCBC_FLAG_0B_2) {
        spad->unk34.x = arg0->unk18;
        spad->unk34.y = arg0->unk1A;
        spad->unk34.w = 92;
        spad->unk34.h = arg0->unk16;
        func_800D5C60(&spad->unk34);
    }
    if (flags & FUNC_800DBCBC_FLAG_0B_1) {
        spad->unk34.x = 18;
        spad->unk34.y = arg0->unk14;
        spad->unk34.w = arg0->unk10;
        spad->unk34.h = arg0->unk12;
        func_800D5C60(&spad->unk34);
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DB1BC);
#endif

/**
 * @brief Read halfword at offset 0xE from current entity table entry.
 *
 * Reads D_80103238 to get the current index, computes D_80103248 + index * 44,
 * and returns the halfword at offset 0xE.
 *
 * @return Halfword value at the computed address.
 */
s32 func_800DB248(void) {
    u8 idx = D_80103238;
    D_80103248_entry *entry = &D_80103248[idx];
    return entry->unk0E;
}

#ifdef NON_MATCHING
s32 func_800DB280(void) {
    func_800DB280_scratch *spad;
    D_80103248_entry *entry;
    func_800DC334_entry *buf;
    D_801030F0_entry *label;
    u16 result;
    u16 prev;
    u16 mask;
    u16 group;
    u8 flags;
    s32 proceed;
    u16 spad10;
    u16 spad12;
    u16 spad14;
    u16 key78;
    u16 key7;
    u16 keyPrev;
    u16 keyNext;
    u16 tmp;
    u16 state;
    s32 fade;
    s32 side;
    s32 word;
    s32 start;
    s32 i;
    s32 bit;
    s32 count;
    s32 n;
    s32 target;
    u16 ret;
    u16 flag8000;
    u16 buf1E;
    s32 toggle05;
    s32 toggle06;

    spad = (func_800DB280_scratch *)getScratchAddr(0xE4);
    entry = &D_80103248[D_80103238];
    result = entry->unk0C;
    entry->unk05 = entry->unk05 == 0;
    entry->unk06 = entry->unk06 == 0;
    flags = entry->unk04;
    if (entry->unk0A != 0) {
        mask = D_80103162;
    } else {
        mask = D_80103160;
    }
    entry->unk02 = mask;
    func_800DADB4(entry, mask);

    proceed = 1;
    if (!(D_80103160 & 0x78)) {
        switch ((flags & 0xC) >> 2) {
        case 0:
            if (flags & FUNC_800DC0CC_FLAG_04_40) {
                result = 0;
                break;
            }
            // fallthrough
        case 1:
            if (entry->unk0E != 7) {
                entry->unk20 = result;
                result = entry->unk22;
                group = mask & 7;
                entry->unk0E = 7;
                if (!(result & group)) {
                    result = func_800DAD34(result, group);
                }
            }
            break;
        }
        if (!(entry->unk0E & D_80103160)) {
            result = 0;
            proceed = 0;
        }
    }
    if (proceed && !(result & mask)) {
        prev = result;
        result = func_800DAD34(result, mask & entry->unk0E);
        if (!(result & entry->unk0E)) {
            result = prev;
            proceed = 0;
        }
    }

    if (proceed) {
        if (spad->unk2D == 6 && D_80103238 == 0) {
            spad10 = 0;
            spad12 = 0;
            spad14 = 0;
        } else {
            spad10 = spad->unk10;
            spad12 = spad->unk12;
            spad14 = spad->unk14;
        }
        state = entry->unk00;
        while (1) {
            switch (state) {
            case 0:
                if (entry->unk27 == 0) {
                    entry->unk2A = 0x1000;
                } else {
                    entry->unk2A = 0;
                }
                if (entry->unk04 & FUNC_800DC0CC_FLAG_04_80) {
                    entry->unk2A = 0;
                }
                entry->unk00 = 2;
                break;
            case 1:
                if (entry->unk27 == 0 || (entry->unk04 & FUNC_800DC0CC_FLAG_04_80)) {
                    entry->unk2A = 0x1000;
                }
                // fallthrough
            case 2:
                entry->unk25 = entry->unk27;
                entry->unk26 = entry->unk27;
                entry->unk00 = 3;
                // fallthrough
            case 3:
                fade = entry->unk2A;
                func_800D5DD8(2);
                func_800D5DD8(5);
                fade += 0x199;
                entry->unk2A = fade;
                if (fade >= 0x1000) {
                    entry->unk00 = 4;
                    state = 4;
                    continue;
                }
                break;
            case 4:
                if ((spad10 & PADLright) && entry->unk28 != 0) {
                    spad10 &= ~PADLright;
                    spad12 &= ~PADLright;
                    spad14 &= ~PADLright;
                } else {
                    entry->unk00 = 5;
                }
                // fallthrough
            case 5:
                key78 = PADLleft;
                key7 = PADLright;
                keyPrev = PADLup;
                keyNext = PADLdown;
                if (func_800DA718() != 0 && !(spad->unk20.word & 0xF0)) {
                    word = spad->unk20.word;
                    side = spad->unk20.byte.unk20 & 0xF;
                    if (side != entry->unk27) {
                        state = 6;
                        continue;
                    }
                    if (spad14 & PADL1) {
                        if (word & 0xF) {
                            spad->unk20.word = word & ~0xF;
                        } else {
                            spad->unk20.word = (word & ~0xF) | 1;
                        }
                        func_800D11D4(2);
                        state = 6;
                        continue;
                    }
                    if (side == 0) {
                        if (D_80103060 & D_80103060_FLAG_4) {
                            key78 = PADLright;
                            key7 = PADLleft;
                        }
                        if (D_80103060 & D_80103060_FLAG_1) {
                            tmp = key78;
                            key78 = PADLup;
                            keyPrev = key7;
                            keyNext = tmp;
                            key7 = PADLdown;
                        }
                        if (D_80103060 & D_80103060_FLAG_2) {
                            tmp = key78;
                            key78 = key7;
                            key7 = tmp;
                            tmp = keyPrev;
                            keyPrev = keyNext;
                            keyNext = tmp;
                        }
                    }
                } else {
                    if (spad14 & PADL1) {
                        func_800D11D4(5);
                    }
                    spad->unk20.word = (spad->unk20.word & ~0xF0) | 0x10;
                    if (entry->unk27 == 0) {
                        state = 6;
                        continue;
                    }
                }

                if (((flags & 0xC) >> 2) < 2) {
                    if (spad12 & keyNext) {
                        group = mask & entry->unk0E;
                        prev = result;
                        if (entry->unk27 != 0) {
                            result = func_800DAD34(result << 1, group);
                            if (!(result & group)) {
                                result = 0;
                            }
                        } else {
                            start = func_800DA744(result);
                            buf = func_800DA61C();
                            i = start;
                            while (1) {
                                i = buf->unk24[i].unk01;
                                if (i < 0 || i >= 7) {
                                    result = 0;
                                    break;
                                }
                                bit = 1 << i;
                                if ((group & bit) || i == start) {
                                    result = bit;
                                    break;
                                }
                            }
                        }
                        if (result != prev) {
                            func_800D11D4(1);
                        }
                    } else if (spad12 & keyPrev) {
                        group = mask & entry->unk0E;
                        prev = result;
                        if (entry->unk27 != 0) {
                            result = func_800DAD78(result >> 1, group);
                            if (!(result & group)) {
                                result = 0;
                            }
                        } else {
                            start = func_800DA744(result);
                            buf = func_800DA61C();
                            i = start;
                            while (1) {
                                i = buf->unk24[i].unk00;
                                if (i < 0 || i >= 7) {
                                    result = 0;
                                    break;
                                }
                                bit = 1 << i;
                                if ((group & bit) || i == start) {
                                    result = bit;
                                    break;
                                }
                            }
                        }
                        if (result != prev) {
                            func_800D11D4(1);
                        }
                    }
                }
                if (((flags & 0xC) >> 2) == 1) {
                    if (spad12 & key78) {
                        if (entry->unk0E != 0x78) {
                            entry->unk22 = result;
                            result = entry->unk20;
                            entry->unk0E = 0x78;
                            group = mask & 0x78;
                            if (!(result & group)) {
                                result = func_800DAD34(result, group);
                            }
                            func_800D11D4(1);
                        }
                    } else if (spad12 & key7) {
                        if (entry->unk0E != 7) {
                            entry->unk20 = result;
                            result = entry->unk22;
                            entry->unk0E = 7;
                            group = mask & 7;
                            if (!(result & group)) {
                                result = func_800DAD34(result, group);
                            }
                            func_800D11D4(1);
                        }
                    }
                }
                break;
            case 6:
                entry->unk25 = entry->unk27 == 0;
                entry->unk00 = 7;
                break;
            case 7:
                if (spad->unk20.byte.unk21 != 0) {
                    func_800DBF9C(entry->unk27 == 0);
                }
                break;
            }
            break;
        }
    }

    entry->unk0C = result;
    ret = func_800DB140(flags, result, mask, entry->unk0E);
    func_800DB110(entry);
    flag8000 = D_800EF724 & D_800EF724_FLAG_8000;
    buf1E = func_800DA61C()->unk1E;
    func_800D0760(0, 0, 0, 2);
    if (entry->unk27 != 0) {
        toggle05 = entry->unk05;
        toggle06 = 1;
        if (flag8000) {
            toggle05 = 0;
        }
    } else {
        toggle05 = 1;
        toggle06 = entry->unk06;
    }

    if ((entry->unk04 & FUNC_800DC0CC_FLAG_04_80) ||
        !((entry->unk0A != 0 ? D_80103162 : D_80103160) & ret & 0x7F)) {
        func_800D0760(0, 0, 0, -1);
    } else {
        if (ret & FUNC_800DB140_FLAG_8000) {
            count = 0;
            for (i = 0; i < 7; i++) {
                if ((ret >> i) & 1) {
                    count++;
                }
            }
            if (count >= 2 && !flag8000) {
                toggle05 = 1;
            }
            target = entry->unk07 % count;
            n = 0;
            for (i = 0, bit = 1; i < 7; i++, bit <<= 1) {
                if (ret & bit) {
                    if (n == target) {
                        label = &D_801030F0[i];
                        if (label->unk0D == 1 && (buf1E & bit)) {
                            func_800D0760(label->unk04, label->unk06, toggle05, label->unk0C);
                        } else {
                            func_800D0760(0, 0, 0, label->unk0C);
                        }
                        func_800D0760(label->unk08, label->unk0A, toggle06, 0);
                        func_800D0844(label->unk0C, 0);
                        func_800D0844(0, 1);
                        break;
                    }
                    n++;
                }
            }
            entry->unk07++;
            if (ret & 7) {
                if (ret & 0x78) {
                    D_80103338 = func_800B0054();
                } else {
                    D_80103338 = func_800B0034();
                }
            } else {
                D_80103338 = func_800B0014();
            }
        } else {
            for (i = 0, bit = 1; i < 7; i++, bit <<= 1) {
                if (ret & bit) {
                    label = &D_801030F0[i];
                    if (label->unk0D == 1 && (buf1E & bit)) {
                        func_800D0760(label->unk04, label->unk06, toggle05, label->unk0C);
                    } else {
                        func_800D0760(label->unk04, label->unk06, 0, label->unk0C);
                    }
                    func_800D0844(label->unk0C, 0);
                    func_800D0760(label->unk08, label->unk0A, toggle06, 0);
                    if (i < 3) {
                        D_80103338 = getBattleCharName(i);
                    } else {
                        D_80103338 = D_80103010[i].unk00;
                    }
                    break;
                }
            }
        }
        if (entry->unk27 == 0) {
            func_800D0760(entry->unk1C, entry->unk1E, D_80103238 != 0 ? 0 : toggle06, 0);
        }
        func_800D0844(0, 1);
    }
    func_800DB1BC(entry);
    return ret;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DB280);
#endif

/**
 * @brief Store byte at offset 0x25 in current entity table entry.
 *
 * Reads D_80103238 to get the current index, computes D_80103248 + index * 44,
 * and stores a0 as a byte at offset 0x25.
 *
 * @param a0 Byte value to store.
 */
void func_800DBC88(s32 a0) {
    u8 idx = D_80103238;
    D_80103248_entry *entry = &D_80103248[idx];
    entry->unk25 = a0;
}

#ifdef NON_MATCHING
TSPRT *func_800DBCBC(u32 *arg0, TSPRT *arg1) {
    func_800DBCBC_scratch *spad;
    D_80103248_entry *entry;
    u32 *ot;
    u32 flags;
    s32 count;
    s32 x;
    s32 y;
    s32 i;

    entry = &D_80103248[D_80103238];
    spad = (func_800DBCBC_scratch *)getScratchAddr(0xE4);
    ot = &arg0[1];
    if (spad->unk21 != 0) {
        entry->unk26 = entry->unk25;
    }
    if (spad->unk2B != 1 && spad->unk2B != -2) {
        return arg1;
    }
    if (entry->unk26 == 0) {
        entry->unk2A = 0;
        return arg1;
    }
    spad->unk46 = 0;
    count = entry->unk2A;
    flags = entry->unk0B;
    if (entry->unk0C == 0 || count == 0) {
        return arg1;
    }
    if (count < 0x1000) {
        arg1 = func_800CF2D0(ot, arg1);
    }
    if (flags & FUNC_800DBCBC_FLAG_0B_2) {
        x = entry->unk18 + 0xA;
        y = entry->unk1A + 9;
        for (i = 0; i < 3; i++) {
            if (D_80103420[i].unk49 == 1) {
                arg1 = func_800CEE34(ot, arg1, x, y, D_801030F0[i].unk00,
                    D_801030F0[i].unk0E != 0 ? 7 : 0);
                y += 0xD;
            }
        }
        spad->unk34.x = entry->unk18;
        spad->unk34.y = entry->unk1A;
        spad->unk34.w = 0x5C;
        spad->unk34.h = entry->unk16;
        spad->unk23 = 8;
        arg1 = func_800CF1C0(ot, arg1, count, 0x49);
    }
    if (flags & FUNC_800DBCBC_FLAG_0B_1) {
        y = entry->unk14 + 9;
        for (i = 3; i < 7; i++) {
            if ((entry->unk02 >> i) & 1) {
                arg1 = func_800CEE34(ot, arg1, 0x1C, y, D_801030F0[i].unk00, 7);
                y += 0xD;
            }
        }
        spad->unk34.x = 0x12;
        spad->unk34.y = entry->unk14;
        spad->unk34.w = entry->unk10;
        spad->unk34.h = entry->unk12;
        spad->unk23 = 8;
        arg1 = func_800CF1C0(ot, arg1, count, 0x51);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DBCBC);
#endif

/**
 * @brief Decode mode bits from a1 and store type and raw value.
 *
 * Stores a1 as byte at a0[4], then computes a type value based on
 * bits 2-3 and bit 6 of a1, storing the result at a0[0xB].
 * Type = 3 if bits 2-3 == 1, type = 1 if bit 6 set, type = 2 otherwise.
 *
 * @param a0 Destination entry pointer.
 * @param a1 Source value with encoded mode bits.
 */
void func_800DBF50(D_80103248_entry *a0, s32 a1) {
    s32 bits = (u32)(a1 & 0xC) >> 2;
    s32 type;
    a0->unk04 = a1;
    if (bits == 1) {
        type = 3;
    } else if (a1 & 0x40) {
        type = 1;
    } else {
        type = 2;
    }
    a0->unk0B = type;
}

/**
 * @brief Select a mask from a1 based on bit 6 of a0.
 *
 * @param a0 Selector value (bit 6 tested).
 * @param a1 Value to mask.
 * @return a1 & 0x78 if bit 6 is set, otherwise a1 & 0x7.
 */
s32 func_800DBF84(s32 a0, s32 a1) {
    s32 result = a1 & 0x78;
    if (!(a0 & 0x40)) {
        result = a1 & 0x7;
    }
    return result;
}

#ifdef NON_MATCHING
static void func_800DBF9C(s32 arg0) {
    func_800DBF9C_scratch *spad;
    D_80103248_entry *entry;

    spad = (func_800DBF9C_scratch *)getScratchAddr(0xE4);
    spad->unk2B = (arg0 != 0);
    entry = &D_80103248[D_80103238];
    if (arg0 == 1) {
        func_800DA650(entry);
    }
    entry->unk18 = 0x7E;
    if (entry->unk27 != arg0) {
        entry->unk00 = 0;
        entry->unk2A = 0;
        entry->unk27 = arg0;
        entry->unk26 = arg0;
        entry->unk25 = arg0;
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DBF9C);
#endif

/**
 * @brief Apply mode mask and find matching bit position.
 *
 * Calls func_800DBF84 to select a mask based on a0's mode bit,
 * then calls func_800DAD34 to find a matching bit in a1 using
 * that mask. Returns the result truncated to 16 bits.
 *
 * @param a0 Mode selector (bit 6 tested, low byte used).
 * @param a1 Value to search (16-bit).
 * @param a2 Mask source value (16-bit).
 * @return Matched bit position, masked to 16 bits.
 */
s32 func_800DC030(s32 arg0, s32 arg1, s32 arg2) {
    arg1 = func_800DAD34(arg1 & 0xFFFF, func_800DBF84(arg0 & 0xFF, arg2 & 0xFFFF) & 0xFFFF);
    // Both branches return the same value, but the match needs the test on arg0.
    if (arg0 & 0x40) {
        return arg1 & 0xFFFF;
    }
    return arg1 & 0xFFFF;
}

/**
 * @brief Initialize 7 entries of D_801030F0 table (stride 0x10).
 *
 * For each entry: clears word at +0, clears bytes at +0xD and +0xE,
 * stores -128 as halfwords at +0x4, +0x6, +0x8, and +0xA.
 */
void func_800DC080(void) {
    s32 base = (s32)D_801030F0;
    s32 i = 0;
    do {
        i++;
        *(s32 *)base = 0;
        *(u8 *)(base + 0xD) = 0;
        *(u8 *)(base + 0xE) = 0;
        *(s16 *)(base + 0x8) = -0x80;
        *(s16 *)(base + 0xA) = -0x80;
        *(s16 *)(base + 0x4) = -0x80;
        *(s16 *)(base + 0x6) = -0x80;
        base += 0x10;
    } while (i < 7);
}

/**
 * The body of func_800DC0CC below, kept as a separate inline function because
 * the match needs it. Inlined, it loads the scratchpad base again for the
 * colour. Written inside func_800DC0CC, gcc reuses the pointer it already has.
 */
static inline TSPRT *func_800DC0CC_inline(u32 *arg0, TSPRT *arg1) {
    u16 bits;
    func_800DC334_entry *buf;
    D_80103248_entry *entry;
    IconTable *table;
    IconCell *cell;
    TSPRT *p;
    TSPRT *head;
    u32 word;
    s32 tpage;
    u32 val;
    u32 color;
    u16 mask;
    s32 n;
    s32 x;
    s32 y;
    s32 i;

    entry = &D_80103248[D_80103238];
    color = ((func_800DC0CC_scratch *)getScratchAddr(0xE4))->unk00;
    // reading unk02 into bits before masking it, instead of one expression,
    // is needed for the match
    bits = entry->unk02;
    bits &= entry->unk0E;
    table = &g_iconTable;
    head = arg1;
    if (entry->unk04 & FUNC_800DC0CC_FLAG_04_80) {
        return arg1;
    }
    switch ((entry->unk04 & FUNC_800DC0CC_FIELD_04_MASK) >> FUNC_800DC0CC_FIELD_04_SHIFT) {
    case FUNC_800DC0CC_FIELD_04_VALUE_0:
        return arg1;
    case FUNC_800DC0CC_FIELD_04_VALUE_1:
        break;
    case FUNC_800DC0CC_FIELD_04_VALUE_2:
        return arg1;
    }
    mask = bits & ~entry->unk0C;
    buf = func_800DA60C();
    bits = buf->unk1E & mask;
    for (i = buf->unk23; i >= 0; i = buf->unk24[i].unk02) {
        if (i >= 7) {
            break;
        }
        p = head;
        if ((bits >> i) & 1) {
            /**
             * From here on this is the same code as drawIcon in src/ui/icon.c,
             * statement for statement. The match needs that exact form: cell
             * copied from table before the offset is added, the countdown loop
             * walking pointers, and word and val reused step by step. Folding
             * any of these into the plain expressions they stand for, or
             * counting up with an index, changes the generated code.
             */
            cell = (IconCell *)table;
            x = buf->unk00[i].half.unk00;
            y = buf->unk00[i].half.unk02;
            word = table->descriptors[ICON_TARGET_RED];
            n = word >> 16;
            word &= 0xFFFF;
            // the descriptor's low half is a byte offset from the table base
            cell = (IconCell *)((u8 *)cell + word);
            for (; n > 0; p++, cell++, n--) {
                word = cell->texInfo;
                val = word & ICON_UVCLUT_MASK;
                val += getClut(ICON_CLUT_X, ICON_CLUT_Y) << 16;
                setIconUVClut(p, val);

                val = (word >> ICON_ABR_SHIFT) & ICON_ABR_MASK;
                // getTPage packs the blend rate into bits 5 and 6, so the u8
                // cast drops nothing, but the match needs it
                val = (u8)getTPage(0, val, 0, 0);
                tpage = val;
                tpage |= getTPage(0, 0, ICON_TPAGE_X, ICON_TPAGE_Y);

                val = word >> ICON_ABE_SHIFT;
                val &= SPRT_CODE_ABE;
                val <<= SPRT_CODE_SHIFT;
                val |= color;
                setTSprt(p, 1, 0, tpage);
                setIconRGBC(p, val);

                word = cell->metrics;
                val = word & ICON_WH_MASK;
                setIconWH(p, val);
                val = (s8)(word >> 24); // signed Y offset, byte 3
                word <<= 16;
                word = (s8)(word >> 24); // signed X offset, byte 1
                setXY0(p, x + word, y + val);
                addPrimFast(arg0, p);
            }
            head = p;
        }
    }
    return head;
}

TSPRT *func_800DC0CC(u32 *arg0, TSPRT *arg1) {
    func_800DC0CC_scratch *spad;

    spad = (func_800DC0CC_scratch *)getScratchAddr(0xE4);
    if (!(spad->unk1E & (FUNC_800DC0CC_SCRATCH_FLAG_1E_1 | FUNC_800DC0CC_SCRATCH_FLAG_1E_800))) {
        if (D_800EF724 & D_800EF724_FLAG_8000) {
            return arg1;
        }
        if (spad->unk2B >= 0) {
            arg1 = func_800DC0CC_inline(arg0, arg1);
        }
    }
    return arg1;
}

void func_800DC334(void) {
    func_800DC334_entry *entry;
    func_800DA778_node *node;
    s32 i;
    s32 j;

    entry = D_80102F50;
    for (i = 0; i < 4; i++, entry++) {
        entry->unk1C = 0x8000;
        entry->unk1E = 0;
        node = entry->unk24;
        for (j = 0; j < 7; j++, node++) {
            node->unk00 = -1;
            node->unk01 = -1;
            node->unk02 = -1;
            node->unk03 = -1;
        }
    }
    D_80103050 = 2;
    D_80103054 = 0;
    func_800DA5AC();
    func_800DA5DC();
}

/**
 * @brief Clear position halfwords in current entity entry and reset state.
 *
 * Reads current entity index from D_80103238, computes entry in D_80103248
 * table (stride 44), clears halfwords at offsets 0x20 and 0x22, then calls
 * func_800DC334.
 */
void func_800DC3D0(void) {
    u8 idx = D_80103238;
    D_80103248_entry *entry = &D_80103248[idx];
    entry->unk22 = 0;
    entry->unk20 = 0;
    func_800DC334();
}

#ifdef NON_MATCHING
void func_800DC41C(s32 arg0, u32 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5) {
    D_80103248_entry *entry;
    func_800DC41C_scratch *spad;
    u32 flags;
    u16 sel;
    u16 mask;
    u32 mode;

    func_800DC080();
    spad = (func_800DC41C_scratch *)getScratchAddr(0xE4);
    if (func_800DA718() == 0) {
        arg0 = 1;
        flags = (spad->unk20 & ~0xF0) | FUNC_800DC41C_SCRATCH_FLAG_10;
    } else {
        flags = spad->unk20 & ~0xF0;
    }
    spad->unk20 = flags;
    entry = &D_80103248[D_80103238];
    entry->unk05 = 1;
    entry->unk06 = 1;
    entry->unk1C = arg4;
    entry->unk1E = arg5;
    func_800DBF50(entry, arg1 & 0xFF);
    entry->unk0A = arg3 & FUNC_800DC41C_ARG3_FLAG_1;
    if (entry->unk0A != 0) {
        sel = D_80103162;
    } else {
        sel = D_80103160;
    }
    entry->unk02 = sel;
    func_800DADB4(entry, sel);
    entry->unk20 = 8;
    entry->unk22 = 1 << D_80103308.unk14;
    if (entry->unk0A != 0 && (arg1 & FUNC_800DC41C_ARG1_FLAG_1) != 0) {
        mode = (arg1 & 0x30) >> 4;
        if (mode == 1) {
            mask = D_80103162 & ~D_80103160;
            if ((mask & 7) == 0) {
                mask = mode << D_80103308.unk14;
            } else {
                mask &= 7;
            }
        } else {
            mask = sel;
        }
    } else if ((arg1 & FUNC_800DC41C_ARG1_FLAG_40) != 0) {
        mask = sel;
    } else {
        mask = 1 << D_80103308.unk14;
    }
    entry->unk0C = func_800DC030(arg1 & 0xFF, 1, mask);
    entry->unk0E = func_800DBF84(arg1 & 0xFF, 0xFFFF);
    entry->unk07 = 0;
    entry->unk27 = 0xFF;
    func_800DBF9C(arg0);
    entry->unk00 = 0;
    entry->unk2A = 0;
    entry->unk08 = 0;
    entry->unk09 = 0;
    entry->unk24 = arg2;
    entry->unk28 = 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DC41C);
#endif

/**
 * @brief Clear display slots and reset counter fields.
 *
 * Zeroes D_80103160 and D_80103162, then clears 4 bytes at stride 0x20
 * starting from D_80103070 + 0x60 downward.
 */
void func_800DC62C(void) {
    s32 i = 3;
    s32 base = (s32)D_80103070;
    u8 *ptr = (u8 *)(base + 0x60);
    D_80103160 = 0;
    D_80103162 = 0;
    do {
        *ptr = 0;
        i--;
        ptr -= 0x20;
    } while (i >= 0);
}

void func_800DC664(void) {
    u16 mask570;
    u16 mask572;
    s32 mask;
    s32 i;
    s32 id;
    u8 *str;

    EnterCriticalSection();
    mask570 = g_battleChars.unk570;
    mask572 = g_battleChars.unk572;
    mask = mask570 | mask572;
    D_80103160 = mask570;
    D_80103162 = mask572;
    for (i = 3; i < 7; i++) {
        if ((mask >> i) & 1) {
            str = func_800B0074(i);
            if (str[0] == 3) { // a name reference, its selector is in the next byte
                id = str[1]; // selectors 0x30 to 0x3F pick a character name
                id -= 48; // subtracting on its own line is needed for the match
                if (id < 16) {
                    str = getCharName(id);
                } else if (id == 32) { // selector 0x50 is Griever
                    str = g_gameState.mainData.party.grieverName;
                }
            }
            CopyString(D_80103010[i].unk00, str);
        } else {
            D_80103010[i].unk00[0] = 0;
        }
    }
    ExitCriticalSection();
}

/**
 * @brief Wrapper for func_800DC41C and func_800DB280.
 *
 * Passes all 6 arguments to func_800DC41C (with a1 and a2 truncated
 * to 8 bits), then calls func_800DB280.
 *
 * @param a0 First parameter.
 * @param a1 Second parameter (truncated to u8).
 * @param a2 Third parameter (truncated to u8).
 * @param a3 Fourth parameter.
 * @param a4 Fifth parameter (passed on stack).
 * @param a5 Sixth parameter (passed on stack).
 */
void func_800DC75C(s32 a0, u8 a1, u8 a2, s32 a3, s32 a4, s32 a5) {
    func_800DC41C(a0, a1, a2, a3, a4, a5);
    func_800DB280();
}

void func_800DC798(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    D_80103248_entry *entry;

    entry = &D_80103248[D_80103238];
    func_800DC41C(arg0, arg1 & 0xFF, arg2 & 0xFF, arg3, arg4, arg5);
    entry->unk0C = arg6;
    entry->unk0E = arg7;
    func_800DB280();
}

void func_800DC820(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    D_80103248_entry *entry;

    entry = &D_80103248[D_80103238];
    func_800DC41C(arg0, arg1 & 0xFF, arg2 & 0xFF, arg3, arg4, arg5);
    entry->unk2A = 0x1000;
    entry->unk0C = arg6;
    entry->unk0E = arg7;
    entry->unk00 = 1;
    func_800DB280();
}

/**
 * @brief Initialize action entry and dispatch effect.
 *
 * Reads the current entity index from D_80103238, computes the entry
 * in D_80103248 at that index (stride 44). Calls func_800DC41C with
 * the provided arguments (masking a1 and a2 to bytes), sets the active
 * flag at entry + 0x28 to 1, then calls func_800DB280.
 *
 * @param a0 First parameter (passed through).
 * @param a1 Second parameter (masked to u8).
 * @param a2 Third parameter (masked to u8).
 * @param a3 Fourth parameter (passed through).
 * @param arg5 Fifth parameter (stack, passed through).
 * @param arg6 Sixth parameter (stack, passed through).
 */
void func_800DC8B8(s32 a0, s32 a1, s32 a2, s32 a3, s32 arg5, s32 arg6) {
    u8 idx = D_80103238;
    D_80103248_entry *entry = &D_80103248[idx];
    func_800DC41C(a0, a1 & 0xFF, a2 & 0xFF, a3, arg5, arg6);
    entry->unk28 = 1;
    func_800DB280();
}

/**
 * @brief Wrapper for func_800B6A9C.
 */
void func_800DC928(void) {
    func_800B6A9C();
}

/**
 * @brief Check if entity at index has an active flag bit and status bit set.
 *
 * Tests bit a0 of D_800EF724 flag halfword. If set, checks bit 1 of the
 * entity's first halfword in D_800EF2D0 table (stride 156).
 *
 * @param a0 Entity index (also used as bit position in flags).
 * @return 1 if both bits are set, 0 otherwise.
 */
s32 func_800DC948(s32 a0) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 flags;
    slot += a0;
    flags = D_800EF724;
    if ((flags >> a0) & 1) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Compute entity entry from index and call func_800B3960.
 *
 * Multiplies index by 156 to get the entity entry in D_800EF2D0,
 * then calls func_800B3960 with the entry pointer, 0xF0, the
 * passthrough parameter, and the original second argument.
 *
 * @param index Entity index (stride 156).
 * @param out Point read out of the slot's model.
 * @param a2 Passthrough parameter for func_800B3960's 3rd arg.
 */
static void func_800DC9A0(s32 index, SVECTOR *out, s32 a2) {
    BattleEffectSlot *slot = D_800EF2D0;

    slot += index;
    func_800B3960(slot, 0xF0, a2, out);
}

#ifdef NON_MATCHING
void func_800DC9E4(u16 arg0, SVECTOR *arg1, SVECTOR *arg2) {
    func_800DC9E4_slot *slot;
    SVECTOR ir;
    s32 i;

    func_800B6A9C();
    slot = (func_800DC9E4_slot *)D_800EF2D0;
    for (i = 0; i < 7; i++) {
        if ((arg0 >> i) & 1) {
            gte_ldv0(&slot[i].unk14);
            gte_rtps();
            arg1[i] = slot[i].unk14;
            gte_stsxy(&arg2[i]);
            gte_stsv(&ir);
            arg2[i].vz = -ir.vz;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DC9E4);
#endif

#ifdef NON_MATCHING
u16 func_800DCAA0(func_800DA984_buf_entry *arg0, s32 *arg1, u16 arg2) {
    SVECTOR vecs[7];
    SVECTOR *v;
    BattleEffectSlot *slot;
    func_800DCAA0_sxy *out;
    s32 flag;
    s32 bit;
    s32 invalid;
    s32 result;
    s16 x;
    s16 y;
    s32 i;

    out = (func_800DCAA0_sxy *)arg0;
    slot = D_800EF2D0;
    v = vecs;
    for (i = 0; i < 7; i++, slot++, v++) {
        if ((arg2 >> i) & 1) {
            func_800B3960(slot, 0xF1, 0, v);
        }
    }
    func_800B6A9C();
    for (i = 0, v = vecs, invalid = 0, bit = 1; i < 7; i++, out++, v++, bit <<= 1) {
        if ((arg2 >> i) & 1) {
            gte_ldv0(v);
            gte_rtps();
            gte_stsxy(&out->word);
            gte_stflg(&flag);
            x = out->xy.vx;
            y = out->xy.vy;
            if (x < -0x30) {
                invalid |= bit;
            }
            if (x >= 0x171) {
                invalid |= bit;
            }
            if (y < -0x30) {
                invalid |= bit;
            }
            if (y >= 0x109) {
                invalid |= bit;
            }
            if (!(flag & FUNC_800DCAA0_GTE_FLAG_MASK)) {
                continue;
            }
        }
        invalid |= bit;
    }
    result = ~invalid;
    D_80103168 = result;
    return result;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DCAA0);
#endif

#ifdef NON_MATCHING
void func_800DCC08(void) {
    BattleGfx *gfx;
    u32 head;
    s32 slot;
    s32 dp;
    func_800DCC08_point points[FUNC_800DCC08_POINT_COUNT];
    SVECTOR origin;
    func_800DCC08_point *p;
    func_800DCC08_offset *offset;
    func_800DCC08_face *face;
    func_800DCC08_centre centre;
    s32 sumX;
    s32 sumY;
    s32 sumZ;
    s32 sn;
    s32 cs;
    s32 otz;
    u32 *ot;
    u32 *colours;
    POLY_G3 *prim;
    DR_TPAGE *tpage;
    s32 i;

    gfx = D_800FA5E8;
    head = getDisplayListHead();
    slot = func_800D4110();
    if (slot < 0) {
        D_80103172 = 0;
        D_80103174 = 0;
        D_80103178 = D_800ECA28;
    } else if (!(D_800EF724 & D_800EF724_FLAG_8000)) {
        dp = 0x1000 - ((D_80103172 & FUNC_800DCC08_FLASH_STEPS) << 10);
        if (dp < 0) {
            dp = -dp;
        }
        dp = dp / 2 + 0x400;
        if (func_800DC948(slot)) {
            D_80103172++;
            if (!(D_80103172 & 1)) {
                D_80103174++;
                if (D_800ECA64[D_80103174] < 0) {
                    D_80103174 = 0;
                }
                D_80103178 = D_800ECA68[D_800ECA64[D_80103174]];
            }
            func_800DC928();
            func_800DC9A0(slot, &origin, 0);
            D_80103170 += FUNC_800DCC08_SPIN_STEP;
            func_800DC928();
            sumX = 0;
            sumY = 0;
            sumZ = 0;
            for (i = 0; i < FUNC_800DCC08_POINT_COUNT; i++) {
                offset = &D_800ECA00[i];
                sn = rsin(D_80103170);
                cs = rcos(D_80103170);
                p = &points[i];
                p->world.vx = origin.vx + (sn * offset->unk0 - offset->unk4 * cs) / 4096;
                p->world.vy = origin.vy + offset->unk2;
                p->world.vz = origin.vz + (offset->unk0 * cs + sn * offset->unk4) / 4096;
                sumX += p->world.vx;
                sumY += p->world.vy;
                sumZ += p->world.vz;
            }
            centre.vx = sumX / FUNC_800DCC08_POINT_COUNT;
            centre.vy = sumY / FUNC_800DCC08_POINT_COUNT;
            centre.vz = sumZ / FUNC_800DCC08_POINT_COUNT;
            gte_ldv0(&centre);
            gte_rtps();
            gte_stszotz(&otz);
            ot = &gfx->ot[otz / 4 - 2];
            func_800DC928();
            for (i = 0; i < FUNC_800DCC08_POINT_COUNT; i++) {
                p = &points[i];
                gte_ldv0(&p->world);
                gte_rtps();
                gte_stsxy(&p->screen.sxy);
                gte_stflg(&p->screen.flag);
            }
            colours = D_80103178;
            prim = (POLY_G3 *)head;
            for (i = 0; i < FUNC_800DCC08_FACE_COUNT; i++) {
                face = &D_800ECA74[i];
                if (points[face->unk0].screen.flag & points[face->unk1].screen.flag & points[face->unk2].screen.flag & FUNC_800DCC08_GTE_FLAG_MASK) {
                    continue;
                }
                if (NormalClip(points[face->unk0].screen.sxy, points[face->unk1].screen.sxy, points[face->unk2].screen.sxy) <= 0) {
                    continue;
                }
                setPolyG3(prim);
                *(s32 *)&prim->x0 = points[face->unk0].screen.sxy;
                *(s32 *)&prim->x1 = points[face->unk1].screen.sxy;
                *(s32 *)&prim->x2 = points[face->unk2].screen.sxy;
                gte_lddp(dp);
                // Also loads RGBC, which the original leaves alone (docs/port-requests.md R26).
                gte_ldrgb3(&colours[face->unk0], &colours[face->unk1], &colours[face->unk2]);
                gte_dpct();
                gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
                // The store of the first colour also overwrites the code byte.
                setPolyG3(prim);
                setSemiTrans(prim, 1);
                addPrimFast(ot, prim);
                prim++;
            }
            tpage = (DR_TPAGE *)prim;
            setDrawTPage(tpage, 1, 1, FUNC_800DCC08_TPAGE);
            addPrimFast(ot, tpage);
            head = (u32)(tpage + 1);
        }
    }
    storeGpuPacket(head);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object20", func_800DCC08);
#endif

void func_800DD1A8(void) {
}
