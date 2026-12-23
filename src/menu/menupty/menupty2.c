#include "common.h"
#include "battle_results/number.h"
#include "game.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menu/menupty/menupty.h"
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

#define FUNC_801E8BF4_ARG0_UNK24_1 0x1
#define FUNC_801F0028_FLAG_2 0x2
#define FUNC_801F0028_FLAG_4 0x4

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

static s16 D_801E9530[4] = {1, 3, -1, 0};
static ST_D_801FAB98 D_801E9538[] = {
    {10, 13},
    {INVALID_ID, 0},
    {0, 0},
    {0, 0},
};

static void func_801E7854(s32 a0, s32 a1);
static void func_801E78BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
static void func_801E7990(s32 a0, func_801E8BF4_arg0 *a1);
static s32 func_801E79F8(func_801E8BF4_arg0 *a0, s32 a1, s32 a2, s32 a3);
static s32 func_801E7A1C(func_801E8BF4_arg0 *a0);
static void func_801E7A6C(func_801E8BF4_arg0 *arg0);
static void func_801E7B9C(func_801E8BF4_arg0 *arg0);
static void *func_801E88B4(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E8964(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E8A10(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
static void *func_801E8AEC(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E8BF4(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
static void *func_801E8C8C(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E8D58(s32 arg0, void *arg1, SPRT *arg2, s32 arg3, s32 arg4, u32 arg5);
static void *func_801E8E00(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E9074(func_801E8BF4_arg0 *a0, void *a1, void *a2);
static void *func_801E90D0(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2);
static u16 func_801E92B8(void);

static void func_801E7854(s32 a0, s32 a1) {
    s32 ctx = a0;
    s32 slot = a1;
    s32 v0 = func_801F0028();
    v0 = getBitRank(v0, slot);
    func_801F0A34(ctx, 0, 0x36, v0 * 50 + 0x4C);
}

static void func_801E78BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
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

static void func_801E7990(s32 a0, func_801E8BF4_arg0 *a1) {
    s32 ctx = a0;
    func_801E8BF4_arg0 *party = a1;
    s16 buf[36];
    func_801F5984(D_801E9530, buf, 4);
    func_801F0A34(ctx, 0, buf[party->unk2E] + 0x32, 0xD);
}

static s32 func_801E79F8(func_801E8BF4_arg0 *a0, s32 a1, s32 a2, s32 a3) {
    if (a1 == 0) {
        return a0->unk3B[a3];
    }
    return a0->unk38[a2];
}

static s32 func_801E7A1C(func_801E8BF4_arg0 *a0) {
    s32 ret;

    if (a0->unk43 == 3) {
        ret = func_801E79F8(a0, a0->unk33, a0->unk37, a0->unk36);
    } else {
        ret = func_801E79F8(a0, a0->unk32, a0->unk35, a0->unk34);
    }
    return ret;
}

static void func_801E7A6C(func_801E8BF4_arg0 *arg0) {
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

static void func_801E7B9C(func_801E8BF4_arg0 *arg0) {
    u16 inputRepeat;
    u16 inputNew;
    s32 column;
    s32 row;
    s32 members;
    s32 index;
    s32 changed;
    u8 temp;
    u16 *state;

    inputRepeat = g_menuDisplayCfg.inputRepeat;
    inputNew = g_menuDisplayCfg.inputNew;
    state = &arg0->unk10; // the match needs the state field reached through a pointer
    switch (arg0->unk10) {
    case 0:
        arg0->unk43 = 0;
        arg0->unk32 = 0;
        *state = 1;
        break;
    case 1:
        arg0->unk26 += 0x100;
        if (arg0->unk26 >= 0x1000) {
            arg0->unk26 = 0x1000;
            *state = 2;
        }
        func_801E7990(0, arg0);
        func_801E78BC(1, arg0->unk32, arg0->unk35, arg0->unk34);
        break;
    case 2:
        arg0->unk43 = 1;
        *state = 3;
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
                *state = 14;
            } else {
                sendSpuCommand(5);
            }
            break;
        }
        if (inputNew & PADRdown) {
            if (arg0->unk2E != 0) {
                if (func_801E79F8(arg0, arg0->unk32, arg0->unk35, arg0->unk34) != INVALID_ID) {
                    sendSpuCommand(2);
                    *state = 4;
                } else {
                    sendSpuCommand(5);
                }
            } else if (arg0->unk32 == 1 && arg0->unk35 == 0) {
                sendSpuCommand(5);
            } else {
                sendSpuCommand(2);
                *state = 6;
                break;
            }
        }
        if (inputNew & PADRup) {
            s32 slots = func_801F0028();
            s32 mask = STATUS_KO;
            s32 i;

            for (i = 0; i < PARTY_SLOT_COUNT; i++) {
                s32 value = 1 << i; // the match needs one local for the bit and for INVALID_ID

                if (slots & value) {
                    s32 slotMember = arg0->unk38[i];

                    value = INVALID_ID;
                    if (slotMember == value) {
                        goto refuse; // the match is lost with a break that leaves mask set
                    }
                    mask &= g_gameState.chars[slotMember].statusFlags;
                }
            }
            if (mask != 0) {
            refuse:
                sendSpuCommand(5);
                *state = 10;
            } else {
                sendSpuCommand(3);
                *state = 8;
            }
        }
        break;
    case 4:
        arg0->unk43 = 3;
        arg0->unk33 = arg0->unk32;
        arg0->unk36 = arg0->unk34;
        arg0->unk37 = arg0->unk35;
        *state = 5;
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
                *state = 14;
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
                *state = 2;
                break;
            } else {
                sendSpuCommand(2);
                *state = 12;
                break;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *state = 2;
        }
        break;
    case 6:
        arg0->unk43 = 2;
        *state = 7;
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
                *state = 14;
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
                *state = 2;
                break;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *state = 2;
        }
        break;
    case 8:
        *state = 9;
        func_801E7990(1, arg0);
        break;
    case 9:
        arg0->unk2E = func_801F76E0(inputRepeat, arg0->unk44, arg0->unk2E);
        arg0->unk20 = func_801E5980(D_801E9530[arg0->unk2E]);
        func_801E7990(1, arg0);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            *state = 2;
        } else if (inputNew & PADRup) {
            sendSpuCommand(3);
            *state = 22;
        }
        break;
    case 10:
        arg0->unk30 = 1;
        *state = 11;
        // fallthrough
    case 11:
        if (inputNew & (PADRup | PADRdown)) {
            arg0->unk30 = 0;
            func_801F7BEC(inputNew);
            *state = 3;
        }
        break;
    case 12:
        arg0->unk2F = 1;
        func_801F7148(func_801F6AFC(58), NULL, NULL, 88);
        *state = 13;
        // fallthrough
    case 13:
        arg0->unk2F = func_801F6768(inputRepeat, 2, arg0->unk2F);
        if (inputNew & PADRdown) {
            if (arg0->unk2F != 0) {
                sendSpuCommand(2);
                *state = 5;
            } else {
                s32 member = func_801E79F8(arg0, arg0->unk32, arg0->unk35, arg0->unk34);
                s32 otherMember = func_801E79F8(arg0, arg0->unk33, arg0->unk37, arg0->unk36);

                playSoundEffect(0x11);
                func_801E5DE4(member, otherMember);
                arg0->unk43 = 1;
                arg0->unk32 = arg0->unk33;
                arg0->unk35 = arg0->unk37;
                arg0->unk34 = arg0->unk36;
                *state = 3;
            }
            arg0->unk2F = INVALID_ID;
        } else {
            func_801F6F88(arg0->unk2F);
        }
        break;
    case 14:
        arg0->unk2C = 0;
        *state = 14;
        // fallthrough
    case 15:
        arg0->unk2A -= 0x200;
        if (arg0->unk2A <= 0) {
            arg0->unk2A = 0;
            func_801F537C(arg0->unk43 == 2 ? arg0->unk38[arg0->unk31] : func_801E7A1C(arg0), &D_801E9548);
            *state = 16;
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
            *state = 17;
        }
        func_801F0948(arg0->unk26);
        func_801E7990(0, arg0);
        break;
    case 17:
        *state = 18;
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
            *state = 19;
        }
        func_801F0948(arg0->unk26);
        func_801E7990(0, arg0);
        break;
    case 19:
        *state = 20;
        // fallthrough
    case 20:
        arg0->unk2C -= 0x200;
        if (arg0->unk2C <= 0) {
            arg0->unk2C = 0;
            *state = 21;
        }
        func_801F0948(arg0->unk26);
        func_801E7990(0, arg0);
        break;
    case 21:
        arg0->unk2A += 0x200;
        if (arg0->unk2A >= 0x1000) {
            arg0->unk2A = 0x1000;
            *state = arg0->unk16;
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
        *state = 23;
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

static void *func_801E8AEC(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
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

static void *func_801E8BF4(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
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

static void *func_801E8C8C(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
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

static void *func_801E8D58(s32 arg0, void *arg1, SPRT *arg2, s32 arg3, s32 arg4, u32 arg5) {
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

static void *func_801E9074(func_801E8BF4_arg0 *a0, void *a1, void *a2) {
    u8 *result = func_801E5954(8);
    return func_801F4274(a1, a2, result, 0xC0, 0x6B, 0x1000);
}

static void *func_801E90D0(func_801E8BF4_arg0 *arg0, void *arg1, void *arg2) {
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

static u16 func_801E92B8(void) {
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
