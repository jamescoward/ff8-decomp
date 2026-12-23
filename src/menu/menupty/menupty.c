#include "common.h"
#include "battle_results/number.h"
#include "game.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menupty.h"
#include "gamestate.h"
#include "menumain2b.h"
#include "menumain3.h"
#include "psxsdk/libetc.h"
#include "party_stats.h"
#include "overlay.h"
#include "render.h"
#include "snd_sfx.h"
#include "ui/display.h"
#include "ui/icon.h"
#include "ui/text.h"

static const s16 D_801E9528[4];
static const s16 D_801E9530[4];
extern u8 D_801E9540;
extern BattleCharData D_801E9548; // past the end of the overlay image, so a definition here would add it to the binary
extern u8 D_801E9702;

#define MENU_UNK_35 0x35

#define FUNC_801E7584_ARG0_UNK38_2 2
#define FUNC_801E7584_ARG0_UNK38_3 3

#define FUNC_801E5800_GRID_X 202
#define FUNC_801E5800_GRID_Y 66
#define FUNC_801E5800_GRID_COLUMNS 4
#define FUNC_801E5800_GRID_COLUMN_WIDTH 38
#define FUNC_801E5800_GRID_ROW_HEIGHT 55
#define FUNC_801E5800_LIST_X 32
#define FUNC_801E5800_LIST_Y 64
#define FUNC_801E5800_LIST_ROW_HEIGHT 50

#define FUNC_801E708C_SLOTS 16
#define FUNC_801E708C_X 30
#define FUNC_801E708C_Y 120
#define FUNC_801E708C_COLUMNS 2
#define FUNC_801E708C_COLUMN_WIDTH 85
#define FUNC_801E708C_ROW_HEIGHT 11
#define FUNC_801E708C_ROW_MARGIN 6
#define FUNC_801E708C_MAGIC_BASE 64
#define FUNC_801E708C_COLOUR_1 1
#define FUNC_801E708C_COLOUR_7 7

#define FUNC_801F2240_FLAG_1 0x1

#define FUNC_801E8BF4_COLUMNS 4
#define FUNC_801E8BF4_COLUMN_WIDTH 38
#define FUNC_801E8BF4_ROW_HEIGHT 55
#define FUNC_801E8BF4_MARGIN 10

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad04[0x0C];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0x0E];
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ u16 unk28;
    /** 0x2A */ u16 unk2A;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u16 unk30;
    /** 0x32 */ u16 unk32;
    /** 0x34 */ u16 unk34;
    /** 0x36 */ u16 unk36;
    /** 0x38 */ u16 unk38;
    /** 0x3A */ u16 unk3A;
    /** 0x3C */ u16 unk3C;
    /** 0x3E */ u8 unk3E;
    /** 0x3F */ u8 unk3F;
    /** 0x40 */ u8 unk40;
    /** 0x41 */ u8 unk41;
    /** 0x42 */ u8 unk42;
    /** 0x43 */ u8 unk43;
    /** 0x44 */ u8 unk44[3];
    /** 0x47 */ u8 unk47[8];
    /** 0x4F */ u8 unk4F;
    /** 0x50 */ u8 unk50;
    /** 0x51 */ u8 unk51;
} func_801E7584_arg0;

#define FUNC_801E8BF4_ARG0_UNK24_1 0x1

#define FUNC_801F0028_FLAG_2 0x2
#define FUNC_801F0028_FLAG_4 0x4

// func_801E7584_arg0 reads 0x2E..0x3A as halfwords while this view reads them as single bytes.
typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad04[0x0C];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[4];
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u8 pad18[8];
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ u8 pad28[2];
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ u8 unk2E;
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ u8 unk30;
    /** 0x31 */ u8 unk31;
    /** 0x32 */ u8 unk32;
    /** 0x33 */ u8 unk33;
    /** 0x34 */ u8 unk34;
    /** 0x35 */ u8 unk35;
    /** 0x36 */ u8 unk36;
    /** 0x37 */ u8 unk37;
    /** 0x38 */ u8 unk38[3];
    /** 0x3B */ u8 unk3B[8];
    /** 0x43 */ u8 unk43;
    /** 0x44 */ u8 unk44;
} func_801E8BF4_arg0;

static s32 func_801E5A08(func_801E7584_arg0 *arg0, s32 arg1, s32 arg2);
static void func_801E5B6C(s32 arg0, s32 arg1);
static s32 func_801E5CE8(s32 arg0, s32 arg1);
static void func_801E5F94(func_801E7584_arg0 *arg0, s32 arg1, s32 arg2);
static void *func_801E7318(func_801E7584_arg0 *arg0, void *arg1, void *arg2);
static void *func_801E6898(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E6948(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E88B4(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E8964(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E69F4(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
static void *func_801E6C68(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E8A10(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
static void *func_801E6B6C(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
static TSPRT *func_801E708C(P_TAG *arg0, TSPRT *arg1, s32 arg2, s32 arg3, u16 arg4);
static void *func_801E6DDC(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E6F54(P_TAG *arg0, TSPRT *arg1, s32 arg2, s32 arg3, CharMenuInfo *arg4);
static void *func_801E8E00(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
// Only this file calls these. Declared static, they would warn as used but never defined while their bodies are INCLUDE_ASM.
void func_801E5800(func_801E7584_arg0 *arg0, s32 arg1);
s32 func_801E59AC(func_801E7584_arg0 *arg0);
void func_801E5E0C(func_801E7584_arg0 *arg0);
void func_801E7A6C(func_801E8BF4_arg0 *arg0);
void func_801E7B9C(func_801E8BF4_arg0 *arg0);
void *func_801E90D0(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2);

void func_801E5800(func_801E7584_arg0 *arg0, s32 arg1) {
    s32 inGrid;
    s32 index;
    s32 x;
    s32 y;

    x = 6;
    y = 12;
    if (arg1 != 0) {
        inGrid = arg0->unk41;
        if (arg0->unk41 != 0) {
            index = arg0->unk43;
        } else {
            index = arg0->unk42;
        }
        if (arg0->unk4F == 0) {
            arg0->unk2E = inGrid;
            arg0->unk30 = index;
        }
    } else {
        x = 2;
        y = 8;
        inGrid = arg0->unk2E;
        index = arg0->unk30;
    }
    if (inGrid != 0) {
        x += FUNC_801E5800_GRID_X;
        y += FUNC_801E5800_GRID_Y;
        x += (index % FUNC_801E5800_GRID_COLUMNS) * FUNC_801E5800_GRID_COLUMN_WIDTH;
        y += (index / FUNC_801E5800_GRID_COLUMNS) * FUNC_801E5800_GRID_ROW_HEIGHT;
    } else {
        x += FUNC_801E5800_LIST_X;
        y += FUNC_801E5800_LIST_Y;
        y += index * FUNC_801E5800_LIST_ROW_HEIGHT;
    }
    func_801F0A34(arg1, 0, x, y);
}

/**
 * @brief Render party member stat label at computed position.
 *
 * Decompresses coordinate table from D_801E9528, looks up a position
 * by the byte at a0+0x40, adds 0x32, and renders at that x-coordinate
 * with y=0xD.
 *
 * @param a0 Party context pointer.
 * @param a1 Render context pointer.
 */
void func_801E58EC(func_801E7584_arg0 *a0, s32 a1) {
    s16 buf[36];
    func_801F5984(D_801E9528, buf, 4);
    func_801F0A34(a1, 0, buf[a0->unk40] + 0x32, 0xD);
}

/** @brief Draw inner panel with section id 0x4 and clear flag. */
u8 *func_801E5954(s32 a0) {
    return func_801F08D4(1, 4, a0, 0);
}

/** @brief Draw inner panel with section id 0x4 and set flag. */
u8 *func_801E5980(s32 a0) {
    return func_801F08D4(1, 4, a0, 1);
}

/**
 * @brief Look up a party member attribute byte from a conditional table.
 *
 * If byte at a0+0x41 is non-zero, uses the index at a0+0x43 to read
 * from offset 0x47. Otherwise uses the index at a0+0x42 to read
 * from offset 0x44.
 *
 * @param a0 Party context pointer.
 * @return Attribute byte value.
 */
s32 func_801E59AC(func_801E7584_arg0 *arg0) {
    if (arg0->unk41 != 0) {
        return arg0->unk47[arg0->unk43];
    }
    return arg0->unk44[arg0->unk42];
}

/**
 * @brief Compute party display offset based on mode flag.
 *
 * Returns a0 + a2 + 0x44 if a1 is zero, or a0 + a2 + 0x47 otherwise.
 *
 * @param a0 Base offset.
 * @param a1 Mode flag (0 = normal, non-zero = alternate).
 * @param a2 Additional offset.
 * @return Computed display position.
 */
u8 *func_801E59EC(func_801E7584_arg0 *a0, s32 a1, s32 a2) {
    u8 *v0;
    if (a1 != 0) {
        v0 = a0->unk47;
    } else {
        v0 = a0->unk44;
    }
    return v0 + a2;
}

static s32 func_801E5A08(func_801E7584_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 inGrid;
    s32 index;
    s32 savedGrid;
    s32 savedIndex;
    s32 grid;
    s32 otherGrid;
    s32 bit1;
    s32 bit2;
    s32 tmp;
    s32 none;
    s32 value;
    s32 i;
    u8 *p1;
    u8 *p2;

    if (arg2 == arg1) {
        return 1;
    }
    inGrid = arg0->unk41;
    if (inGrid != 0) {
        index = arg0->unk43;
    } else {
        index = arg0->unk42;
    }
    savedGrid = arg0->unk2E;
    savedIndex = arg0->unk30;
    none = INVALID_ID; // comparing with INVALID_ID directly doesn't match
    if (arg1 == none) {
        tmp = arg2;
        arg2 = arg1;
        arg1 = tmp;
        tmp = savedGrid;
        savedGrid = inGrid;
        inGrid = tmp;
        tmp = savedIndex;
        savedIndex = index;
        index = tmp;
    }
    /**
     * The original keeps second copies of inGrid and savedGrid for the comparison below, so grid and
     * otherGrid are needed for the match. So are the two do {} while (0) blocks: without either one the
     * compiled code differs, and the second has to cover both the arg2 test and the return.
     **/
    do {
        grid = inGrid;
    } while (0);
    bit1 = 0;
    bit2 = 0;
    otherGrid = savedGrid;
    if (arg1 != none) {
        bit1 = (arg0->unk2A >> arg1) & 1;
    }
    do {
        if (arg2 != none) {
            if ((arg0->unk2A >> arg2) & 1) {
                bit2 = 1;
            }
        }
        // bit1 is ORed in twice because the original does so too. Either OR alone doesn't match.
        bit2 |= bit1;
        if (grid != otherGrid && (bit2 | bit1) != 0) {
            return 0;
        }
    } while (0);
    p1 = func_801E59EC(arg0, inGrid, index);
    p2 = func_801E59EC(arg0, savedGrid, savedIndex);
    value = *p1;
    *p1 = *p2;
    *p2 = value;
    arg0->unk2C = 0;
    for (i = 0; i < 3; i++) {
        if (arg0->unk44[i] != PARTY_SLOT_EMPTY) {
            arg0->unk2C |= 1 << arg0->unk44[i];
        }
    }
    return 1;
}

static void func_801E5B6C(s32 arg0, s32 arg1) {
    CharacterData *a;
    CharacterData *b;
    CharacterData tmp;
    u16 tmpGf;
    s32 i;

    a = &g_gameState.chars[arg0];
    b = &g_gameState.chars[arg1];

    for (i = 0; i < MAGIC_SLOT_COUNT; i++) {
        tmp.magic[i].magicId = b->magic[i].magicId;
        tmp.magic[i].quantity = b->magic[i].quantity;
        b->magic[i].magicId = a->magic[i].magicId;
        b->magic[i].quantity = a->magic[i].quantity;
        a->magic[i].magicId = tmp.magic[i].magicId;
        a->magic[i].quantity = tmp.magic[i].quantity;
    }
    for (i = 0; i < CHAR_COMMAND_SLOT_COUNT; i++) {
        tmp.commands[i] = b->commands[i];
        b->commands[i] = a->commands[i];
        a->commands[i] = tmp.commands[i];
    }
    for (i = 0; i < CHAR_ABILITY_SLOT_COUNT; i++) {
        tmp.abilities[i] = b->abilities[i];
        b->abilities[i] = a->abilities[i];
        a->abilities[i] = tmp.abilities[i];
    }
    tmpGf = b->junctedGfs;
    b->junctedGfs = a->junctedGfs;
    a->junctedGfs = tmpGf;
    for (i = 0; i < JUNCTION_SLOT_SIZE; i++) {
        tmp.junctions[i] = b->junctions[i];
        b->junctions[i] = a->junctions[i];
        a->junctions[i] = tmp.junctions[i];
    }
}

static s32 func_801E5CE8(s32 arg0, s32 arg1) {
    BattleCharData data;
    u16 hp0;
    u16 hp1;
    s32 newHp0;
    s32 newHp1;

    hp0 = g_gameState.chars[arg0].currentHp;
    hp1 = g_gameState.chars[arg1].currentHp;
    func_801E5B6C(arg0, arg1);
    func_801F537C(arg0, &data);
    newHp0 = data.currentHp;
    func_801F537C(arg1, &data);
    newHp1 = data.currentHp;
    func_801E5B6C(arg0, arg1);
    g_gameState.chars[arg0].currentHp = hp0;
    g_gameState.chars[arg1].currentHp = hp1;
    func_801F5440();
    if (newHp1 < hp1) {
        return arg1;
    }
    if (newHp0 < hp0) {
        return arg0;
    }
    return INVALID_ID;
}

/** @brief Calls func_801E5B6C then func_801F5440 in sequence. */
void func_801E5DE4(s32 a0, s32 a1) {
    func_801E5B6C(a0, a1);
    func_801F5440();
}

void func_801E5E0C(func_801E7584_arg0 *arg0) {
    u8 members[PARTY_SLOT_COUNT];
    u32 mask;
    s32 count;
    s32 i;
    s32 j;
    s32 member;

    mask = 0;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        member = arg0->unk44[i];
        g_gameState.mainData.party.partyMembers[i] = member;
        if (member != PARTY_SLOT_EMPTY) {
            mask |= 1 << member;
        }
    }
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        member = g_gameState.battleParty[i];
        if (member != PARTY_SLOT_EMPTY && !((arg0->unk28 >> member) & 1)) {
            g_gameState.battleParty[i] = PARTY_SLOT_EMPTY;
        }
    }
    mask &= ~arg0->unk28;
    count = 0;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        member = arg0->unk44[i];
        if (member != PARTY_SLOT_EMPTY && (mask & (1 << member))) {
            members[count++] = member;
        }
    }
    for (i = 0, j = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_gameState.battleParty[i] == PARTY_SLOT_EMPTY) {
            if (j == count) {
                break;
            }
            g_gameState.battleParty[i] = members[j++];
        }
    }
    if (D_801E9540 == 0 && arg0->unk38 == FUNC_801E7584_ARG0_UNK38_3) {
        SetModeBit0();
    }
    func_801F22A8();
}

static void func_801E5F94(func_801E7584_arg0 *arg0, s32 arg1, s32 arg2) {
    u16 inputRepeat;
    u16 inputNew;
    u16 *state;
    s32 temp;
    s32 slot;
    s32 slot2;
    s32 row;

    inputRepeat = g_menuDisplayCfg.inputRepeat;
    inputNew = g_menuDisplayCfg.inputNew;
    if (D_801E9540 != 0 && func_801F1200() != 0 && arg0->unk10 != 18) {
        arg0->unk10 = 18;
    }
    state = &arg0->unk10; // the match needs the state field reached through a pointer
    switch (arg0->unk10) {
    case 0:
        arg0->unk4F = 0;
        arg0->unk26 = 0;
        *state = 1;
        break;
    case 1:
        arg0->unk26 += 0x100;
        if (arg0->unk26 >= 0x1000) {
            *state = 2;
        }
        func_801E58EC(arg0, 0);
        func_801E5800(arg0, 1);
        break;
    case 2:
        if (arg0->unk41 != 0) {
            slot = arg0->unk43 & 3;
            row = arg0->unk43 >> 2;
            if ((inputRepeat & PADLdown) && row <= 0) {
                row++;
                sendSpuCommand(1);
            }
            if ((inputRepeat & PADLup) && row > 0) {
                row--;
                sendSpuCommand(1);
            }
            if ((inputNew & PADLleft) && slot == 0) {
                if (arg0->unk4F == 1 && arg0->unk50 != INVALID_ID &&
                    ((arg0->unk2A >> arg0->unk50) & 1) && arg0->unk40 == 0) {
                    sendSpuCommand(5);
                } else {
                    sendSpuCommand(1);
                    arg0->unk41 = 0;
                }
            } else {
                if ((inputRepeat & PADLleft) && slot > 0) {
                    slot--;
                    sendSpuCommand(1);
                }
                if ((inputRepeat & PADLright) && slot < 3) {
                    slot++;
                    sendSpuCommand(1);
                }
            }
            arg0->unk43 = slot + row * 4;
        } else {
            slot2 = arg0->unk42;
            if ((inputRepeat & PADLdown) && slot2 < 2) {
                slot2++;
                sendSpuCommand(1);
            }
            if ((inputRepeat & PADLup) && slot2 > 0) {
                slot2--;
                sendSpuCommand(1);
            }
            arg0->unk42 = slot2;
            if (inputNew & PADLright) {
                if (arg0->unk51 == 0) {
                    sendSpuCommand(5);
                } else if (arg0->unk4F == 1) {
                    if (arg0->unk50 != INVALID_ID && ((arg0->unk2A >> arg0->unk50) & 1) &&
                        arg0->unk40 == 0) {
                        sendSpuCommand(5);
                    } else {
                        sendSpuCommand(1);
                        arg0->unk41 = 1;
                    }
                } else {
                    sendSpuCommand(1);
                    arg0->unk41 = 1;
                }
            }
        }
        func_801E58EC(arg0, 0);
        if (arg0->unk4F != 0) {
            func_801E5800(arg0, 0);
        }
        func_801E5800(arg0, 1);
        if (inputNew & PADRdown) {
            temp = func_801E59AC(arg0);
            if (arg0->unk40 == 1 && temp == INVALID_ID) {
                sendSpuCommand(5);
            } else if (arg0->unk40 == 1 && temp != INVALID_ID &&
                       arg0->unk50 == temp && arg0->unk4F != 0) {
                sendSpuCommand(5);
            } else if (arg0->unk4F != 0) {
                if (arg0->unk40 == 0) {
                    if (func_801E5A08(arg0, arg0->unk50, temp) != 0) {
                        sendSpuCommand(2);
                        arg0->unk4F = 0;
                    } else {
                        sendSpuCommand(5);
                    }
                } else if (func_801E5CE8(arg0->unk50, temp) == INVALID_ID) {
                    playSoundEffect(0x11);
                    func_801E5DE4(arg0->unk50, temp);
                    arg0->unk4F = 0;
                } else {
                    sendSpuCommand(2);
                    *state = 15;
                }
            } else {
                sendSpuCommand(2);
                arg0->unk50 = temp;
                arg0->unk4F = 1;
                arg0->unk34 = arg0->unk42;
                arg0->unk32 = arg0->unk43;
                arg0->unk36 = arg0->unk41;
            }
        } else if (inputNew & PADRleft) {
            if (func_801E59AC(arg0) != INVALID_ID) {
                sendSpuCommand(2);
                *state = 3;
            } else {
                sendSpuCommand(5);
            }
        } else if (inputNew & PADRup) {
            if (arg0->unk4F == 0 && arg0->unk40 == 0) {
                u16 mask = STATUS_KO;
                s32 i;
                for (i = 0; i < PARTY_SLOT_COUNT; i++) {
                    u8 member = arg0->unk44[i];
                    if (member == PARTY_SLOT_EMPTY) {
                        goto refuse_party;
                    }
                    mask &= g_gameState.chars[member].statusFlags;
                }
                if (mask != 0) {
                    goto refuse_party;
                }
            }
            sendSpuCommand(3);
            if (arg0->unk4F == 0) {
                *state = 11;
            } else {
                arg0->unk4F = 0;
                arg0->unk42 = arg0->unk34;
                arg0->unk43 = arg0->unk32;
                arg0->unk41 = arg0->unk36;
            }
        }
        break;
    case 3:
        arg0->unk3C = 0;
        *state = 3;
        // fallthrough
    case 4:
        arg0->unk3A -= 0x200;
        if (arg0->unk3A == 0) {
            arg0->unk3A = 0;
            func_801F537C(func_801E59AC(arg0), &D_801E9548);
            *state = 5;
        }
        func_801F0948(arg0->unk26);
        func_801E58EC(arg0, 0);
        func_801F0948(arg0->unk3A);
        if (arg0->unk4F != 0) {
            func_801E5800(arg0, 0);
        }
        func_801E5800(arg0, 1);
        break;
    case 5:
        arg0->unk3C += 0x200;
        if (arg0->unk3C >= 0x1000) {
            arg0->unk3C = 0x1000;
            *state = 6;
        }
        func_801F0948(arg0->unk26);
        func_801E58EC(arg0, 0);
        break;
    case 6:
        *state = 7;
        // fallthrough
    case 7: {
        s32 changed = 0;
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            changed = 1;
        } else if (inputNew & (PADRdown | PADRleft)) {
            sendSpuCommand(2);
            changed = 1;
        }
        if (changed) {
            *state = 8;
        }
        func_801F0948(arg0->unk26);
        func_801E58EC(arg0, 0);
        break;
    }
    case 8:
        *state = 9;
        // fallthrough
    case 9:
        arg0->unk3C -= 0x200;
        if (arg0->unk3C == 0) {
            arg0->unk3C = 0;
            *state = 10;
        }
        func_801F0948(arg0->unk26);
        func_801E58EC(arg0, 0);
        break;
    case 10:
        arg0->unk3A += 0x200;
        if (arg0->unk3A >= 0x1000) {
            arg0->unk3A = 0x1000;
            *state = 2;
        }
        func_801F0948(arg0->unk26);
        func_801E58EC(arg0, 0);
        func_801F0948(arg0->unk3A);
        if (arg0->unk4F != 0) {
            func_801E5800(arg0, 0);
        }
        func_801E5800(arg0, 1);
        break;
    case 11:
        *state = 12;
        func_801E58EC(arg0, 1);
        break;
    case 12:
        arg0->unk40 = func_801F76E0(inputRepeat, arg0->unk38, arg0->unk40);
        arg0->unk20 = func_801E5980(arg0->unk40 + 2);
        func_801E58EC(arg0, 1);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            *state = 2;
        } else if (inputNew & PADRup) {
            sendSpuCommand(3);
            *state = 17;
        }
        break;
    case 13:
        arg0->unk3E = 1;
        *state = 14;
        // fallthrough
    case 14:
        if (inputNew & (PADRup | PADRdown)) {
            arg0->unk3E = 0;
            func_801F7BEC(inputNew);
            *state = 2;
        }
        break;
    case 15:
        arg0->unk3F = 1;
        func_801F7148(func_801F6AFC(58), NULL, NULL, 88);
        *state = 16;
        // fallthrough
    case 16:
        arg0->unk3F = func_801F6768(inputRepeat, 2, arg0->unk3F);
        if (inputNew & PADRdown) {
            if (arg0->unk3F != 0) {
                sendSpuCommand(2);
            } else {
                s32 id = func_801E59AC(arg0);
                playSoundEffect(0x11);
                func_801E5DE4(arg0->unk50, id);
                arg0->unk4F = 0;
            }
            arg0->unk3F = INVALID_ID;
            *state = 2;
        } else {
            func_801F6F88(arg0->unk3F);
        }
        break;
    /**
     * Only case 2 reaches this label. The original places this code after case 16,
     * and a flag or branch inside case 2 moves it there and loses the match.
     */
    refuse_party:
        sendSpuCommand(5);
        *state = 13;
        break;
    case 17:
        *state = 18;
        // fallthrough
    case 18:
        arg0->unk26 -= 0x100;
        if (arg0->unk26 <= 0) {
            arg0->unk26 = 0;
            if (arg0->unk38 == FUNC_801E7584_ARG0_UNK38_3) {
                func_801E5E0C(arg0);
                recalcPartyStats();
            }
            func_801F18FC(&arg0->unk0);
            func_801F0BB0();
            *state = 2;
        }
        func_801E58EC(arg0, 1);
        break;
    }
    if (func_801EFFB8() == MENU_PARTY_EXCHANGE || func_801EFFB8() == MENU_JUNCTION_TUTORIAL || D_801E9540 != 0) {
        func_801F1DB0(arg0->unk26);
    }
    func_801F0948(arg0->unk26);
}

static void *func_801E6898(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    u16 unk38;
    void *prim;

    unk38 = arg0->unk38;
    arg3 += 24;
    arg4 += 10;
    prim = func_801F5A38(arg1, arg2, arg3 + 26, arg4 + 6, 4, D_801E9528, unk38);
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 244;
    cfg->windowBackgroundRect.h = 18;
    return DrawMenuWindow(arg1, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E6948(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    arg2 = func_801F0FEC(arg1, arg2, arg3 + 40, arg4 + 38, arg0->unk20, DIALOG_COLOR_WHITE);
    cfg->iconType = ICON_HELP;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3 + 30;
    cfg->windowBackgroundRect.y = arg4 + 29;
    cfg->windowBackgroundRect.w = 324;
    cfg->windowBackgroundRect.h = 26;
    return DrawMenuWindow(arg1, arg2, 0x1000, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E69F4(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 member;
    s32 y;

    member = arg0->unk44[arg5];
    if (member == PARTY_SLOT_EMPTY) {
        return arg2;
    }
    y = arg4 - 0x31;
    return func_801F64A4(arg1, arg2, arg3 - 0x20, y + arg5 * 0x32, &g_gameState.chars[member], &g_charMenuInfo[member], 0);
}

static void *func_801E6AA0(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 i;

    arg3 += 24;
    arg4 += 56;
    for (i = 0; i < 3; i++) {
        arg2 = func_801E69F4(arg0, arg1, arg2, arg3, arg4, i);
    }
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 168;
    cfg->windowBackgroundRect.h = 160;
    return DrawMenuWindow(arg1, arg2, 0x1000, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E6B6C(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    u32 color;
    s32 member;
    s32 x;
    s32 y;
    s32 xoff; // computing the offsets on their own lines is needed for the match
    s32 yoff;

    color = g_menuTint[MENU_TINT_NORMAL];
    member = arg0->unk47[arg5];
    if (member == INVALID_ID) {
        return arg2;
    }
    if (((arg0->unk2A >> member) & 1) && arg0->unk40 == 0) {
        color >>= 1;
        color &= 0x7F7F7F;
        color |= g_menuTint[MENU_TINT_NORMAL] & 0xFF000000;
    }
    xoff = (arg5 % FUNC_801E8BF4_COLUMNS) * FUNC_801E8BF4_COLUMN_WIDTH + FUNC_801E8BF4_MARGIN;
    x = arg3 + xoff;
    yoff = (arg5 / FUNC_801E8BF4_COLUMNS) * FUNC_801E8BF4_ROW_HEIGHT + FUNC_801E8BF4_MARGIN;
    y = arg4 + yoff;
    return MenuDrawPortrait(g_gameState.chars[member].characterId, arg1, arg2, x, y, color);
}

static void *func_801E6C68(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 i;

    arg3 += 192;
    arg4 += 56;
    for (i = 0; i < 8; i++) {
        arg2 = func_801E6B6C(arg0, arg1, arg2, arg3, arg4, i);
    }
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 170;
    cfg->windowBackgroundRect.h = 120;
    return DrawMenuWindow(arg1, arg2, 0x1000, g_menuTint[MENU_TINT_NORMAL]);
}

void *func_801E6D34(s32 value, void *ot, SPRT *prim, s32 x, s32 y, u32 color) {
    u8 *str = func_801F6AFC(0x12);

    prim = func_801F0FEC(ot, prim, x, y, str, color);
    x += 0x33;
    return drawNumberMenuTint(ot, prim, (y << 16) | (x & 0xFFFF), value, color);
}

static void *func_801E6DDC(func_801E7584_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg;
    CharMenuInfo *info;
    CharacterData *character;
    s32 member;
    s32 color;
    s32 x;
    s32 y;

    member = func_801E59AC(arg0);
    arg3 += 192;
    arg4 += 176;
    cfg = &g_menuDisplayCfg;
    if (member != INVALID_ID) {
        x = arg3 + 8;
        y = arg4 + 8;
        info = &g_charMenuInfo[member];
        character = &g_gameState.chars[member];
        color = func_801F3FB4(info->statusFlags);
        arg2 = func_801F3994(getCharName(character->characterId), arg1, arg2, x, y, color);
        x += 106;
        arg2 = func_801E6D34(info->currentLevel, arg1, arg2, x, y, color);
        x = arg3 + 8;
        y = arg4 + 24;
        arg2 = func_801F3CE0(info->currentHp, info->maxHp, arg1, arg2, x, y, color);
    }
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 170;
    cfg->windowBackgroundRect.h = 40;
    return DrawMenuWindow(arg1, arg2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E6F54(P_TAG *arg0, TSPRT *arg1, s32 arg2, s32 arg3, CharMenuInfo *arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 color = g_menuTint[MENU_TINT_NORMAL];
    s32 i;
    s32 yOff;
    s32 white = DIALOG_COLOR_WHITE;

    arg2 += 200;
    arg3 += 152;
    for (i = 0, yOff = 7; i < CHAR_ABILITY_SLOT_COUNT; i++) {
        u8 abilityId = arg4->abilities[i].id;

        if (abilityId != 0) {
            s32 curY = arg3 + yOff;
            u8 *name;

            arg1 = drawIcon(arg0, arg1, arg4->abilities[i].category, arg2 + 10, curY - 2, color);
            name = getAbilityName(abilityId);
            arg1 = func_801F0FEC(arg0, arg1, arg2 + 24, curY, name, white);
        }
        yOff += 13;
    }
    cfg->iconType = ICON_ABILITY;
    cfg->windowBackgroundRect.w = 154;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.y = arg3;
    cfg->windowBackgroundRect.h = 64;
    return DrawMenuWindow(arg0, arg1, 0x1000, color);
}

static TSPRT *func_801E708C(P_TAG *arg0, TSPRT *arg1, s32 arg2, s32 arg3, u16 arg4) {
    s32 i;
    s32 x;
    s32 y;
    s32 colour;
    s32 left;
    s32 top;
    s32 rowOffset;

    // left, top and rowOffset are kept apart because the compiler otherwise folds the
    // row margin into FUNC_801E708C_Y and the match is lost.
    left = arg2 + FUNC_801E708C_X;
    top = arg3 + FUNC_801E708C_Y;
    for (i = 0; i < FUNC_801E708C_SLOTS; i++) {
        if ((arg4 >> i) & 1) {
            x = left + (i % FUNC_801E708C_COLUMNS) * FUNC_801E708C_COLUMN_WIDTH;
            rowOffset = (i / FUNC_801E708C_COLUMNS) * FUNC_801E708C_ROW_HEIGHT + FUNC_801E708C_ROW_MARGIN;
            y = top + rowOffset;
            colour = (func_801F2240(i) & FUNC_801F2240_FLAG_1) ? FUNC_801E708C_COLOUR_1 : FUNC_801E708C_COLOUR_7;
            arg1 = drawDecodedText(arg0, arg1, x, y, getMagicNamePtr(i + FUNC_801E708C_MAGIC_BASE), colour);
        }
    }
    return arg1;
}

void *func_801E71A0(P_TAG *arg0, TSPRT *arg1, s32 arg2, s32 arg3, s32 arg4) {
    CharacterData *chr;
    CharMenuInfo *info;
    void *prim;

    chr = &g_gameState.chars[arg4];
    info = &g_charMenuInfo[arg4];
    prim = func_801F64A4(arg0, arg1, arg2, arg3, chr, info, 1);
    prim = func_801F6234(arg0, prim, arg2 + 0xD0, arg3 + 0x39, info->statusFlags);
    prim = func_801F605C(arg0, prim, arg2 + 0x10E, arg3 + 0x38, info);
    prim = func_801F66B0(arg0, prim, arg2, arg3, D_801E9702);
    prim = func_801E6F54(arg0, prim, arg2, arg3, info);
    return func_801E708C(arg0, prim, arg2, arg3, chr->junctedGfs);
}

/**
 * @brief Render party member display with position and graphics lookup.
 *
 * Calls func_801E5954(7) to get a graphics source, then calls func_801F4274
 * with position parameters, the graphics result, and fixed size constants.
 *
 * @param a0 Unused
 * @param a1 X position
 * @param a2 Y position
 */
void *func_801E72BC(func_801E7584_arg0 *a0, void *a1, void *a2) {
    u8 *result = func_801E5954(7);

    return func_801F4274(a1, a2, result, 0xC0, 0x6B, 0x1000);
}

static void *func_801E7318(func_801E7584_arg0 *arg0, void *arg1, void *arg2) {
    s32 x = 0; // the match is lost when literal zeros are passed instead of x and y
    s32 y = 0;
    s32 member;

    func_801F1AFC();
    setMenuBrightness(arg0->unk26);
    arg2 = func_801E6948(arg0, arg1, func_801E6898(arg0, arg1, arg2, x, y), x, y);
    if (arg0->unk3E != 0) {
        arg2 = func_801E72BC(arg0, arg1, arg2);
    }
    if (arg0->unk3F != INVALID_ID) {
        arg2 = func_801F6FE4(arg1, arg2, 1, ONE);
    }
    if (arg0->unk3A != 0) {
        setMenuBrightness(arg0->unk26 * arg0->unk3A / ONE);
        arg2 = func_801E6AA0(arg0, arg1, arg2, x, y);
        arg2 = func_801E6C68(arg0, arg1, arg2, x, y);
        arg2 = func_801E6DDC(arg0, arg1, arg2, x, y);
    }
    if (arg0->unk3C != 0) {
        member = func_801E59AC(arg0);
        if (member != INVALID_ID) {
            setMenuBrightness(arg0->unk3C * arg0->unk26 / ONE);
            arg2 = func_801E71A0(arg1, arg2, x, y, member);
        }
    }
    func_801F1B10();
    return arg2;
}

/**
 * @brief Build bitmask of characters with specific status flag.
 *
 * For each of 8 character slots, checks if the input bitmask has the
 * character's bit set AND the character's status halfword at g_gameState.chars
 * (stride 152) has bit 2 set. Returns a combined bitmask.
 *
 * @param a0 Input character bitmask.
 * @return Filtered bitmask of characters matching the criteria.
 */
s32 func_801E74DC(s32 arg0) {
    s32 i;
    s32 bit;
    s32 result;
    CharacterData* charData;
    
    charData = g_gameState.chars;
    result = 0;
    
    for (i = 0; i < 8; i++) {
        bit = 1 << i;
        if ((arg0 & bit) && (charData->exists & 4)) {
            result |= bit;
        }
        
        charData++;
    } 
    
    return result;
}

/**
 * @brief Build bitmask of characters with alternate status flag.
 *
 * Same as func_801E74DC but checks bit 1 of the status halfword
 * instead of bit 2.
 *
 * @param a0 Input character bitmask.
 * @return Filtered bitmask of characters matching the criteria.
 */
s32 func_801E7530(s32 arg0) {
    s32 i;
    s32 bit;
    s32 result;
    CharacterData* charData;
    
    charData = g_gameState.chars;
    result = 0;
    
    for (i = 0; i < 8; i++) {
        bit = 1 << i;
        if ((arg0 & bit) && (charData->exists & 2)) {
            result |= bit;
        }
        
        charData++;
    } 
    
    return result;
}

// arg0 is never read, but both callers pass it.
void func_801E7584(u8 *arg0) {
    func_801E7584_arg0 *s0;
    s32 i;
    s32 j;
    s32 count;
    s32 bit;
    s32 bit2; // the match needs a separate temporary from bit here
    s32 mask;

    s0 = func_801F179C(func_801E5F94, func_801E7318);
    recalcPartyStats();
    func_801F0948(0);
    func_801F1DBC(7);
    if (s0 != NULL) {
        s0->unk24 = func_80036EC0();
        if ((func_801EFFD4() & D_801FA27B_FLAG_UNK2) || D_801E9540 != 0 ||
            func_801EFFB8() == MENU_PARTY_EXCHANGE) {
            s0->unk38 = FUNC_801E7584_ARG0_UNK38_3;
            s0->unk40 = 0;
        } else {
            s0->unk38 = FUNC_801E7584_ARG0_UNK38_2;
            s0->unk40 = 1;
        }
        s0->unk28 = func_801E74DC(s0->unk24);
        s0->unk2A = func_801E7530(s0->unk24);
        s0->unk2A |= s0->unk28;
        s0->unk20 = func_801E5980(s0->unk40 + 2);
        s0->unk3A = 4096;
        s0->unk41 = 0;
        s0->unk42 = 0;
        s0->unk43 = 0;
        s0->unk26 = 0;
        s0->unk4F = 0;
        s0->unk3C = 0;
        s0->unk3F = INVALID_ID;
        s0->unk3E = 0;
        for (i = 0; i < CHARACTER_COUNT; i++) {
            s0->unk47[i] = INVALID_ID;
        }
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            s0->unk44[i] = PARTY_SLOT_EMPTY;
        }
        mask = s0->unk24;
        s0->unk2C = 0;
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            s32 member = g_gameState.mainData.party.partyMembers[i];
            s0->unk44[i] = member;
            if (member != PARTY_SLOT_EMPTY) {
                bit = 1 << member;
                mask &= ~bit;
                s0->unk2C |= bit;
            }
        }
        count = 0;
        for (j = 0; j < CHARACTER_COUNT; j++) {
            bit2 = 1 << j;
            if (mask & bit2) {
                s0->unk47[count] = j;
                count++;
            }
        }
        s0->unk51 = count;
        func_801E5F94(s0, count, mask);
    }
    if (func_801EFFB8() == MENU_PARTY_EXCHANGE || func_801EFFB8() == MENU_JUNCTION_TUTORIAL) {
        func_801F5440();
        func_801F1DB0(PSX_NULLABLE(s0)->unk26);
        func_801F1DBC(MENU_UNK_35);
    }
}

/**
 * @brief Initialize party menu and conditionally reset cursor.
 *
 * Clears D_801E9540 flag, calls func_801EFFB8. If result is 1,
 * calls resetCardSlots(0) to reset cursor position. Then calls
 * func_801E7584 with the party context.
 *
 * @param a0 Party context pointer.
 */
void func_801E77AC(u8 *a0) {
    s32 result;
    D_801E9540 = 0;
    result = func_801EFFB8();
    if (result == 1) {
        resetCardSlots(0);
    }
    func_801E7584(a0);
}

/**
 * @brief Initialize party menu: set mode 0x35, configure display, enable flag.
 *
 * Sets up the party menu display by calling initialization functions,
 * configuring display areas, setting the active flag D_801E9540 to 1,
 * then entering the main party menu handler.
 *
 * @param a0 Menu context pointer
 */
void func_801E77F8(u8 *a0) {

    func_801F1DBC(MENU_UNK_35);
    func_801E2ABC(a0);
    func_801F1210(0x801D1000, 0x801CD000);
    D_801E9540 = 1;
    func_801E7584(a0);
}

/**
 * @brief Render party stat with computed y-position from character lookup.
 *
 * @param a0 Render context pointer.
 * @param a1 Character slot index.
 */
void func_801E7854(s32 a0, s32 a1) {
    s32 ctx = a0;
    s32 slot = a1;
    s32 v0 = func_801F0028();
    v0 = getBitRank(v0, slot);
    func_801F0A34(ctx, 0, 0x36, v0 * 50 + 0x4C);
}

void func_801E78BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 x;
    s32 y;

    if (arg1 == 0) {
        x = (arg3 % 4) * 38 + 0xD0;
        y = (arg3 / 4) * 55 + 0x4E;
    } else {
        x = 0x8E;
        arg2 = getBitRank(func_801F0028(), arg2);
        y = arg2 * 50 + 0x4C;
    }
    if (arg0 & 2) {
        x -= 4;
        y -= 4;
    }
    func_801F0A34(arg0 & 1, 0, x, y);
}

/**
 * @brief Render party member stat label at computed position.
 *
 * @param a0 Render context pointer.
 * @param a1 Party context pointer.
 */
void func_801E7990(s32 a0, func_801E8BF4_arg0 *a1) {
    s32 ctx = a0;
    func_801E8BF4_arg0 *party = a1;
    s16 buf[36];
    func_801F5984(D_801E9530, buf, 4);
    func_801F0A34(ctx, 0, buf[party->unk2E] + 0x32, 0xD);
}

/**
 * @brief Look up a party member attribute byte.
 *
 * If a1 is non-zero, returns the byte at a0[a2 + 0x38].
 * Otherwise returns the byte at a0[a3 + 0x3B].
 *
 * @param a0 Party data pointer.
 * @param a1 Attribute selector (0 = secondary, non-zero = primary).
 * @param a2 Primary attribute index.
 * @param a3 Secondary attribute index.
 * @return Attribute byte value.
 */
s32 func_801E79F8(func_801E8BF4_arg0 *a0, s32 a1, s32 a2, s32 a3) {
    if (a1 == 0) {
        return a0->unk3B[a3];
    }
    return a0->unk38[a2];
}

/**
 * @brief Call func_801E79F8 with party member attributes.
 *
 * If byte at a0+0x43 equals 3, passes attributes from offsets
 * 0x33, 0x37, 0x36. Otherwise passes from 0x32, 0x35, 0x34.
 *
 * @param a0 Party context pointer.
 */
s32 func_801E7A1C(func_801E8BF4_arg0 *a0) {
    s32 ret;

    if (a0->unk43 == 3) {
        ret = func_801E79F8(a0, a0->unk33, a0->unk37, a0->unk36);
    } else {
        ret = func_801E79F8(a0, a0->unk32, a0->unk35, a0->unk34);
    }
    return ret;
}

void func_801E7A6C(func_801E8BF4_arg0 *arg0) {
    // The compiled code only matches with the chars pointer and with battleParty walked in both loops.
    CharacterData *chars = g_gameState.chars;
    u8 *battleParty = g_gameState.battleParty;
    s32 i;
    s32 count;
    s32 member;
    u8 temp;

    chars[0].characterId = 0;
    g_gameState.mainData.partyLockFlag |= PARTY_LOCK_LOCKED;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        *battleParty++ = PARTY_SLOT_EMPTY;
        g_gameState.mainData.party.partyMembers[i] = PARTY_SLOT_EMPTY;
    }
    battleParty = g_gameState.battleParty;
    count = 0;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if ((func_801F0028() >> i) & 1) {
            member = arg0->unk38[i];
            if (member != INVALID_ID) {
                chars[member].characterId = i + CHAR_LAGUNA;
                g_gameState.mainData.party.partyMembers[count++] = member;
                *battleParty++ = i + CHAR_LAGUNA;
            }
        }
    }
    temp = g_gameState.mainData.party.partyMembers[1];
    g_gameState.mainData.party.partyMembers[1] = g_gameState.mainData.party.partyMembers[0];
    g_gameState.mainData.party.partyMembers[0] = temp;
    func_80036C74();
}

#ifdef NON_MATCHING
void func_801E7B9C(func_801E8BF4_arg0 *arg0) {
    u16 inputRepeat;
    u16 inputNew;
    s32 column;
    s32 row;
    s32 members;
    s32 index;
    s32 changed;
    u8 temp;

    inputRepeat = g_menuDisplayCfg.inputRepeat;
    inputNew = g_menuDisplayCfg.inputNew;
    switch (arg0->unk10) {
    case 0:
        arg0->unk43 = 0;
        arg0->unk32 = 0;
        arg0->unk10 = 1;
        break;
    case 1:
        arg0->unk26 += 0x100;
        if (arg0->unk26 >= 0x1000) {
            arg0->unk26 = 0x1000;
            arg0->unk10 = 2;
        }
        func_801E7990(0, arg0);
        func_801E78BC(1, arg0->unk32, arg0->unk35, arg0->unk34);
        break;
    case 2:
        arg0->unk43 = 1;
        arg0->unk10 = 3;
        // fallthrough
    case 3:
        if (arg0->unk32 == 0) {
            column = arg0->unk34 & 3;
            row = arg0->unk34 >> 2;
            if ((inputNew & PADLleft) && column == 0) {
                sendSpuCommand(1);
                arg0->unk32 = 1;
            } else if ((inputRepeat & PADLleft) && column > 0) {
                sendSpuCommand(1);
                column--;
            }
            if ((inputRepeat & PADLright) && column < 3) {
                sendSpuCommand(1);
                column++;
            }
            if ((inputRepeat & PADLup) && row > 0) {
                sendSpuCommand(1);
                row--;
            }
            if ((inputRepeat & PADLdown) && row <= 0) {
                sendSpuCommand(1);
                row++;
            }
            arg0->unk34 = column + row * 4;
        } else {
            members = func_801F0028();
            if (inputRepeat & PADLdown) {
                sendSpuCommand(1);
                arg0->unk35 = func_80035B28(members, arg0->unk35);
            }
            if (inputRepeat & PADLup) {
                sendSpuCommand(1);
                arg0->unk35 = func_80035B70(members, arg0->unk35);
            }
            if (inputNew & PADLright) {
                sendSpuCommand(1);
                arg0->unk32 = 0;
            }
        }
        func_801E7990(0, arg0);
        func_801E78BC(1, arg0->unk32, arg0->unk35, arg0->unk34);
        if (inputNew & PADRleft) {
            if (func_801E7A1C(arg0) != INVALID_ID) {
                sendSpuCommand(2);
                arg0->unk16 = 3;
                arg0->unk10 = 14;
            } else {
                sendSpuCommand(5);
            }
            break;
        }
        if (inputNew & PADRdown) {
            if (arg0->unk2E != 0) {
                if (func_801E79F8(arg0, arg0->unk32, arg0->unk35, arg0->unk34) != INVALID_ID) {
                    sendSpuCommand(2);
                    arg0->unk10 = 4;
                } else {
                    sendSpuCommand(5);
                }
            } else if (arg0->unk32 == 1 && arg0->unk35 == 0) {
                sendSpuCommand(5);
            } else {
                sendSpuCommand(2);
                arg0->unk10 = 6;
                break;
            }
        }
        if (inputNew & PADRup) {
            s32 slots = func_801F0028();
            s32 mask = STATUS_KO;
            s32 i;

            for (i = 0; i < PARTY_SLOT_COUNT; i++) {
                if (slots & (1 << i)) {
                    s32 slotMember = arg0->unk38[i];

                    if (slotMember == INVALID_ID) {
                        mask = STATUS_KO;
                        break;
                    }
                    mask &= g_gameState.chars[slotMember].statusFlags;
                }
            }
            if (mask != 0) {
                sendSpuCommand(5);
                arg0->unk10 = 10;
            } else {
                sendSpuCommand(3);
                arg0->unk10 = 8;
            }
        }
        break;
    case 4:
        arg0->unk43 = 3;
        arg0->unk33 = arg0->unk32;
        arg0->unk36 = arg0->unk34;
        arg0->unk37 = arg0->unk35;
        arg0->unk10 = 5;
        // fallthrough
    case 5:
        if (arg0->unk33 == 0) {
            column = arg0->unk36 & 3;
            row = arg0->unk36 >> 2;
            if ((inputNew & PADLleft) && column == 0) {
                sendSpuCommand(1);
                arg0->unk33 = 1;
            } else if ((inputRepeat & PADLleft) && column > 0) {
                sendSpuCommand(1);
                column--;
            }
            if ((inputRepeat & PADLright) && column < 3) {
                sendSpuCommand(1);
                column++;
            }
            if ((inputRepeat & PADLup) && row > 0) {
                sendSpuCommand(1);
                row--;
            }
            if ((inputRepeat & PADLdown) && row <= 0) {
                sendSpuCommand(1);
                row++;
            }
            arg0->unk36 = column + row * 4;
        } else {
            members = func_801F0028();
            if (inputRepeat & PADLdown) {
                sendSpuCommand(1);
                arg0->unk37 = func_80035B28(members, arg0->unk37);
            }
            if (inputRepeat & PADLup) {
                sendSpuCommand(1);
                arg0->unk37 = func_80035B70(members, arg0->unk37);
            }
            if (inputNew & PADLright) {
                sendSpuCommand(1);
                arg0->unk33 = 0;
            }
        }
        func_801E7990(0, arg0);
        func_801E78BC(2, arg0->unk32, arg0->unk35, arg0->unk34);
        func_801E78BC(1, arg0->unk33, arg0->unk37, arg0->unk36);
        if (inputNew & PADRleft) {
            if (func_801E7A1C(arg0) != INVALID_ID) {
                sendSpuCommand(2);
                arg0->unk16 = 5;
                arg0->unk10 = 14;
            } else {
                sendSpuCommand(5);
            }
        }
        if (inputNew & PADRdown) {
            s32 member = func_801E79F8(arg0, arg0->unk32, arg0->unk35, arg0->unk34);
            s32 otherMember = func_801E79F8(arg0, arg0->unk33, arg0->unk37, arg0->unk36);

            if (member == INVALID_ID || otherMember == INVALID_ID || member == otherMember) {
                sendSpuCommand(5);
            } else if (func_801E5CE8(member, otherMember) == INVALID_ID) {
                playSoundEffect(0x11);
                func_801E5DE4(member, otherMember);
                arg0->unk32 = arg0->unk33;
                arg0->unk35 = arg0->unk37;
                arg0->unk34 = arg0->unk36;
                arg0->unk10 = 2;
                break;
            } else {
                sendSpuCommand(2);
                arg0->unk10 = 12;
                break;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            arg0->unk10 = 2;
        }
        break;
    case 6:
        arg0->unk43 = 2;
        arg0->unk10 = 7;
        // fallthrough
    case 7:
        members = func_801F0028();
        if (inputRepeat & PADLdown) {
            sendSpuCommand(1);
            arg0->unk31 = func_80035B28(members, arg0->unk31);
        }
        if (inputRepeat & PADLup) {
            sendSpuCommand(1);
            arg0->unk31 = func_80035B70(members, arg0->unk31);
        }
        func_801E7990(0, arg0);
        func_801E78BC(0, arg0->unk32, arg0->unk35, arg0->unk34);
        func_801E7854(1, arg0->unk31);
        if (inputNew & PADRleft) {
            if (arg0->unk38[arg0->unk31] != INVALID_ID) {
                sendSpuCommand(2);
                arg0->unk16 = 7;
                arg0->unk10 = 14;
            } else {
                sendSpuCommand(5);
            }
        }
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            if (arg0->unk31 == 0) {
                sendSpuCommand(5);
            } else {
                sendSpuCommand(2);
                if (arg0->unk32 == 0) {
                    temp = arg0->unk38[arg0->unk31];
                    arg0->unk38[arg0->unk31] = arg0->unk3B[arg0->unk34];
                    arg0->unk3B[arg0->unk34] = temp;
                } else {
                    index = getBitRank(func_801F0028(), arg0->unk35);
                    temp = arg0->unk38[arg0->unk31];
                    arg0->unk38[arg0->unk31] = arg0->unk38[index];
                    arg0->unk38[index] = temp;
                }
                arg0->unk43 = 1;
                arg0->unk10 = 2;
                break;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            arg0->unk10 = 2;
        }
        break;
    case 8:
        arg0->unk10 = 9;
        func_801E7990(1, arg0);
        break;
    case 9:
        arg0->unk2E = func_801F76E0(inputRepeat, arg0->unk44, arg0->unk2E);
        arg0->unk20 = func_801E5980(D_801E9530[arg0->unk2E]);
        func_801E7990(1, arg0);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            arg0->unk10 = 2;
        } else if (inputNew & PADRup) {
            sendSpuCommand(3);
            arg0->unk10 = 22;
        }
        break;
    case 10:
        arg0->unk30 = 1;
        arg0->unk10 = 11;
        // fallthrough
    case 11:
        if (inputNew & (PADRup | PADRdown)) {
            arg0->unk30 = 0;
            func_801F7BEC(inputNew);
            arg0->unk10 = 3;
        }
        break;
    case 12:
        arg0->unk2F = 1;
        func_801F7148(func_801F6AFC(58), NULL, NULL, 88);
        arg0->unk10 = 13;
        // fallthrough
    case 13:
        arg0->unk2F = func_801F6768(inputRepeat, 2, arg0->unk2F);
        if (inputNew & PADRdown) {
            if (arg0->unk2F != 0) {
                sendSpuCommand(2);
                arg0->unk10 = 5;
            } else {
                s32 member = func_801E79F8(arg0, arg0->unk32, arg0->unk35, arg0->unk34);
                s32 otherMember = func_801E79F8(arg0, arg0->unk33, arg0->unk37, arg0->unk36);

                playSoundEffect(0x11);
                func_801E5DE4(member, otherMember);
                arg0->unk43 = 1;
                arg0->unk32 = arg0->unk33;
                arg0->unk35 = arg0->unk37;
                arg0->unk34 = arg0->unk36;
                arg0->unk10 = 3;
            }
            arg0->unk2F = INVALID_ID;
        } else {
            func_801F6F88(arg0->unk2F);
        }
        break;
    case 14:
        arg0->unk2C = 0;
        arg0->unk10 = 14;
        // fallthrough
    case 15:
        arg0->unk2A -= 0x200;
        if (arg0->unk2A <= 0) {
            arg0->unk2A = 0;
            func_801F537C(arg0->unk43 == 2 ? arg0->unk38[arg0->unk31] : func_801E7A1C(arg0), &D_801E9548);
            arg0->unk10 = 16;
        }
        func_801F0948(arg0->unk26);
        func_801E7990(0, arg0);
        func_801F0948(arg0->unk2A);
        switch (arg0->unk43) {
        case 2:
            func_801E78BC(0, arg0->unk32, arg0->unk35, arg0->unk34);
            func_801E7854(1, arg0->unk31);
            break;
        case 3:
            func_801E78BC(2, arg0->unk32, arg0->unk35, arg0->unk34);
            func_801E78BC(1, arg0->unk33, arg0->unk37, arg0->unk36);
            break;
        case 1:
            func_801E78BC(1, arg0->unk32, arg0->unk35, arg0->unk34);
            break;
        }
        break;
    case 16:
        arg0->unk2C += 0x200;
        if (arg0->unk2C >= 0x1000) {
            arg0->unk2C = 0x1000;
            arg0->unk10 = 17;
        }
        func_801F0948(arg0->unk26);
        func_801E7990(0, arg0);
        break;
    case 17:
        arg0->unk10 = 18;
        // fallthrough
    case 18:
        changed = 0;
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            changed = 1;
        } else if (inputNew & (PADRdown | PADRleft)) {
            sendSpuCommand(2);
            changed = 1;
        }
        if (changed) {
            arg0->unk10 = 19;
        }
        func_801F0948(arg0->unk26);
        func_801E7990(0, arg0);
        break;
    case 19:
        arg0->unk10 = 20;
        // fallthrough
    case 20:
        arg0->unk2C -= 0x200;
        if (arg0->unk2C <= 0) {
            arg0->unk2C = 0;
            arg0->unk10 = 21;
        }
        func_801F0948(arg0->unk26);
        func_801E7990(0, arg0);
        break;
    case 21:
        arg0->unk2A += 0x200;
        if (arg0->unk2A >= 0x1000) {
            arg0->unk2A = 0x1000;
            arg0->unk10 = arg0->unk16;
        }
        func_801F0948(arg0->unk26);
        func_801E7990(0, arg0);
        func_801F0948(arg0->unk2A);
        switch (arg0->unk43) {
        case 2:
            func_801E78BC(0, arg0->unk32, arg0->unk35, arg0->unk34);
            func_801E7854(1, arg0->unk31);
            break;
        case 3:
            func_801E78BC(2, arg0->unk32, arg0->unk35, arg0->unk34);
            func_801E78BC(1, arg0->unk33, arg0->unk37, arg0->unk36);
            break;
        case 1:
            func_801E78BC(1, arg0->unk32, arg0->unk35, arg0->unk34);
            break;
        }
        break;
    case 22:
        arg0->unk10 = 23;
        // fallthrough
    case 23:
        arg0->unk26 -= 0x100;
        if (arg0->unk26 <= 0) {
            arg0->unk26 = 0;
            func_801E7A6C(arg0);
            recalcPartyStats();
            func_801F18FC(&arg0->unk0);
            func_801F0BB0();
        }
        func_801E7990(1, arg0);
        break;
    }
    if (func_801EFFB8() == MENU_PARTY_JUNCTION) {
        func_801F1DB0(arg0->unk26);
    }
    func_801F0948(arg0->unk26);
}
#else
INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E7B9C);
#endif

/* Party slot coordinate tables */
static const s16 D_801E9528[4] = {2, 3, -1, 0};
static const s16 D_801E9530[4] = {1, 3, -1, 0};
static ST_D_801FAB98 D_801E9538[] = {
    {10, 13},
    {INVALID_ID, 0},
    {0, 0},
    {0, 0},
};

static void *func_801E88B4(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    u8 member;
    void *prim;

    member = arg0->unk44;
    arg3 += 24;
    arg4 += 10;
    prim = func_801F5A38(arg1, arg2, arg3 + 26, arg4 + 6, 4, D_801E9530, member);
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 244;
    cfg->windowBackgroundRect.h = 0x12;
    return DrawMenuWindow(arg1, prim, 0x1000, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E8964(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    arg2 = func_801F0FEC(arg1, arg2, arg3 + 40, arg4 + 38, arg0->unk20, 7);
    cfg->iconType = ICON_HELP;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3 + 30;
    cfg->windowBackgroundRect.y = arg4 + 29;
    cfg->windowBackgroundRect.w = 324;
    cfg->windowBackgroundRect.h = 26;
    return DrawMenuWindow(arg1, arg2, 0x1000, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E8A10(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 portrait;
    void *prim;
    s32 x;
    s32 y;

    x = arg3 + 0x18;
    y = arg4 + 8;
    prim = MenuDrawPortrait(arg5 + 8, arg1, arg2, x, y, g_menuTint[MENU_TINT_NORMAL]);
    portrait = arg0->unk38[arg5];
    if (portrait != INVALID_ID) {
        x = arg3 + 0x48;
        y = arg4 + 0x15;
        prim = drawIcon(arg1, prim, 0x43, x, y, g_menuTint[MENU_TINT_NORMAL]);
        x = arg3 + 0x70;
        y = arg4 + 8;
        prim = MenuDrawPortrait(portrait, arg1, prim, x, y, g_menuTint[MENU_TINT_NORMAL]);
    }
    return prim;
}

void *func_801E8AEC(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 i;
    s32 x;
    s32 y;

    arg3 += 24;
    arg4 += 56;
    x = arg3;
    y = arg4;
    for (i = 0; i < 3; i++) {
        if ((func_801F0028() >> i) & 1) {
            arg2 = func_801E8A10(arg0, arg1, arg2, x, y, i);
            y += 50;
        }
    }
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 168;
    cfg->windowBackgroundRect.h = 160;
    arg2 = DrawMenuWindow(arg1, arg2, 0x1000, g_menuTint[MENU_TINT_NORMAL]);
    return arg2;
}

void *func_801E8BF4(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 idx;
    s32 x;
    s32 y;
    s32 xoff;
    s32 yoff;

    idx = arg0->unk3B[arg5];
    if (idx == INVALID_ID) {
        return arg2;
    }
    xoff = (arg5 % FUNC_801E8BF4_COLUMNS) * FUNC_801E8BF4_COLUMN_WIDTH + FUNC_801E8BF4_MARGIN;
    x = arg3 + xoff;
    yoff = (arg5 / FUNC_801E8BF4_COLUMNS) * FUNC_801E8BF4_ROW_HEIGHT + FUNC_801E8BF4_MARGIN;
    y = arg4 + yoff;
    return MenuDrawPortrait(idx, arg1, arg2, x, y, g_menuTint[MENU_TINT_NORMAL]);
}

void *func_801E8C8C(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 i;

    arg3 += 192;
    arg4 += 56;
    for (i = 0; i < 8; i++) {
        arg2 = func_801E8BF4(arg0, arg1, arg2, arg3, arg4, i);
    }
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 170;
    cfg->windowBackgroundRect.h = 120;
    return DrawMenuWindow(arg1, arg2, 0x1000, g_menuTint[MENU_TINT_NORMAL]);
}

void *func_801E8D58(s32 arg0, void *arg1, SPRT *arg2, s32 arg3, s32 arg4, u32 arg5) {
    u8 *str = func_801F6AFC(18);

    arg2 = func_801F0FEC(arg1, arg2, arg3, arg4, str, arg5);
    arg3 += 51;
    return drawNumberMenuTint(arg1, arg2, (arg4 << 16) | (arg3 & 0xFFFF), arg0, arg5);
}

static void *func_801E8E00(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg;
    u8 text[256];
    CharMenuInfo *info;
    s32 x;
    s32 y;
    s32 member;
    s32 otherMember;
    s32 color;

    if (arg0->unk32 == 0) {
        member = arg0->unk3B[arg0->unk34];
    } else {
        member = arg0->unk38[getBitRank(func_801F0028(), arg0->unk35)];
    }
    if (arg0->unk43 == 3) {
        member = func_801E79F8(arg0, arg0->unk33, arg0->unk37, arg0->unk36);
    }
    cfg = &g_menuDisplayCfg;
    arg3 += 192;
    arg4 += 176;
    if (arg0->unk43 == 1 || arg0->unk43 == 3) {
        if (member != INVALID_ID) {
            info = &g_charMenuInfo[member];
            x = arg3 + 8;
            y = arg4 + 8;
            color = func_801F3FB4(info->statusFlags);
            arg2 = func_801F3994(getCharName(member), arg1, arg2, x, y, color);
            x += 106;
            arg2 = func_801E8D58(info->currentLevel, arg1, arg2, x, y, color);
            x = arg3 + 8;
            y = arg4 + 24;
            arg2 = func_801F3CE0(info->currentHp, info->maxHp, arg1, arg2, x, y, color);
        }
    }
    if (arg0->unk43 == 2) {
        x = arg3 + 8;
        y = arg4 + 8;
        color = DIALOG_COLOR_WHITE;
        CopyString(text, getCharName(arg0->unk31 + 8));
        otherMember = arg0->unk38[arg0->unk31];
        if (otherMember != INVALID_ID) {
            AppendString(text, func_801F6AFC(50));
            AppendString(text, getCharName(otherMember));
            AppendString(text, func_801F6AFC(51));
        }
        arg2 = func_801F0FEC(arg1, arg2, x, y, text, color);
    }
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 170;
    cfg->windowBackgroundRect.h = 40;
    arg2 = DrawMenuWindow(arg1, arg2, 0x1000, g_menuTint[MENU_TINT_NORMAL]);
    return arg2;
}

/**
 * @brief Render party member display with position and graphics lookup.
 *
 * Calls func_801E5954(8) to get a graphics source, then calls func_801F4274
 * with position parameters, the graphics result, and fixed size constants.
 *
 * @param a0 Unused
 * @param a1 X position
 * @param a2 Y position
 */
void *func_801E9074(func_801E8BF4_arg0 *a0, void *a1, void *a2) {
    u8 *result = func_801E5954(8);
    return func_801F4274(a1, a2, result, 0xC0, 0x6B, 0x1000);
}

void *func_801E90D0(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2) {
    s32 member;

    func_801F1AFC();
    setMenuBrightness(arg0->unk26);
    if (arg0->unk30 != 0) {
        arg2 = func_801E9074(arg0, arg1, arg2);
    }
    if (arg0->unk2F != 0xFF) {
        arg2 = func_801F6FE4(arg1, arg2, 1, 0x1000);
    }
    arg2 = func_801E8964(arg0, arg1, func_801E88B4(arg0, arg1, arg2, 0, 0), 0, 0);
    setMenuBrightness(arg0->unk26 * arg0->unk2A / 4096);
    if (arg0->unk2A != 0) {
        arg2 = func_801E8E00(arg0, arg1, func_801E8C8C(arg0, arg1, func_801E8AEC(arg0, arg1, arg2, 0, 0), 0, 0), 0, 0);
    }
    if (arg0->unk2C != 0) {
        if (arg0->unk43 == 2) {
            member = arg0->unk38[arg0->unk31];
        } else {
            member = func_801E7A1C(arg0);
        }
        if (member != 0xFF) {
            setMenuBrightness(arg0->unk2C * arg0->unk26 / 4096);
            arg2 = func_801E71A0(arg1, arg2, 0, 0, member);
        }
    }
    func_801F1B10();
    return arg2;
}

/**
 * @brief Build a bitmask of party-eligible characters.
 *
 * Iterates through all 8 character slots in g_gameState (stride 152).
 * For each character, checks bit 3 of the halfword at offset 0x524.
 * If set, the corresponding bit in the result mask is set.
 *
 * @return Bitmask where bit N is set if character N is party-eligible.
 */
u16 func_801E92B8(void) {
    u16 mask = 0;
    s32 i;

    for (i = 0; i < CHARACTER_COUNT; i++) {
        if (g_gameState.chars[i].exists & CHAR_FLAG_UNK08) {
            mask |= 1 << i;
        }
    }
    return mask;
}

void func_801E92FC(void) {
    func_801E8BF4_arg0 *work;
    s32 i;
    s32 mask;
    u8 *ptr;

    work = func_801F179C(func_801E7B9C, func_801E90D0);
    func_801F0948(0);
    resetCardSlots(1);
    g_gameState.mainData.partyLockFlag &= ~PARTY_LOCK_LOCKED;
    if (work != NULL) {
        work->unk2E = 0;
        work->unk44 = 3;
        work->unk26 = 0;
        work->unk20 = func_801E5980(D_801E9530[work->unk2E]);
        work->unk30 = 0;
        g_gameState.chars[0].characterId = 0;
        work->unk24 = func_801E92B8();
        mask = func_801F0028();
        work->unk2F = INVALID_ID;
        work->unk2A = 0x1000;
        work->unk2C = 0;
        work->unk31 = findNthSetBit(mask & (FUNC_801F0028_FLAG_2 | FUNC_801F0028_FLAG_4), 0);
        work->unk38[0] = 0;
        work->unk38[1] = INVALID_ID;
        work->unk38[2] = INVALID_ID;
        work->unk24 &= ~FUNC_801E8BF4_ARG0_UNK24_1;
        for (i = 0; i < 8; i++) {
            work->unk3B[i] = INVALID_ID;
        }
        ptr = work->unk3B;
        for (i = 0; i < 8; i++) {
            if ((work->unk24 >> i) & 1) {
                *ptr++ = i;
            }
        }
        func_801E7B9C(work);
    }
    if (func_801EFFB8() == MENU_PARTY_JUNCTION) {
        func_801F5440();
        func_801F1D34(D_801E9538);
        func_801F1DB0(PSX_NULLABLE(work)->unk26);
    }
}
