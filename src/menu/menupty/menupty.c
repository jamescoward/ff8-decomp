#include "common.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menupty.h"
#include "gamestate.h"
#include "menumain2b.h"
#include "party_stats.h"
#include "overlay.h"
#include "render.h"

static const s16 D_801E9528[4];
static const s16 D_801E9530[4];
extern u8 D_801E9540;

#define MENU_UNK_35 0x35

typedef struct {
    /** 0x00 */ u8 pad00[0x20];
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ u16 unk28;
    /** 0x2A */ u16 unk2A;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u8 pad2E[0x0A];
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

static void func_801E5B6C(s32 arg0, s32 arg1);
static void func_801E5F94(func_801E7584_arg0 *arg0, s32 arg1, s32 arg2);
static s32 func_801E7318(func_801E7584_arg0 *arg0, s32 arg1, s32 arg2);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E5800);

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
void func_801E58EC(u8 *a0, s32 a1) {
    s16 buf[36];
    func_801F5984(D_801E9528, buf, 4);
    func_801F0A34(a1, 0, buf[a0[0x40]] + 0x32, 0xD);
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
INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E59AC);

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
s32 func_801E59EC(s32 a0, s32 a1, s32 a2) {
    s32 v0;
    if (a1 != 0) {
        v0 = a0 + 0x47;
    } else {
        v0 = a0 + 0x44;
    }
    return v0 + a2;
}

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E5A08);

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

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E5CE8);

/** @brief Calls func_801E5B6C then func_801F5440 in sequence. */
void func_801E5DE4(s32 a0, s32 a1) {
    func_801E5B6C(a0, a1);
    func_801F5440();
}

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E5E0C);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E5F94);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E6898);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E6948);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E69F4);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E6AA0);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E6B6C);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E6C68);

/**
 * @brief Render a text label with color and position using drawNumberMenuTint.
 *
 * Calls func_801F6AFC(0x12) for font, func_801F0FEC to render text,
 * then drawNumberMenuTint to combine color/position.
 *
 * @param a0 Color/attribute value.
 * @param a1 Render context pointer.
 * @param a2 X position base.
 * @param a3 Y position base.
 * @param stackArg0 Width parameter.
 * @param stackArg1 Height parameter.
 */
INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E6D34);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E6DDC);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E6F54);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E708C);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E71A0);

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
s32 func_801E72BC(s32 a0, s32 a1, s32 a2) {
    u8 *result = func_801E5954(7);

    return func_801F4274(a1, a2, result, 0xC0, 0x6B, 0x1000);
}

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E7318);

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
            s0->unk38 = 3;
            s0->unk40 = 0;
        } else {
            s0->unk38 = 2;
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

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E78BC);

/**
 * @brief Render party member stat label at computed position.
 *
 * @param a0 Render context pointer.
 * @param a1 Party context pointer.
 */
void func_801E7990(s32 a0, u8 *a1) {
    s32 ctx = a0;
    u8 *party = a1;
    s16 buf[36];
    func_801F5984(D_801E9530, buf, 4);
    func_801F0A34(ctx, 0, buf[party[0x2E]] + 0x32, 0xD);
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
s32 func_801E79F8(u8 *a0, s32 a1, s32 a2, s32 a3) {
    if (a1 == 0) {
        return *(u8 *)((s32)a0 + a3 + 0x3B);
    }
    return *(u8 *)((s32)a0 + a2 + 0x38);
}

/**
 * @brief Call func_801E79F8 with party member attributes.
 *
 * If byte at a0+0x43 equals 3, passes attributes from offsets
 * 0x33, 0x37, 0x36. Otherwise passes from 0x32, 0x35, 0x34.
 *
 * @param a0 Party context pointer.
 */
s32 func_801E7A1C(u8 *a0) {
    s32 ret;

    if (a0[0x43] == 3) {
        ret = func_801E79F8(a0, a0[0x33], a0[0x37], a0[0x36]);
    } else {
        ret = func_801E79F8(a0, a0[0x32], a0[0x35], a0[0x34]);
    }
    return ret;
}

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E7A6C);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E7B9C);

/* Party slot coordinate tables */
static const s16 D_801E9528[4] = {2, 3, -1, 0};
static const s16 D_801E9530[4] = {1, 3, -1, 0};

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E88B4);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E8964);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E8A10);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E8AEC);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E8BF4);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E8C8C);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E8D58);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E8E00);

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
s32 func_801E9074(s32 a0, s32 a1, s32 a2) {
    u8 *result = func_801E5954(8);
    return func_801F4274(a1, a2, result, 0xC0, 0x6B, 0x1000);
}

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E90D0);

/**
 * @brief Build a bitmask of party-eligible characters.
 *
 * Iterates through all 8 character slots in g_gameState (stride 152).
 * For each character, checks bit 3 of the halfword at offset 0x524.
 * If set, the corresponding bit in the result mask is set.
 *
 * @return Bitmask where bit N is set if character N is party-eligible.
 */
INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E92B8);

INCLUDE_ASM("asm/ovl/menupty/nonmatchings/menupty", func_801E92FC);
