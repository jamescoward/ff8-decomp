#include "common.h"
#include "game.h"
#include "gamestate.h"
#include "menu/menucrd/menucrd2.h"
#include "menumain2b.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
} g_cardStats_Entry;

typedef struct {
    /** 0x00 */ u16 offset;
    /** 0x02 */ u16 unk2;
} D_801E7180_Entry;

/** A string table: where each string starts, in bytes from the table's own start. */
typedef struct {
    /** 0x00 */ u16 count;
    /** 0x02 */ D_801E7180_Entry entries[1];
} D_801E7180_Table;

extern g_cardStats_Entry g_cardStats[TRIPLE_TRIAD_CARD_COUNT];
extern u8 D_801E7090[];
extern D_801E7180_Table D_801E7180;
extern D_801E7180_Table D_801E770C;

s32 GetCardAttribute(s32 card, s32 field) {
    TripleTriadData *data;
    g_cardStats_Entry *stats;

    stats = &g_cardStats[card];
    switch (field) {
    case 1:
        return card / CARDS_PER_PAGE + 1;
    case 2:
        return stats->unk0;
    case 3:
        return stats->unk1;
    case 4:
        return stats->unk2;
    case 5:
        return stats->unk3;
    case 6:
        return stats->unk4;
    case 7:
        // Both lookups take an entry's address first: with D_801E7180.entries[card].offset gcc moves the offset into
        // the load, which doesn't match.
        if (card < TRIPLE_TRIAD_FIRST_RARE_CARD) {
            return (s32)((u8 *)&D_801E7180 + (&D_801E7180.entries[0])[card].offset);
        }
        data = getTripleTriadData();
        switch (data->cardLocations[card - TRIPLE_TRIAD_FIRST_RARE_CARD]) {
        case 0:
            return (s32)((u8 *)&D_801E770C + (&D_801E770C.entries[25])->offset);
        case 0xF0:
            return (s32)getCharName(CHAR_SQUALL);
        default:
            return (s32)func_801F6324(D_801E7090[data->cardLocations[card - TRIPLE_TRIAD_FIRST_RARE_CARD]]);
        }
    }
    return 0;
}
