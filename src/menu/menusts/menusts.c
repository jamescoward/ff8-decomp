#include "common.h"
#include "memcard_utils.h"
#include "memlayout.h"
#include "snd_sfx.h"
#include "battle.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain2b.h"
#include "menumain3.h"
#include "menusts.h"
#include "numstr.h"
#include "party_stats.h"
#include "render.h"
#include "gamestate.h"
#include "kernel.h"
#include "ui/display.h"
#include "ui/icon.h"
#include "ui/font.h"
#include "game.h"
#include "ui/text.h"
#include "ui/window.h"
#include "battle_results/number.h"
#include "psxsdk/libetc.h"

#define D_801E9604_END 0xFF
#define D_801E95A8_END 0xFF
#define D_801E95CC_END 0xFF
#define D_801EA2B4_NONE 0xFF
#define SHOT_COUNT 8
#define FUNC_801E68A4_WINDOW_W 324
#define FUNC_801E68A4_WINDOW_H 26
#define FUNC_801E6B84_ROW_COUNT 16
#define FUNC_801E6B84_WINDOW_W 336
#define FUNC_801E6B84_WINDOW_H 119
#define FUNC_801E6C68_WINDOW_W 194
#define FUNC_801E6C68_WINDOW_H 61
#define FUNC_801E6C68_VALUE_X 54
#define FUNC_801E6C68_VALUE_Y 4
#define FUNC_801E6C68_PERCENT_X 24
#define FUNC_801E6EA0_WINDOW_W 194
#define FUNC_801E6EA0_WINDOW_H 100
#define FUNC_801E6EA0_VALUE_X 54
#define FUNC_801E6EA0_VALUE_Y 4
#define FUNC_801E6EA0_PERCENT_X 24
#define FUNC_801E7690_FINISHER_COUNT 4
#define FUNC_801E7D04_ROW_COUNT 10
#define FUNC_801E7D04_BUTTON_COUNT 5
#define FUNC_801E81B8_LINE_COLOR 0x402C2CFF // LINE_F2 code and colour in one word
#define FUNC_801E81B8_ROW_COUNT 8
#define SELPHIE_LIMIT_COUNT 6

static void *func_801E750C(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
static void func_801E5928(s32 arg0);
static void func_801E5D28(func_801E6254_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_801E62A8(func_801E6254_arg0 *arg0);
static void *func_801E8CE4(func_801E6254_arg0 *arg0, void *arg1, void *arg2);
// Lives in the overlay loaded at 0x801E2800 under this one, which isn't in this overlay's symbol
// chain, so no header this file includes declares it.
void func_801E2ABC(MenuParentCtx *arg0);
static void func_801E61B0(func_801E6254_arg0 *arg0, s32 arg1, s32 arg2);
static void func_801E6254(func_801E6254_arg0 *arg0);
static void *func_801E68A4(void *arg0, void *arg1, s32 arg2, s32 arg3, u8 *arg4);
static void *func_801E811C(void *arg0, void *arg1, s32 arg2, s32 arg3);
// Only this file uses these two, but the pointer table in the rodata still in asm needs global symbols to link.
void *func_801E81B8(func_801E6254_arg0 *arg0, void *arg1, LINE_F2 *arg2, s32 arg3, s32 arg4, s32 arg5);
void *func_801E8598(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
static void *func_801E69E4(func_801E6254_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
static void *func_801E6B84(func_801E6254_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
static void *func_801E8A08(void *arg0, void *arg1, s32 arg2, s32 arg3, BattleCharData *arg4);

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
} D_801E954CEntry;

#define D_801E954C_ENTRY_UNK2_FLAG_1 0x1
#define D_801E954C_ENTRY_UNK2_FLAG_10 0x10
#define D_801E954C_ENTRY_UNK2_FLAG_20 0x20
#define D_801E954C_END 0xFFFF

extern D_801E954CEntry D_801E954C[];

typedef struct {
    /** 0x00 */ u8 *unk0[2];
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u8 padA[2];
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u8 *(*unk1C)(s32);
} D_801EA294Struct;

extern D_801EA294Struct D_801EA294;
extern u8 D_801EA2B4[];

/** @brief Look up value from g_menuEasingTable table by dividing input by 64. */
s32 func_801E5800(s32 a0) {
    return g_menuEasingTable[a0 / 64];
}

/**
 * @brief Look up status display type byte.
 *
 * @param index Status entry index.
 * @return Type byte.
 */
s32 func_801E582C(s32 index) {
    MenustsStatusEntry *entry = D_801E9964;
    entry += index;
    return entry->type;
}

/**
 * @brief Compute status display x-position.
 *
 * @param index Status entry index.
 * @return Computed address.
 */
u8 *func_801E5848(s32 index) {
    MenustsStatusEntry *entry = D_801E9964;
    u8 *coordBase = D_801E99AC;
    entry += index;
    return coordBase + entry->xOff;
}

/**
 * @brief Compute status display y-position.
 *
 * @param index Status entry index.
 * @return Computed address.
 */
u8 *func_801E586C(s32 index) {
    MenustsStatusEntry *entry = D_801E9964;
    u8 *coordBase = D_801E99AC;
    entry += index;
    return coordBase + entry->yOff;
}

/**
 * @brief Wrapper that calls getMagicNamePtr with @p a0 offset by 0x33.
 */
u8 * func_801E5890(s32 a0) {
    return getMagicNamePtr(a0 + 0x33);
}

/**
 * @brief Wrapper that calls getSpellDesc with @p a0 offset by 0x33.
 */
u8 *func_801E58B0(s32 a0) {
    return getSpellDesc(a0 + 0x33);
}

/** @brief Look up string @p a0 in menu text category 7. */
u8 *func_801E58D0(s32 a0) {
    return func_801F08D4(1, 7, a0, 0);
}

/** @brief Look up string @p a0 in menu text category 7, with the last flag set. */
u8 *func_801E58FC(s32 a0) {
    return func_801F08D4(1, 7, a0, 1);
}

static void func_801E5928(s32 arg0) {
    u8 *(*desc)(s32);
    s32 count;
    s32 type;
    s32 mask;
    s32 unkE;
    s32 unk10;
    s32 unk12;
    s32 unk9;
    s32 unk14;
    s32 unk16;
    s32 unk18;
    s32 unk1A;
    u8 *text0;
    u8 *text1;
    u8 *list;
    s32 i;
    s32 end;
    s32 width;
    s32 bit; // testing mask & (1 << n) directly compiles differently
    s32 n; // the match needs a counter of its own here, not i
    s32 weaponId;
    s32 known;
    s32 completed;
    D_801EA294Struct *cfg;

    cfg = &D_801EA294;
    text0 = NULL;
    text1 = NULL;
    count = 0;
    arg0 = g_gameState.chars[arg0].characterId; // the match needs the ID kept in the parameter
    // As in the original, most cases leave some of the values stored at the end unset.
    switch (arg0) {
    case 0:
        desc = getRenzokukenFinisherDesc;
        type = 0;
        unk14 = 48;
        unk16 = 164;
        unk18 = 160;
        unk1A = 16;
        unkE = 48;
        unk10 = 125;
        count = 4;
        unk12 = 2;
        unk9 = 17;
        weaponId = g_gameState.chars[0].weaponId;
        mask = g_kernel.weapons[weaponId].renzokukenFinishers;
        text0 = func_801E58FC(8);
        text1 = func_801E58FC(15);
        break;
    case 1:
        mask = g_gameState.mainData.limitBreaks.zellLimits;
        desc = getDuelDesc;
        type = 1;
        unk14 = 49;
        unk16 = 82;
        unk18 = 0;
        unk1A = 13;
        unkE = 48;
        unk10 = 60;
        count = 1;
        unk12 = 1;
        unk9 = 0;
        text0 = func_801E58FC(9);
        text1 = NULL;
        break;
    case 2:
        mask = g_gameState.mainData.limitBreaks.irvineLimits;
        desc = getShotDesc;
        type = 2;
        unk14 = 49;
        unk16 = 104;
        unk18 = 0;
        unk1A = 13;
        break;
    case 3:
        mask = g_gameState.mainData.limitBreaks.quistisLimits;
        desc = getBlueMagicDesc;
        type = 3;
        unk14 = 50;
        unk16 = 105;
        unk18 = 180;
        unk1A = 13;
        break;
    case 4:
        width = getFirstLineWidth(func_801E5848(8));
        completed = g_gameState.mainData.limitBreaks.angeloCompleted;
        known = g_gameState.mainData.limitBreaks.angeloKnown;
        desc = func_801E586C;
        mask = known | completed;
        if (g_gameState.chars[4].statusFlags & CHAR_STATUS_UNK80) {
            type = 2;
            mask = 0x100;
            unk14 = 50;
            unk16 = 196;
            unk1A = 13;
        } else {
            type = 2;
            unk14 = 132;
            unk16 = 106;
            unkE = (104 - width) / 2 + 40;
            unk10 = 187;
            unk1A = 13;
        }
        break;
    case 5:
        mask = g_gameState.mainData.limitBreaks.selphieLimits;
        desc = func_801E58B0;
        type = 3;
        unk14 = 49;
        unk16 = 169;
        unk18 = 160;
        unk1A = 13;
        break;
    case 6:
        mask = 0;
        for (i = D_801E9604[arg0].unk0, end = D_801E9604[arg0].unk1; i <= end; i++) {
            mask |= 1 << i;
        }
        desc = getTempLimitBreakDesc;
        type = 2;
        unk14 = 50;
        unk16 = 196;
        unk18 = 0;
        unk1A = 13;
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        mask = 0;
        for (i = D_801E9604[arg0].unk0, end = D_801E9604[arg0].unk1; i <= end; i++) {
            mask |= 1 << i;
        }
        desc = getTempLimitBreakDesc;
        type = 2;
        unk14 = 50;
        unk16 = 196;
        unk18 = 0;
        unk1A = 13;
        break;
    }
    list = D_801EA2B4;
    for (n = 0; n < 32; n++) {
        bit = 1 << n;
        if (mask & bit) {
            *list++ = n;
            count++;
        }
    }
    for (; n < 64; n++) {
        *list++ = D_801EA2B4_NONE;
    }
    cfg->unk8 = arg0;
    cfg->unkC = type;
    cfg->unkD = count;
    cfg->unkE = unkE;
    cfg->unk10 = unk10;
    cfg->unk9 = unk9;
    cfg->unk12 = unk12;
    cfg->unk14 = unk14;
    cfg->unk16 = unk16;
    cfg->unk18 = unk18;
    cfg->unk1A = unk1A;
    cfg->unk1C = desc;
    cfg->unk0[0] = text0;
    cfg->unk0[1] = text1;
}

static void func_801E5D28(func_801E6254_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 charId;
    s32 pos;
    s32 col;
    s32 row;
    s32 count;
    s32 prev;
    s32 flag;
    s32 next;
    s32 canMove;
    s32 isToggle;
    s32 adjust;
    s32 mask;
    s32 x;
    s32 y;
    s32 id;
    u8 *(*getDesc)(s32);
    D_801EA294Struct *cfg;

    charId = g_gameState.chars[arg0->unk36].characterId;
    cfg = &D_801EA294;
    if (cfg->unkD == 0) {
        return;
    }
    canMove = 0;
    isToggle = 0;
    adjust = 0;
    mask = 0;
    pos = arg0->unk41[charId];
    switch (cfg->unkC) {
    case 0:
        adjust = 1;
    case 3:
        col = pos % 2;
        row = pos / 2;
        canMove = 1;
        count = (cfg->unkD + 1) / 2;
        break;
    case 1:
        mask = FIELD_D20_FLAG_2;
        adjust = 1;
    case 2:
        col = 0;
        row = pos;
        count = cfg->unkD;
        break;
    }
    if (arg1 & PADLup) {
        prev = row;
        row--;
        if (row < 0) {
            row = count - 1;
        }
        if (prev != row) {
            sendSpuCommand(1);
        }
    } else if (arg1 & PADLdown) {
        next = row;
        row++;
        if (row >= count) {
            row = 0;
        }
        if (next != row) {
            sendSpuCommand(1);
        }
    }
    if (row < 2 && cfg->unkC == 0) {
        canMove = 1;
        if (row != 0) {
            mask = FIELD_D20_FLAG_8000;
            // The temporary is needed for the match.
            flag = g_gameState.mainData.fieldD20 & FIELD_D20_FLAG_1;
            canMove = !flag;
        } else {
            mask = FIELD_D20_FLAG_1;
        }
        isToggle = 1;
    }
    if (row == 0 && cfg->unkC == 1) {
        isToggle = 1;
        canMove = 1;
    }
    if (arg1 & PADLleft) {
        if (canMove == 1) {
            if (isToggle) {
                if (!(g_gameState.mainData.fieldD20 & mask)) {
                    sendSpuCommand(1);
                    g_gameState.mainData.fieldD20 |= mask;
                }
            } else if (col != 0) {
                sendSpuCommand(1);
                col = 0;
            }
        }
    } else if (arg1 & PADLright) {
        if (canMove == 1) {
            if (isToggle) {
                if (g_gameState.mainData.fieldD20 & mask) {
                    sendSpuCommand(1);
                    g_gameState.mainData.fieldD20 &= ~mask;
                }
            } else if (col == 0) {
                sendSpuCommand(1);
                col = 1;
            }
        }
    }
    if (isToggle) {
        x = cfg->unkE;
        y = cfg->unk10 + row * cfg->unk9;
        col = 0;
        arg0->unk24 = cfg->unk0[row];
    } else {
        x = cfg->unk14 + col * cfg->unk18;
        y = cfg->unk16 + row * cfg->unk1A;
        if (adjust) {
            y -= cfg->unk1A * cfg->unk12;
        }
    }
    adjust = 0;
    switch (cfg->unkC) {
    case 0:
        adjust = -4;
    case 3:
        pos = col + row * 2;
        break;
    case 1:
        adjust = -1;
    case 2:
        pos = row;
        break;
    }
    arg0->unk41[charId] = pos;
    if (!isToggle) {
        getDesc = cfg->unk1C;
        if (pos + adjust >= 0) {
            id = D_801EA2B4[pos + adjust];
        } else {
            id = row;
        }
        if (id != D_801EA2B4_NONE) {
            arg0->unk24 = getDesc(id);
        } else {
            arg0->unk24 = NULL;
        }
    }
    func_801F0994(0, x + arg3, y);
    if (arg0->unk36 == 4 && (arg2 & PADRdown)) {
        sendSpuCommand(2);
        arg0->unk3A = findNthSetBit(g_gameState.mainData.limitBreaks.angeloCompleted | g_gameState.mainData.limitBreaks.angeloKnown, row);
        arg0->unk3C = 1;
    }
}

static void func_801E61B0(func_801E6254_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 v;

    v = func_801E5800(ONE - arg0->unk2E[3]) * 384 / ONE;
    g_gameState.mainData.fieldD20 ^= FIELD_D20_FLAG_8000;
    func_801E5D28(arg0, arg1, arg2, -v);
    g_gameState.mainData.fieldD20 ^= FIELD_D20_FLAG_8000;
}

static void func_801E6254(func_801E6254_arg0 *arg0) {
    s32 i;
    s32 v;
    s32 clamped;

    for (i = 0; i < 4; i++) {
        // Reading unk2E[i] before the test, even when it gets thrown away, is needed for the match.
        v = arg0->unk2E[i];
        v = (arg0->unk39 == i) ? v + 170 : 0;
        if (v >= 0) {
            if (v <= ONE) {
                clamped = v;
            } else {
                clamped = ONE;
            }
        } else {
            clamped = 0;
        }
        arg0->unk2E[i] = clamped;
    }
}

s32 func_801E62A8(func_801E6254_arg0 *arg0) {
    u16 inputRepeat;
    u16 inputNew;
    u16 *state;
    u16 step;

    inputRepeat = g_menuDisplayCfg.inputRepeat;
    inputNew = g_menuDisplayCfg.inputNew;
    if (D_801EA28D != 0 && func_801F1200() != 0 && arg0->unk10 != 0xB) {
        arg0->unk10 = 0xB;
    }
    state = &arg0->unk10;
    step = arg0->unk10;
// A while (1) loop here moves loads out of the switch and breaks the match.
next:
    switch (step) {
    case 0:
        func_801F537C(arg0->unk36, &D_801E9EE4);
        *state = 1;
        break;
    case 1:
        arg0->unk2A += 0x100;
        if (arg0->unk2A >= 0x1000) {
            arg0->unk2A = 0x1000;
            *state = 2;
        }
        break;
    case 2:
        *state = 3;
        break;
    case 3:
        func_801E6254(arg0);
        if (inputNew & PADRup) {
            if (arg0->unk39 == 3 && arg0->unk36 == 4) {
                if (((g_gameState.mainData.limitBreaks.angeloCompleted >> arg0->unk3A) & 1) && arg0->unk3C != 0) {
                    sendSpuCommand(3);
                    step = 8;
                    goto next;
                }
                g_gameState.mainData.party.trickLearning = arg0->unk3A;
            }
            sendSpuCommand(3);
            if (arg0->unk39 != 0) {
                arg0->unk39 = 0;
            } else {
                *state = 0xA;
            }
        }
        if ((inputRepeat & PADRdown) && arg0->unk2C == 0 && arg0->unk39 != 3) {
            sendSpuCommand(2);
            arg0->unk39++;
            if (arg0->unk39 == 3) {
                func_801E5928(arg0->unk36);
            }
            if (arg0->unk39 >= 4) {
                arg0->unk39 = 0;
            }
        }
        if ((inputNew & PADRleft) && arg0->unk2C == 0 && arg0->unk39 != 3) {
            sendSpuCommand(2);
            func_801E5928(arg0->unk36);
            arg0->unk39 = 3;
        }
        if (arg0->unk39 == 3 && arg0->unk3B < 0) {
            func_801E61B0(arg0, inputRepeat, inputNew);
        }
        if (arg0->unk39 == 0) {
            if ((inputNew & PADL1) && arg0->unk20->unk23 >= 2) {
                *state = 4;
            }
            if ((inputNew & PADR1) && arg0->unk20->unk23 >= 2) {
                *state = 6;
            }
        }
        break;
    case 4:
        sendSpuCommand(1);
        arg0->unk37 = arg0->unk36;
        arg0->unk36 = func_801F565C(arg0->unk36, arg0->unk20->param);
        D_801EA0B4 = D_801E9EE4;
        func_801F537C(arg0->unk36, &D_801E9EE4);
        arg0->unk2C = -0xF80;
        *state = 5;
        break;
    case 5:
        arg0->unk2C += 0x80;
        if (arg0->unk2C >= 0) {
            arg0->unk2C = 0;
            *state = 3;
        }
        if (inputNew & PADL1) {
            *state = 4;
        }
        if (inputNew & PADR1) {
            *state = 6;
        }
        break;
    case 6:
        sendSpuCommand(1);
        arg0->unk37 = arg0->unk36;
        arg0->unk36 = func_801F56E4(arg0->unk36, arg0->unk20->param);
        D_801EA0B4 = D_801E9EE4;
        func_801F537C(arg0->unk36, &D_801E9EE4);
        arg0->unk2C = 0xF80;
        *state = 7;
        break;
    case 7:
        arg0->unk2C -= 0x80;
        if (arg0->unk2C <= 0) {
            arg0->unk2C = 0;
            *state = 3;
        }
        if (inputNew & PADL1) {
            *state = 4;
        }
        if (inputNew & PADR1) {
            *state = 6;
        }
        break;
    case 8:
        func_801F728C(func_801E58D0(0x10), 0x68);
        arg0->unk3B = 1;
        *state = 9;
        break;
    case 9:
        arg0->unk3B = func_801F6768(inputRepeat, 2, arg0->unk3B);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            if (arg0->unk3B != 0) {
                arg0->unk3B = -1;
            } else {
                arg0->unk3B = -1;
                g_gameState.mainData.party.trickLearning = arg0->unk3A;
                arg0->unk39 = 0;
                arg0->unk3C = 0;
            }
            *state = 3;
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            arg0->unk3B = -1;
            *state = 3;
        }
        if (arg0->unk3B >= 0) {
            func_801F6F88(arg0->unk3B);
        }
        break;
    case 10:
        *state = 0xB;
        break;
    case 11:
        arg0->unk2A -= 0x100;
        if (arg0->unk2A == 0) {
            arg0->unk2A = 0;
            func_801F18FC(&arg0->unk00);
            func_801F0BB0();
            *state = 2;
        }
        break;
    }
    // One shared body for the three cases doesn't match.
    switch (arg0->unk39) {
    case 0:
        arg0->unk24 = NULL;
        break;
    case 1:
        arg0->unk24 = NULL;
        break;
    case 2:
        arg0->unk24 = NULL;
        break;
    }
    if (D_801EA28D != 0) {
        func_801F0948(arg0->unk2A);
        func_801F1DB0(arg0->unk2A);
    }
    return 1;
}

static void *func_801E68A4(void *arg0, void *arg1, s32 arg2, s32 arg3, u8 *arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    u8 buf[128];
    void *result = arg1;
    s32 x;
    s32 y;

    if (arg4 != NULL) {
        x = arg2 + 10;
        y = arg3 + 9;
        decodeMessage(arg4, buf, -1);
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
        result = (void *)func_801F0FEC(arg0, result, x, y, buf, DIALOG_COLOR_WHITE);
    }
    cfg->iconType = ICON_HELP;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.w = FUNC_801E68A4_WINDOW_W;
    cfg->windowBackgroundRect.y = arg3;
    cfg->windowBackgroundRect.h = FUNC_801E68A4_WINDOW_H;
    return DrawMenuWindow(arg0, result, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/**
 * @brief Configure and draw a status menu panel border.
 *
 * Sets up g_menuDisplayCfg with no icon, position from a2/a3,
 * fixed size (0xF4 x 0x12), then draws via DrawMenuWindow.
 *
 * @param a0 Display list pointer
 * @param a1 OT pointer
 * @param a2 X position
 * @param a3 Y position
 */
void * func_801E6994(void *a0, void *a1, s16 a2, s16 a3) {

    s32 cfg = (s32)&g_menuDisplayCfg;

    *(u8 *)(cfg + 0x10) = 0;
    *(u8 *)(cfg + 0x11) = 0;
    *(s16 *)cfg = a2;
    *(s16 *)(cfg + 0x4) = 0xF4;
    *(s16 *)(cfg + 0x6) = 0x12;
    *(s16 *)(cfg + 0x2) = a3;
    return DrawMenuWindow(a0, a1, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E69E4(func_801E6254_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    GfSaveData *gf = &g_gameState.gfs[arg5];
    CharacterData *character;
    s32 color;
    u8 *name;
    s32 x; // passing arg3 and arg4 directly instead of x and y does not match
    s32 y;

    if (!(gf->exists & GF_EXISTS)) {
        return arg2;
    }
    character = &g_gameState.chars[arg0->unk36];
    color = func_801F3FB4(func_801F2240(arg5));
    arg3 += arg5 / 8 * 160;
    arg4 += arg5 % 8 * 13;
    name = getMagicNamePtr(arg5 + 64);
    x = arg3;
    y = arg4;
    arg2 = func_801F0FEC(arg1, arg2, x, y, name, color);
    if ((character->junctedGfs >> arg5) & 1) {
        x -= 10;
        arg2 = drawIcon(arg1, arg2, ICON_JUNCTION_MARK, x, y, g_menuTint[MENU_TINT_NORMAL]);
    }
    x = arg3 + 101;
    y = arg4 + 3;
    return func_801F4EA8(arg1, arg2, x, y, character->gfCompatibility[arg5]);
}

static void *func_801E6B84(func_801E6254_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 x = arg3 + 26;
    s32 i;

    for (i = 0; i < FUNC_801E6B84_ROW_COUNT; i++) {
        arg2 = func_801E69E4(arg0, arg1, arg2, x, arg4 + 9, i);
    }
    cfg->iconType = ICON_GF;
    cfg->windowBackgroundRect.w = FUNC_801E6B84_WINDOW_W;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.h = FUNC_801E6B84_WINDOW_H;
    return DrawMenuWindow(arg1, arg2, arg5, g_menuTint[MENU_TINT_NORMAL]);
}

void *func_801E6C68(void *displayList, void *ot, s32 x, s32 y, s32 mode) {
    u8 strBuf[16];
    StatusEntry *entry = D_801E95A8;
    s32 i = 0;
    s32 digitBase = g_numberFormat.digits[0];
    s32 entryX;
    s32 entryY;
    s32 value;
    s32 color;
    MenuDisplayConfig *cfgPtr;
    u8 *bgBuf;
    u8 *strBuf2;

    cfgPtr = &g_menuDisplayCfg;
    bgBuf = func_801F6AFC(20);

    // Testing the terminator in the while condition doesn't match.
    while (1) {
        if (entry->statusId == D_801E95A8_END) {
            break;
        }
        entryX = x + entry->unk2;
        entryY = y + entry->unk3;
        ot = drawIcon(displayList, ot, entry->statusId, entryX, entryY, g_menuTint[MENU_TINT_NORMAL]);
        value = D_801E9EE4.elemResistances[i];
        intToDecStringShort(func_801F510C(value), strBuf, digitBase);
        strBuf2 = &strBuf[2];
        replaceLeadingZeros(strBuf2, 2, digitBase, *getMenuString(11));
        // Set before the test for the match.
        color = 7;
        if (func_801F5144(value) != 0) {
            ot = drawIcon(displayList, ot, ICON_GREEN_STAR, entryX + 18, entryY, g_menuTint[MENU_TINT_NORMAL]);
        }
        entryX += FUNC_801E6C68_VALUE_X;
        entryY += FUNC_801E6C68_VALUE_Y;
        ot = func_8002C56C(displayList, func_8002C56C(displayList, ot, entryX, entryY, strBuf2, color), entryX + FUNC_801E6C68_PERCENT_X, entryY + 1, bgBuf, color);
        i++;
        entry++;
    }

    if (GetGameVersion() == VERSION_SPAIN) {
        cfgPtr->iconType = ICON_TITLE_ELEMENTAL_DEFENSE_ES;
    } else {
        cfgPtr->iconType = ICON_TITLE_ELEMENTAL_DEFENSE;
    }
    cfgPtr->iconSubType = 0;
    cfgPtr->windowBackgroundRect.x = x;
    cfgPtr->windowBackgroundRect.y = y;
    cfgPtr->windowBackgroundRect.w = FUNC_801E6C68_WINDOW_W;
    cfgPtr->windowBackgroundRect.h = FUNC_801E6C68_WINDOW_H;
    return DrawMenuWindow(displayList, ot, mode, g_menuTint[MENU_TINT_NORMAL]);
}

void *func_801E6EA0(void *displayList, void *ot, s32 x, s32 y, s32 mode) {
    u8 strBuf[16];
    StatusEntry *entry = D_801E95CC;
    s32 i = 0;
    s32 digitBase = g_numberFormat.digits[0];
    s32 entryX;
    s32 entryY;
    MenuDisplayConfig *cfgPtr;
    u8 *bgBuf;

    cfgPtr = &g_menuDisplayCfg;
    bgBuf = func_801F6AFC(20);

    // Testing the terminator in the while condition doesn't match.
    while (1) {
        if (entry->statusId == D_801E95CC_END) {
            break;
        }
        entryX = x + entry->unk2;
        entryY = y + entry->unk3;
        ot = drawIcon(displayList, ot, entry->statusId, entryX, entryY, g_menuTint[MENU_TINT_NORMAL]);
        entryX += FUNC_801E6EA0_VALUE_X;
        entryY += FUNC_801E6EA0_VALUE_Y;
        intToDecStringShort(func_801F5104(D_801E9EE4.statusResistances[i]), strBuf, digitBase);
        replaceLeadingZeros(&strBuf[2], 2, digitBase, *getMenuString(11));
        ot = func_8002C56C(displayList, ot, entryX, entryY, &strBuf[2], 7);
        ot = func_8002C56C(displayList, ot, entryX + FUNC_801E6EA0_PERCENT_X, entryY + 1, bgBuf, 7);
        i++;
        entry++;
    }

    if (GetGameVersion() == VERSION_SPAIN) {
        cfgPtr->iconType = ICON_TITLE_STATUS_DEFENSE_ES;
    } else {
        cfgPtr->iconType = ICON_TITLE_STATUS_DEFENSE;
    }
    cfgPtr->iconSubType = 0;
    cfgPtr->windowBackgroundRect.x = x;
    cfgPtr->windowBackgroundRect.y = y;
    cfgPtr->windowBackgroundRect.w = FUNC_801E6EA0_WINDOW_W;
    cfgPtr->windowBackgroundRect.h = FUNC_801E6EA0_WINDOW_H;
    return DrawMenuWindow(displayList, ot, mode, g_menuTint[MENU_TINT_NORMAL]);
}

void *func_801E709C(void *displayList, void *ot, s32 x, s32 y, s32 mode) {
    u8 strBuf[16];
    StatusEntry *entry = D_801E95A8;
    s32 i = 0;
    s32 digitBase = g_numberFormat.digits[0];
    s32 drawn;
    MenuDisplayConfig *cfgPtr;
    u8 *bgBuf;

    cfgPtr = &g_menuDisplayCfg;
    bgBuf = func_801F6AFC(20);
    drawn = i; // copying i (still 0) instead of writing 0 is needed for the match

    // An indexed for loop over D_801E95A8 doesn't match, in any form tried.
    while (1) {
        if (entry->statusId == D_801E95A8_END) {
            break;
        }
        if ((D_801E9EE4.atkElements >> i) & 1) {
            ot = drawIcon(displayList, ot, entry->statusId, x + 10, y + 14, g_menuTint[MENU_TINT_NORMAL]);
            intToDecStringShort(D_801E9EE4.atkElementPercent, strBuf, digitBase);
            replaceLeadingZeros(&strBuf[2], 2, digitBase, *getMenuString(11));
            ot = func_8002C56C(displayList, ot, x + 90, y + 18, &strBuf[2], 7);
            ot = func_8002C56C(displayList, ot, x + 114, y + 19, bgBuf, 7);
            drawn = 1;
            break;
        }
        i++;
        entry++;
    }

    if (drawn != 0) {
        if (GetGameVersion() == VERSION_SPAIN) {
            cfgPtr->iconType = ICON_TITLE_ELEMENTAL_ATTACK_ES;
        } else {
            cfgPtr->iconType = ICON_TITLE_ELEMENTAL_ATTACK;
        }
        cfgPtr->iconSubType = 0;
        cfgPtr->windowBackgroundRect.x = x;
        cfgPtr->windowBackgroundRect.y = y;
        cfgPtr->windowBackgroundRect.w = 130;
        cfgPtr->windowBackgroundRect.h = 40;
        ot = DrawMenuWindow(displayList, ot, mode, g_menuTint[MENU_TINT_NORMAL]);
    }

    return ot;
}

/** @brief Build status bitfield from character data flags. */
s32 func_801E7278(BattleCharData *cd) {
    s32 result = cd->atkPersistentStatus & 0x7F;
    s32 flags = cd->atkBattleStatus;

    if (flags & 0x1) result |= 0x80;
    if (flags & 0x4) result |= 0x100;
    if (flags & 0x8) result |= 0x200;
    if (flags & 0x200) result |= 0x400;
    if (flags & 0x4000) result |= 0x800;
    if (flags & 0x8000) result |= 0x1000;
    return result;
}

/**
 * @brief Render character status icons + atkStatusHit values.
 *
 * Walks D_801E95CC (status entry table, sentinel 0xFF) and for each
 * status flag set in the character's bitfield, draws the status text
 * icon and the (atkStatusHit - 100) numeric value, up to 3 entries.
 * Then draws the surrounding panel via DrawMenuWindow if any entries
 * were drawn.
 *
 * @param displayList GPU display list pointer.
 * @param ot          Ordering table pointer (returned chained).
 * @param x           Panel base X position.
 * @param y           Panel base Y position.
 * @param mode        Render mode passed to DrawMenuWindow.
 * @return Updated OT pointer.
 */
void *func_801E72D8(void *displayList, void *ot, s32 x, s32 y, s32 mode) {
    u8 strBuf[16];
    StatusEntry *entry = D_801E95CC;
    s32 i = 0;
    s32 digitBase = g_numberFormat.digits[0];
    s32 drawn;
    s32 yStep;
    MenuDisplayConfig *cfgPtr;
    u8 *strBuf2;
    void *bgBuf;
    s32 statusFlags;
    s32 yPos;

    cfgPtr = &g_menuDisplayCfg;
    bgBuf = func_801F6AFC(0x14);
    drawn = i;
    statusFlags = func_801E7278(&D_801E9EE4);
    strBuf2 = &strBuf[2];
    yStep = 0xA;

    while (1) {
        s32 mask;
        if (entry->statusId == 0xFF) break;
        mask = 1 << i;
        if (statusFlags & mask) {
            if (drawn >= 3) break;
            yPos = y + yStep;
            ot = drawIcon(displayList, ot, entry->statusId, x + 0xA, yPos, g_menuTint[MENU_TINT_NORMAL]);
            drawn++;
            yPos += 4;
            intToDecStringShort(D_801E9EE4.atkStatusHitChance - 100, strBuf, digitBase);
            replaceLeadingZeros(strBuf2, 2, digitBase, *getMenuString(0xB));
            ot = func_8002C56C(displayList, ot, x + 0x5A, yPos, strBuf2, 7);
            ot = func_8002C56C(displayList, ot, x + 0x72, yPos + 1, bgBuf, 7);
            yStep += 0xE;
        }
        i++;
        entry++;
    }

    if (drawn != 0) {
        if (GetGameVersion() == VERSION_SPAIN) {
            *(u8 *)((s32)cfgPtr + 0x10) = 0xFC;
        } else {
            *(u8 *)((s32)cfgPtr + 0x10) = 0xD0;
        }
        cfgPtr->iconSubType = 0;
        cfgPtr->windowBackgroundRect.x = x;
        cfgPtr->windowBackgroundRect.y = y;
        cfgPtr->windowBackgroundRect.w = 130;
        cfgPtr->windowBackgroundRect.h = 56;
        ot = DrawMenuWindow(displayList, ot, mode, g_menuTint[MENU_TINT_NORMAL]);
    }

    return ot;
}

static void *func_801E750C(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    MenustsTableEntry *entry = D_801E9604;
    MenuDisplayConfig *cfg = &g_menuDisplayCfg; // writing through g_menuDisplayCfg directly doesn't match
    s32 rowY;
    s32 textX;
    s32 color;
    s32 last;
    s32 i;

    arg3 += 187;
    rowY = arg3 + 9;
    arg2 += 24;
    textX = arg2 + 26;
    entry += arg5; // &D_801E9604[arg5] computes the address in another order and doesn't match
    if (entry->unk0 == D_801E9604_END) {
        return arg1;
    }
    color = DIALOG_COLOR_WHITE;
    if (func_801F79F8(SEALED_LIMIT_BREAK) != 0) {
        color = DIALOG_COLOR_GRAY;
    }
    last = entry->unk1;
    for (i = entry->unk0; i <= last; i++) {
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
        arg1 = (void *)func_801F0FEC(arg0, arg1, textX, rowY, getTempLimitBreakName(i), color);
        rowY += 13;
    }
    cfg->iconType = ICON_SPECIAL;
    cfg->windowBackgroundRect.w = 158;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.y = arg3;
    cfg->windowBackgroundRect.h = 28;
    return arg1;
}

/**
 * @brief Compute centered X position after subtracting rendered width.
 * @param a0 Base X position
 * @param a1 Total available width
 * @param a2 Text or item to measure via getFirstLineWidth
 * @return Base X + (available width - rendered width) / 2
 */
s32 func_801E7644(s32 a0, s32 a1, u8 *a2) {
    s32 rendered = getFirstLineWidth(a2);
    return a0 + (a1 - rendered) / 2;
}

void *func_801E7690(func_801E6254_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    RECT rect;
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 color = DIALOG_COLOR_WHITE;
    s32 finishers;
    s32 tint;
    s32 x;
    s32 y;
    s32 i;
    s32 n;
    s32 offsetX;
    s32 offsetY;
    u8 *text;

    arg3 += 24;
    arg4 += 121;
    // n holds the weapon id first and i the seal check: separate variables get other registers and break the match.
    n = g_gameState.chars[arg0->unk36].weaponId;
    tint = g_menuTint[MENU_TINT_NORMAL];
    finishers = g_kernel.weapons[n].renzokukenFinishers;
    n = 0;
    i = func_801F79F8(SEALED_LIMIT_BREAK);
    if (i != 0) {
        color = DIALOG_COLOR_GRAY;
    }
    for (i = 0; i < FUNC_801E7690_FINISHER_COUNT; i++) {
        if ((finishers >> i) & 1) {
            offsetX = (n % 2) * 160 + 24;
            offsetY = (n / 2) * 16 + 43;
            x = arg3 + offsetX;
            y = arg4 + offsetY;
            arg2 = func_801F0FEC(arg1, arg2, x, y, getRenzokukenFinisherName(i), color);
            n++;
        }
    }
    color = DIALOG_COLOR_WHITE;
    arg2 = drawIcon(arg1, arg2, ICON_SPECIAL, arg3, arg4 + 34, tint);
    x = arg3 + 24;
    y = arg4 + 4;
    arg2 = func_801F0FEC(arg1, arg2, x, y, func_801E58D0(8), color);
    text = func_801E58D0(10);
    x = func_801E7644(arg3 + 192, 72, text);
    color = DIALOG_COLOR_GRAY;
    if (g_gameState.mainData.fieldD20 & FIELD_D20_FLAG_1) {
        color = DIALOG_COLOR_WHITE;
    }
    arg2 = func_801F0FEC(arg1, arg2, x, y, text, color);
    x = func_801E7644(arg3 + 264, 72, text);
    color = color == DIALOG_COLOR_WHITE ? DIALOG_COLOR_GRAY : DIALOG_COLOR_WHITE;
    arg2 = func_801F0FEC(arg1, arg2, x, y, func_801E58D0(11), color);
    color = DIALOG_COLOR_WHITE;
    if (g_gameState.mainData.fieldD20 & FIELD_D20_FLAG_1) {
        color = DIALOG_COLOR_UNK0;
    }
    x = arg3 + 24;
    y = arg4 + 21;
    arg2 = func_801F0FEC(arg1, arg2, x, y, func_801E58D0(15), color);
    text = func_801E58D0(10);
    x = func_801E7644(arg3 + 192, 72, text);
    if (color != DIALOG_COLOR_UNK0) {
        color = DIALOG_COLOR_GRAY;
        if (!(g_gameState.mainData.fieldD20 & FIELD_D20_FLAG_8000)) {
            color = DIALOG_COLOR_WHITE;
        }
    }
    arg2 = func_801F0FEC(arg1, arg2, x, y, text, color);
    x = func_801E7644(arg3 + 264, 72, text);
    if (color != DIALOG_COLOR_UNK0) {
        color = color == DIALOG_COLOR_WHITE ? DIALOG_COLOR_GRAY : DIALOG_COLOR_WHITE;
    }
    arg2 = func_801F0FEC(arg1, arg2, x, y, func_801E58D0(11), color);
    rect.x = arg3;
    rect.y = arg4;
    rect.w = 192;
    rect.h = 18;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    rect.x = arg3 + 192;
    rect.w = 72;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    rect.x = arg3 + 264;
    rect.w = 72;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    rect.x = arg3;
    rect.y = arg4 + 17;
    rect.w = 192;
    rect.h = 18;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    rect.x = arg3 + 192;
    rect.w = 72;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    rect.x = arg3 + 264;
    rect.w = 72;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    rect.x = arg3;
    rect.y = arg4 + 34;
    rect.w = 336;
    rect.h = 78;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    cfg->iconType = ICON_NONE;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 336;
    cfg->windowBackgroundRect.h = 95;
    return arg2;
}

void *func_801E7B20(func_801E6254_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    MenuDisplayConfig *cfg;
    s32 limits;
    s32 color;
    s32 x;
    s32 y;
    s32 i;
    s32 mask;
    s32 rowY;
    s32 icon;

    color = DIALOG_COLOR_WHITE;
    limits = g_gameState.mainData.limitBreaks.irvineLimits;
    arg3 += 24;
    arg4 += 96;
    if (func_801F79F8(SEALED_LIMIT_BREAK) != 0) {
        color = DIALOG_COLOR_GRAY;
    }
    for (i = 0, rowY = 0; i < SHOT_COUNT; i++) {
        // Setting cfg before the loop doesn't match.
        cfg = &g_menuDisplayCfg;
        // Testing 1 << i without the variable doesn't match.
        mask = 1 << i;
        if (limits & mask) {
            x = arg3 + 25;
            // Adding rowY in the same expression doesn't match.
            y = arg4 + 8;
            y += rowY;
            arg2 = func_801F0FEC(arg1, arg2, x, y, getShotName(i), color);
            x = arg3 + 172;
            // icon holds the table index first: a separate variable doesn't match.
            icon = D_801E9648[(i + D_801EA28C) * 4];
            icon = D_801F7F98[icon];
            arg2 = drawIcon(arg1, arg2, icon + 223, x, y - 2, g_menuTint[MENU_TINT_NORMAL]);
            x += 14;
            rowY += 13;
            arg2 = func_801F0FEC(arg1, arg2, x, y, getItemName(i + D_801EA28C), color);
            x = arg3 + 321;
            // x also holds the packed position: a separate variable doesn't match.
            x = (y << 16) | (x & 0xFFFF);
            arg2 = drawNumberMenuTint(arg1, arg2, x, D_801EA284[i], color);
        }
    }
    cfg->iconType = ICON_SPECIAL;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 336;
    cfg->windowBackgroundRect.h = 120;
    return arg2;
}

void *func_801E7D04(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    RECT rect;
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 color = DIALOG_COLOR_WHITE;
    s32 tint = g_menuTint[MENU_TINT_NORMAL];
    s32 known = g_gameState.mainData.limitBreaks.zellLimits;
    s32 rowY;
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    s32 first;
    s32 second;
    s32 button;
    s32 bits;
    s32 mask;
    u16 *buttons;
    u8 *text;

    arg3 += 24;
    arg4 += 56;
    if (func_801F79F8(SEALED_LIMIT_BREAK) != 0) {
        color = DIALOG_COLOR_GRAY;
    }
    for (i = 0, rowY = 26; i < FUNC_801E7D04_ROW_COUNT; i++) {
        // Testing 1 << i without the variable compiles to a shift of the flags and doesn't match.
        mask = 1 << i;
        if (known & mask) {
            x = arg3 + 25;
            y = arg4 + rowY;
            arg2 = func_801F0FEC(arg1, arg2, x, y, getDuelName(i), color);
            buttons = g_kernel.duel[i].buttons;
            x = arg3 + 148;
            for (j = 0; j < FUNC_801E7D04_BUTTON_COUNT; j++) {
                button = *buttons++;
                if (button == DUEL_BUTTON_UNK_FFFF) {
                    break;
                }
                if (button & DUEL_BUTTON_FLAG_800) {
                    bits = button & 0xF0FF;
                    first = findNthSetBit(bits, 0);
                    second = findNthSetBit(bits, 1);
                    arg2 = drawIcon(arg1, arg2, first + ICON_BUTTON_L2, x - 8, y, tint);
                    arg2 = drawIcon(arg1, arg2, second + ICON_BUTTON_L2, x + 8, y, tint);
                } else {
                    arg2 = drawIcon(arg1, arg2, findNthSetBit(button & 0xF0FF, 0) + ICON_BUTTON_L2, x, y, tint);
                }
                if (j > 0) {
                    arg2 = drawIcon(arg1, arg2, ICON_DOT, x - 16, y, tint);
                }
                x += 40;
            }
            rowY += 13;
        }
    }
    color = DIALOG_COLOR_WHITE;
    arg2 = drawIcon(arg1, arg2, ICON_SPECIAL, arg3, arg4 + 17, tint);
    rect.x = arg3;
    rect.y = arg4;
    rect.w = 192;
    rect.h = 18;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    rect.x = arg3 + 192;
    rect.w = 70;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    rect.x = arg3 + 262;
    rect.w = 74;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    rect.x = arg3;
    rect.y = arg4 + 17;
    rect.w = 336;
    rect.h = 143;
    arg2 = func_8002B898(arg1, arg2, &rect, tint);
    x = arg3 + 24;
    y = arg4 + 4;
    arg2 = func_801F0FEC(arg1, arg2, x, y, func_801E58D0(9), color);
    text = func_801E58D0(10);
    x = func_801E7644(arg3 + 192, 70, text);
    color = DIALOG_COLOR_GRAY;
    if (g_gameState.mainData.fieldD20 & FIELD_D20_FLAG_2) {
        color = DIALOG_COLOR_WHITE;
    }
    arg2 = func_801F0FEC(arg1, arg2, x, y, text, color);
    color = color == DIALOG_COLOR_WHITE ? DIALOG_COLOR_GRAY : DIALOG_COLOR_WHITE;
    x = func_801E7644(arg3 + 262, 74, text);
    arg2 = func_801F0FEC(arg1, arg2, x, y, func_801E58D0(11), color);
    cfg->iconType = ICON_NONE;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 336;
    cfg->windowBackgroundRect.h = 160;
    return arg2;
}

static void *func_801E811C(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    void *result;
    s32 textX;
    s32 textY;

    arg2 += 24;
    arg3 += 187;
    textX = arg2 + 26;
    textY = arg3 + 9;
    result = func_801F0FEC(arg0, arg1, textX, textY, func_801E5848(8), DIALOG_COLOR_WHITE);
    cfg->iconType = ICON_SPECIAL;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.w = 158;
    cfg->windowBackgroundRect.y = arg3;
    cfg->windowBackgroundRect.h = 28;
    return result;
}

void *func_801E81B8(func_801E6254_arg0 *arg0, void *arg1, LINE_F2 *arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 buf[128];
    MenuDisplayConfig *cfg;
    s32 tint;
    s32 known;
    s32 completed;
    s32 color;
    s32 x;
    s32 y;
    s32 i;
    s32 drawn;
    s32 total;
    s32 width;
    u8 *text;
    s32 available;
    s32 mask;
    s32 doneMask;
    s32 lastPixel;

    if (D_801E9EE4.persistentStatus & STATUS_UNK80) {
        return func_801E811C(arg1, arg2, arg3, arg4);
    }
    cfg = &g_menuDisplayCfg;
    arg3 += 24;
    arg4 += 97;
    color = DIALOG_COLOR_WHITE;
    tint = g_menuTint[MENU_TINT_NORMAL];
    x = arg3 + 16;
    y = arg4 + 12;
    arg2 = DrawPortraitNormalTint(arg1, arg2, 15, x, y);
    text = g_gameState.angeloName; // passing this directly doesn't match
    arg2 = func_801F0FEC(arg1, arg2, x, arg4 + 66, text, color);
    drawn = 0;
    known = g_gameState.mainData.limitBreaks.angeloKnown;
    completed = g_gameState.mainData.limitBreaks.angeloCompleted;
    for (i = 0; i < FUNC_801E81B8_ROW_COUNT; i++) {
        available = known | completed;
        mask = 1 << i;
        if (available & mask) {
            color = DIALOG_COLOR_GRAY;
            if (completed & mask) {
                color = DIALOG_COLOR_WHITE;
            }
            if (func_801F79F8(SEALED_LIMIT_BREAK) != 0) {
                color = DIALOG_COLOR_GRAY;
            }
            if (g_gameState.mainData.partyLockFlag & PARTY_LOCK_FLAG_10) {
                color = DIALOG_COLOR_UNK0;
            }
            x = arg3 + 112;
            y = arg4 + 9 + drawn * 13;
            text = func_801E5848(i);
            decodeMessage(text, buf, -1);
            arg2 = func_801F0FEC(arg1, arg2, x, y, buf, color);
            if (i == arg0->unk3A) {
                arg2 = drawIcon(arg1, arg2, ICON_BIG_ARROW_RIGHT, arg3 + 100, y - 1, g_menuTint[MENU_TINT_NORMAL]);
            }
            y = arg4 + 15 + drawn * 13;
            x = arg3 + 262;
            width = g_gameState.mainData.limitBreaks.angeloPoints[i];
            total = func_801E582C(i);
            width = total - width;
            width = width * 64 / total;
            if (g_gameState.mainData.limitBreaks.angeloPoints[i] != 0) {
                width = CLAMP(width, 0, 63);
            } else {
                width = CLAMP(width, 0, 64);
            }
            // Testing 1 << i without the variable compiles to a shift of the flags and doesn't match.
            doneMask = 1 << i;
            if (completed & doneMask) {
                width = 64;
            }
            if (width != 0) {
                lastPixel = width - 1; // x + width - 1 adds in another order and doesn't match
                setLineF2(arg2);
                *(u32 *)&arg2->r0 = FUNC_801E81B8_LINE_COLOR;
                setXY2(arg2, x, y, x + lastPixel, y);
                addPrimFast(arg1, arg2);
                arg2++;
                setLineF2(arg2);
                *(u32 *)&arg2->r0 = FUNC_801E81B8_LINE_COLOR;
                setXY2(arg2, x, y + 1, x + lastPixel, y + 1);
                addPrimFast(arg1, arg2);
                arg2++;
            }
            arg2 = func_801F4D70(arg1, arg2, arg3 + 254, arg4 + 13 + drawn * 13, 64, tint);
            drawn++;
        }
    }
    cfg->iconType = ICON_SPECIAL;
    cfg->windowBackgroundRect.w = 336;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.h = 119;
    return arg2;
}

void *func_801E8598(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 color = DIALOG_COLOR_WHITE;
    u32 flags = g_gameState.mainData.limitBreaks.selphieLimits;
    s32 drawn = 0;
    s32 i;
    s32 xPos;
    s32 yPos;

    arg3 += 24;
    arg4 += 161;
    if (func_801F79F8(SEALED_LIMIT_BREAK) != 0) {
        color = DIALOG_COLOR_GRAY;
    }
    for (i = 0; i < SELPHIE_LIMIT_COUNT; i++) {
        if (flags & (1 << i)) {
            xPos = arg3 + 25;
            yPos = arg4 + 8;
            xPos += (drawn % 2) * 160;
            yPos += (drawn / 2) * 13;
            // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
            arg2 = (void *)func_801F0FEC(arg1, arg2, xPos, yPos, func_801E5890(i), color);
            drawn++;
        }
    }
    cfg->iconType = ICON_SPECIAL;
    cfg->windowBackgroundRect.w = 336;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.h = 55;
    return arg2;
}

void *func_801E86F0(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    MenuDisplayConfig *cfg;
    s32 color;
    u32 flags;
    s32 drawn;
    s32 i;
    s32 xPos;
    s32 yPos;

    drawn = 0;
    color = DIALOG_COLOR_WHITE;
    flags = g_gameState.mainData.limitBreaks.quistisLimits;
    arg3 += 24;
    arg4 += 96;
    cfg = &g_menuDisplayCfg;
    if (func_801F79F8(SEALED_LIMIT_BREAK) != 0) {
        color = DIALOG_COLOR_GRAY;
    }
    for (i = 0; i < 16; i++) {
        if (flags & (1 << i)) {
            xPos = arg3 + 26 + (drawn % 2) * 180;
            yPos = arg4 + 9 + (drawn / 2) * 13;
            // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
            arg2 = (void *)func_801F0FEC(arg1, arg2, xPos, yPos, getBlueMagicName(i), color);
            drawn++;
        }
    }
    cfg->iconType = ICON_SPECIAL;
    cfg->windowBackgroundRect.w = 336;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.h = 119;
    return arg2;
}

/**
 * @brief Status menu render wrapper with stat type 6.
 * @param a0 Unused parameter
 * @param a1 First render parameter
 * @param a2 Second render parameter
 * @param a3 Third render parameter
 * @param arg5 Fourth render parameter
 * @param arg6 Fifth render parameter
 */
void func_801E8850(s32 a0, void *a1, void *a2, s32 a3, s32 arg5, s32 arg6) {
    func_801E750C(a1, a2, a3, arg5, arg6, 6);
}

/**
 * @brief Status menu render wrapper with stat type 7.
 * @param a0 Unused parameter
 * @param a1 First render parameter
 * @param a2 Second render parameter
 * @param a3 Third render parameter
 * @param arg5 Fourth render parameter
 * @param arg6 Fifth render parameter
 */
void func_801E8890(s32 a0, void *a1, void *a2, s32 a3, s32 arg5, s32 arg6) {
    func_801E750C(a1, a2, a3, arg5, arg6, 7);
}

/**
 * @brief Status menu render wrapper with stat type 8.
 * @param a0 Unused parameter
 * @param a1 First render parameter
 * @param a2 Second render parameter
 * @param a3 Third render parameter
 * @param arg5 Fourth render parameter
 * @param arg6 Fifth render parameter
 */
void func_801E88D0(s32 a0, void *a1, void *a2, s32 a3, s32 arg5, s32 arg6) {
    func_801E750C(a1, a2, a3, arg5, arg6, 8);
}

/**
 * @brief Status menu render wrapper with stat type 9.
 * @param a0 Unused parameter
 * @param a1 First render parameter
 * @param a2 Second render parameter
 * @param a3 Third render parameter
 * @param arg5 Fourth render parameter
 * @param arg6 Fifth render parameter
 */
void func_801E8910(s32 a0, void *a1, void *a2, s32 a3, s32 arg5, s32 arg6) {
    func_801E750C(a1, a2, a3, arg5, arg6, 9);
}

/**
 * @brief Status menu render wrapper with stat type 0xA.
 * @param a0 Unused parameter
 * @param a1 First render parameter
 * @param a2 Second render parameter
 * @param a3 Third render parameter
 * @param arg5 Fourth render parameter
 * @param arg6 Fifth render parameter
 */
void func_801E8950(s32 a0, void *a1, void *a2, s32 a3, s32 arg5, s32 arg6) {
    func_801E750C(a1, a2, a3, arg5, arg6, 0xA);
}

/**
 * @brief Dispatch a status rendering operation through a function table.
 *
 * Looks up a function pointer from D_801E961C[a1], calls it with
 * (a0, a2, a3, stackArg1, stackArg2), then passes the result and
 * other parameters to DrawMenuWindow for GPU display.
 *
 * @param a0 Status entry data pointer
 * @param a1 Function table index
 * @param a2 Parameter passed as a1 to table function, then as a0 to DrawMenuWindow
 * @param a3 Parameter passed as a2 to table function
 * @param stackArg1 Passed as a3 to table function, then as stack arg to DrawMenuWindow
 * @param stackArg2 Passed as stack arg to table function, then as a2 to DrawMenuWindow
 */
void * func_801E8990(func_801E6254_arg0 *a0, s32 a1, void *a2, void *a3, s32 arg5, s32 arg6, s32 arg7) {
    void *(*fn)(func_801E6254_arg0 *, void *, void *, s32, s32, s32) = (void *)D_801E961C[a1];
    void *result = fn(a0, a2, a3, arg5, arg6, arg7);
    return DrawMenuWindow(a2, result, arg7, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E8A08(void *arg0, void *arg1, s32 arg2, s32 arg3, BattleCharData *arg4) {
    D_801E954CEntry *entry = D_801E954C;
    s32 textColor = DIALOG_COLOR_WHITE;
    s32 x;
    s32 y;
    s32 value;
    s32 pos;

    // The while (1) form is needed for the match.
    while (1) {
        if (entry->unk4 == D_801E954C_END) {
            break;
        }
        x = arg2 + entry->unk6;
        y = arg3 + entry->unk8;
        arg1 = drawIconClut(arg0, arg1, entry->unk0, x, y, g_menuTint[MENU_TINT_NORMAL], textColor == DIALOG_COLOR_UNK0 ? 0x1C0 : 0x80);
        x += 56;
        // The table stores byte offsets into the struct, so no single field can be named here.
        value = ((u8 *)arg4)[entry->unk4];
        pos = (y << 16) | (x & 0xFFFF);
        if (entry->unk2 & D_801E954C_ENTRY_UNK2_FLAG_10) {
            value = func_801F7BAC(value);
        }
        if (entry->unk2 & D_801E954C_ENTRY_UNK2_FLAG_20) {
            value = func_801F7BE4(value);
        }
        arg1 = drawNumber(arg0, arg1, pos, value, g_menuTint[MENU_TINT_NORMAL], textColor);
        if (entry->unk2 & D_801E954C_ENTRY_UNK2_FLAG_1) {
            arg1 = func_8002C56C(arg0, arg1, x, y + 2, func_801F6AFC(20), textColor);
        }
        entry++;
    }
    return arg1;
}

void *func_801E8BAC(void *arg0, void *arg1, s32 arg2, s32 arg3, CharMenuInfo *arg4) {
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
            // func_801F0FEC returns the display list pointer as u32, and giving it a pointer return type breaks menumain's match
            arg1 = (void *)func_801F0FEC(arg0, arg1, arg2 + 24, curY, name, white);
        }
        yOff += 13;
    }
    cfg->iconType = ICON_ABILITY;
    cfg->windowBackgroundRect.w = 154;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.y = arg3;
    cfg->windowBackgroundRect.h = 64;
    return DrawMenuWindow(arg0, arg1, ONE, color);
}

static void *func_801E8CE4(func_801E6254_arg0 *arg0, void *arg1, void *arg2) {
    void *packet;
    BattleCharData *stats;
    CharacterData *character;
    CharMenuInfo *info;
    s32 slide;
    s32 easing;
    s32 baseX;
    s32 baseY;
    s32 x;
    s32 y;
    s32 shift;
    s32 lookup;
    s32 offset;

    packet = getDisplayListHead();
    func_801F1AFC();
    setMenuBrightness(arg0->unk2A);
    // The do {} while (0) blocks below are needed for the match: without them the registers are assigned differently.
    baseX = 0;
    baseY = 0;
    character = &g_gameState.chars[arg0->unk36];
    if (arg0->unk2E[3] != 0) {
        slide = arg0->unk2E[3];
        lookup = func_801E5800(ONE - slide);
        x = baseX - lookup * 384 / ONE;
        arg2 = func_801E8990(arg0, character->characterId, arg1, arg2, x, baseY, ONE);
    }
    if (arg0->unk2E[2] != 0) {
        x = baseX + 24;
        slide = arg0->unk2E[2];
        lookup = func_801E5800(ONE - slide);
        do {
            offset = lookup * 192 / ONE + 96;
            y = baseY + offset;
            arg2 = func_801E6B84(arg0, arg1, arg2, x, y, ONE);
        } while (0);
    }
    if (arg0->unk2E[1] != 0) {
        slide = arg0->unk2E[1];
        easing = func_801E5800(ONE - slide);
        shift = easing / 16;
        offset = shift + 160;
        x = baseX + offset;
        arg2 = func_801E6C68(arg1, arg2, x, 56, ONE);
        arg2 = func_801E6EA0(arg1, arg2, x, 116, ONE);
        shift -= 30;
        x = -shift;
        arg2 = func_801E709C(arg1, arg2, x, 121, ONE);
        do {
            offset = easing / 16; // never used, but the compiled code only matches the original with it
            arg2 = func_801E72D8(arg1, arg2, x, 160, ONE);
        } while (0);
    }
    arg2 = func_801E6994(arg1, arg2, 24, 10);
    packet = func_801E68A4(arg1, packet, 30, 29, arg0->unk24);
    slide = arg0->unk2C;
    easing = g_menuEasingTable[ABS(slide) / 64];
    if (slide < 0) {
        easing = -easing;
    }
    do {
        x = baseX;
        y = baseY;
    } while (0);
    if (easing != 0) {
        easing = easing * 384 / ONE;
        x += easing;
        if (slide > 0) {
            x -= 384;
        } else {
            x += 384;
        }
        stats = &D_801EA0B4;
        character = &g_gameState.chars[arg0->unk37];
        info = &g_charMenuInfo[arg0->unk37];
        arg2 = func_801F65F0(arg1, arg2, x, y, character, info);
        arg2 = func_801F66B0(arg1, arg2, x, y, stats->weaponId);
        arg2 = func_801E8A08(arg1, arg2, x, y, stats);
        arg2 = func_801E8BAC(arg1, arg2, x, y, info);
        do {
            x = baseX + easing;
            y = baseY;
        } while (0);
    }
    stats = &D_801E9EE4;
    character = &g_gameState.chars[arg0->unk36];
    info = &g_charMenuInfo[arg0->unk36];
    arg2 = func_801F65F0(arg1, arg2, x, y, character, info);
    arg2 = func_801F66B0(arg1, arg2, x, y, stats->weaponId);
    arg2 = func_801E8A08(arg1, arg2, x, y, stats);
    arg2 = func_801E8BAC(arg1, arg2, x, y, info);
    func_801F1B10();
    storeGpuPacket(packet);
    return arg2;
}

/**
 * @brief Conditionally transform a value before passing to the status renderer.
 *
 * If the signed byte at a0+0x3B is non-negative, calls func_801F6FE4
 * with (a1, a2, 1, 0x1000) and uses the result as a2. Then calls
 * func_801E8CE4 with the original a0, a1, and the (possibly modified) a2.
 *
 * @param a0 Pointer to status entry structure.
 * @param a1 First render parameter.
 * @param a2 Second render parameter (may be replaced by func_801F6FE4 result).
 */
void *func_801E9118(func_801E6254_arg0 *a0, void *a1, void *a2) {
    s8 val = a0->unk3B;
    if (val >= 0) {
        a2 = func_801F6FE4(a1, a2, 1, 0x1000);
    }
    return func_801E8CE4(a0, a1, a2);
}

void func_801E9178(void) {
    u8 *item;
    s32 i;
    s32 minAmmo = 255;
    s32 maxAmmo = 0;
    ShotEntry *shot = g_kernel.shot;

    for (i = 0; i < SHOT_COUNT; i++) {
        D_801EA284[i] = 0;
    }
    // Counting down is needed for the match; no ascending form compiles to the same code.
    for (i = SHOT_COUNT - 1; i >= 0; i--, shot++) {
        s32 ammoItem = shot->ammoItem;
        if (ammoItem < minAmmo) {
            minAmmo = ammoItem;
        }
        if (maxAmmo < ammoItem) {
            maxAmmo = ammoItem;
        }
    }
    // A byte pointer is needed for the match. The original steps it once between the id and the
    // count, and indexing itemSlots[i] steps two bytes at once.
    item = &g_gameState.mainData.itemSlots[0].id;
    for (i = 0; i < ITEM_SLOT_COUNT; i++) {
        s32 id = *item++;
        s32 count = *item++;
        if (count != 0 && id >= minAmmo && maxAmmo >= id) {
            id -= minAmmo;
            D_801EA284[id] = count;
        }
    }
    D_801EA28C = minAmmo;
}

void func_801E923C(MenuParentCtx *arg0) {
    func_801E6254_arg0 *task;
    s32 i;

    // The tick returns a status the menu loop ignores, while the shared tick type returns nothing.
    task = func_801F179C((MenuTickCallback)func_801E62A8, func_801E9118);
    func_801E9178();
    D_801EA28D = 0;
    func_801F1D2C(NULL, D_801E9528, D_801E9648);
    func_801F1D2C(NULL, D_801E9534, D_801E9964);
    func_801F1D2C(NULL, D_801E9540, D_801E99AC);
    func_801F0948(0x1000);
    recalcPartyStats();
    if (task != NULL) {
        task->unk20 = arg0;
        task->unk36 = arg0->charIdx;
        task->unk24 = NULL;
        task->unk2C = 0;
        task->unk2A = 0;
        for (i = 0; i < 4; i++) {
            task->unk2E[i] = 0;
        }
        for (i = 0; i < 8; i++) {
            task->unk41[i] = 0;
        }
        task->unk41[4] = getBitRank(g_gameState.mainData.limitBreaks.angeloCompleted | g_gameState.mainData.limitBreaks.angeloKnown, g_gameState.mainData.party.trickLearning);
        task->unk3A = g_gameState.mainData.party.trickLearning;
        task->unk3B = -1;
        task->unk3C = 0;
        func_801E62A8(task);
    }
}

void func_801E936C(MenuParentCtx *arg0) {
    func_801E6254_arg0 *task;
    s32 i;

    func_801F1DBC(5);
    // The tick returns a status the menu loop ignores, while the shared tick type returns nothing.
    task = func_801F179C((MenuTickCallback)func_801E62A8, func_801E9118);
    func_801E9178();
    func_801F1D2C(NULL, D_801E9528, D_801E9648);
    func_801F1D2C(NULL, D_801E9534, D_801E9964);
    func_801F1D2C(NULL, D_801E9540, D_801E99AC);
    func_801F0948(0x1000);
    recalcPartyStats();
    if (task != NULL) {
        func_801E2ABC(arg0);
        task->unk20 = arg0;
        task->unk36 = arg0->charIdx;
        task->unk24 = NULL;
        task->unk2C = 0;
        task->unk2A = 0;
        for (i = 0; i < 4; i++) {
            task->unk2E[i] = 0;
        }
        for (i = 0; i < 8; i++) {
            task->unk41[i] = 0;
        }
        task->unk41[4] = getBitRank(g_gameState.mainData.limitBreaks.angeloCompleted | g_gameState.mainData.limitBreaks.angeloKnown, g_gameState.mainData.party.trickLearning);
        task->unk3A = g_gameState.mainData.party.trickLearning;
        task->unk3B = -1;
        task->unk3C = 0;
        func_801F1210(PSX_RAM(u8, MENU_SUBOVERLAY_ADDR), PSX_RAM(u8, MENU_IMAGE_ADDR));
        D_801EA28D = 1;
        func_801E62A8(task);
    }
}
