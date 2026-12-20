#include "common.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain2b.h"
#include "menumain3.h"
#include "menu_tint.h"
#include "menusav.h"
#include "numstr.h"
#include "battle_results/number.h"
#include "memlayout.h"
#include "gamestate.h"
#include "overlay.h"
#include "imgtoc.h"
#include "snd_sfx.h"
#include "party_stats.h"
#include "cdrom.h"
#include "menumain3.h"
#include "btl_anim.h"
#include "btl_anim_packet.h"
#include "psxsdk/libetc.h"
#include "psxsdk/kernel.h"
#include "memcard.h"
#include "menugrp.h"
#include "game.h"
#include "render.h"
#include "ui/text.h"
#include "ui/icon.h"
#include "ui/font.h"
#include "psxsdk/libgte.h"

#ifdef ADD_OMITTED_INCLUDES
#include "snd_init.h"
#include "item.h"
#include "ui/window.h"
#endif

#define BCD_DIGIT_MAX 9
#define FUNC_801EA180_COLUMN_COUNT 11
#define FUNC_801EA180_UNK_12 12
#define FUNC_801EA180_BOX_WIDTH 166
#define FUNC_801EA180_BOX_HEIGHT 160
#define FUNC_801EB458_DIGITS 4
#define FUNC_801EA37C_BLANKABLE_DIGITS 4 // every digit but the last may be blanked
#define FUNC_801EB458_SPLIT_THRESHOLD 165 // a random byte at or above this splits the value randomly
#define FUNC_801EB458_SCALE_BASE 128 // the value is scaled by 128 to 255 out of 256

// Message control code whose argument byte selects a name to insert.
#define MSG_CTRL_UNK_03 3
#define MSG_CTRL_03_UNK_30 0x30
#define MSG_CTRL_03_UNK_34 0x34
#define MSG_CTRL_03_UNK_40 0x40

extern u8 g_chocoboWorldChanged;
extern u8 D_801EC300;
extern u8 D_801EC301;
extern u32 D_80097424[];
extern u16 D_801EBD24[];
extern s32 D_801EC2E4;

typedef enum {
    SAVE_MENU_INIT = 0x00,
    SAVE_MENU_CARD_SELECT_FADE_IN = 0x01,
    SAVE_MENU_TITLE_INIT = 0x02,
    SAVE_MENU_UNK_03 = 0x03,
    SAVE_MENU_UNK_04 = 0x04,
    SAVE_MENU_UNK_05 = 0x05,
    SAVE_MENU_TITLE_INPUT = 0x06,
    SAVE_MENU_UNK_07 = 0x07,
    SAVE_MENU_CARD_SELECT_ENTER = 0x08,
    SAVE_MENU_CARD_CHECK_FAILED = 0x09,
    SAVE_MENU_UNK_0A = 0x0A,
    SAVE_MENU_UNK_0B = 0x0B,
    SAVE_MENU_CARD_SELECT_INPUT = 0x0C,
    SAVE_MENU_UNK_0D = 0x0D,
    SAVE_MENU_UNK_0E = 0x0E,
    SAVE_MENU_CHOCOBO_WAIT = 0x0F,
    SAVE_MENU_UNK_10 = 0x10,
    SAVE_MENU_UNK_11 = 0x11,
    SAVE_MENU_LIST_OPEN = 0x12,
    SAVE_MENU_LIST_PREPARE = 0x13,
    SAVE_MENU_LIST_CHECK_CARD = 0x14,
    SAVE_MENU_LIST_READ_DIRECTORY = 0x15,
    SAVE_MENU_LIST_NEXT_BLOCK = 0x16,
    SAVE_MENU_LIST_WAIT_CARD = 0x17,
    SAVE_MENU_LIST_WAIT_READ = 0x18,
    SAVE_MENU_UNK_19 = 0x19,
    SAVE_MENU_LIST_LOADED = 0x1A,
    SAVE_MENU_LIST_ENTER = 0x1B,
    SAVE_MENU_UNK_1C = 0x1C,
    SAVE_MENU_LIST_SHOW = 0x1D,
    SAVE_MENU_LIST_INPUT = 0x1E,
    SAVE_MENU_NO_CARD = 0x1F,
    SAVE_MENU_NO_CARD_WAIT = 0x20,
    SAVE_MENU_PAGE_LEFT_START = 0x21,
    SAVE_MENU_PAGE_LEFT_SLIDE = 0x22,
    SAVE_MENU_PAGE_RIGHT_START = 0x23,
    SAVE_MENU_PAGE_RIGHT_SLIDE = 0x24,
    SAVE_MENU_FORMAT_PROMPT_OPEN = 0x25,
    SAVE_MENU_UNK_26 = 0x26,
    SAVE_MENU_UNK_27 = 0x27,
    SAVE_MENU_UNK_28 = 0x28,
    SAVE_MENU_UNK_29 = 0x29,
    SAVE_MENU_UNK_2A = 0x2A,
    SAVE_MENU_UNK_2B = 0x2B,
    SAVE_MENU_FORMAT_OK = 0x2C,
    SAVE_MENU_UNK_2D = 0x2D,
    SAVE_MENU_FORMAT_FAILED = 0x2E,
    SAVE_MENU_UNK_2F = 0x2F,
    SAVE_MENU_NO_EMPTY_BLOCKS = 0x30,
    SAVE_MENU_NO_SAVE_DATA = 0x31,
    SAVE_MENU_MESSAGE_WAIT = 0x32,
    SAVE_MENU_OVERWRITE_OPEN = 0x33,
    SAVE_MENU_OVERWRITE_INPUT = 0x34,
    SAVE_MENU_SAVE_CHECK_FORMAT = 0x35,
    SAVE_MENU_UNK_36 = 0x36,
    SAVE_MENU_UNK_37 = 0x37,
    SAVE_MENU_SAVE_WRITE = 0x38,
    SAVE_MENU_SAVE_WRITE_DONE = 0x39,
    SAVE_MENU_UNK_3A = 0x3A,
    SAVE_MENU_UNK_3B = 0x3B,
    SAVE_MENU_UNK_3C = 0x3C,
    SAVE_MENU_UNK_3D = 0x3D,
    SAVE_MENU_UNK_3E = 0x3E,
    SAVE_MENU_SAVE_WRITE_2 = 0x3F,
    SAVE_MENU_UNK_40 = 0x40,
    SAVE_MENU_SAVE_DONE = 0x41,
    SAVE_MENU_SAVE_FAILED = 0x42,
    SAVE_MENU_SAVE_NO_ROOM = 0x43,
    SAVE_MENU_UNK_44 = 0x44,
    SAVE_MENU_LOAD_OPEN = 0x45,
    SAVE_MENU_UNK_46 = 0x46,
    SAVE_MENU_UNK_47 = 0x47,
    SAVE_MENU_LOAD_WAIT = 0x48,
    SAVE_MENU_LOAD_VERIFY = 0x49,
    SAVE_MENU_LOAD_READ_FAILED = 0x4A,
    SAVE_MENU_LOAD_DAMAGED = 0x4B,
    SAVE_MENU_UNK_4C = 0x4C,
    SAVE_MENU_CHOCOBO_CHANGED = 0x4D,
    SAVE_MENU_UNK_4E = 0x4E,
    SAVE_MENU_EXIT_START = 0x4F,
    SAVE_MENU_EXIT = 0x50,
} SaveMenuState;

typedef enum {
    BLOCK_UNUSED = 0,
    BLOCK_FF8_SAVE = 1,
    BLOCK_DAMAGED = 2,
    BLOCK_OTHER_TITLE = 3,
    BLOCK_NO_CARD = 4,
    BLOCK_CHOCOBO_WORLD = 5,
    BLOCK_CHOCOBO_WORLD_FAILED = 6,
} BlockStatus;

typedef struct {
    /** 0x00 */ s32 task[4];
    /** 0x10 */ u16 state;
    /** 0x12 */ u8 pad12[0xE];
    /** 0x20 */ u8 *helpMsg;
    /** 0x24 */ u8 *infoMsg;
    /** 0x28 */ s32 fileHandle;
    /** 0x2C */ u8 hasPocketStation[2];
    /** 0x2E */ u8 cardStatus[2];
    /** 0x30 */ u16 cardColumnWidth; // on the memory card select screen, box for the "Final Fantasy VIII" text
    /** 0x32 */ u16 cardColumnX; // x position of the column holding the memory card boxes on memory card select screen
    /** 0x34 */ u16 chocoboColumnWidth; // on memory card select screen, box width for Chocobo world container
    /** 0x36 */ u16 chocoboColumnX; // on memory card select screen, x position of the chocobo world column
    /** 0x38 */ u16 slotLabelWidth; // on the memory card select screen, box for the Slot 1/Slot 2 text
    /** 0x3A */ u8 unk3A;
    /** 0x3B */ u8 unk3B;
    /** 0x3C */ s16 timer;
    /** 0x3E */ u16 progress;
    /** 0x40 */ u16 progressLimit;
    /** 0x42 */ s16 pageSlide;
    /** 0x44 */ u8 pad44[2];
    /** 0x46 */ s16 brightness;
    /** 0x48 */ u8 layout;
    /** 0x49 */ u8 isLoading;
    /** 0x4A */ u8 selectedBlock;
    /** 0x4B */ u8 anyCardReady;
    /** 0x4C */ u8 unk4C;
    /** 0x4D */ u8 freeBlocks;
    /** 0x4E */ u8 scanBlock;
    /** 0x4F */ u8 yesNoCursor;
    /** 0x50 */ u8 titleCursor;
    /** 0x51 */ u8 showProgress;
    /** 0x52 */ u8 savedPopupTimer;
    /** 0x53 */ u8 cardReadyResult;
    /** 0x54 */ u8 noCardPolls;
    /** 0x55 */ u8 showChocoboColumn;
    /** 0x56 */ u8 columnCursor;
    /** 0x57 */ u8 pollPort;
    /** 0x58 */ u8 selectedCard;
    /** 0x59 */ u8 unk59;
    /** 0x5A */ u16 writeSize;
    /** 0x5C */ u16 titleMenuX;
    /** 0x5E */ u8 readRetries;
} SaveMenuCtx;

typedef struct {
    /** 0x00 */ DR_TPAGE tpage;
    /** 0x08 */ u8 r0;
    /** 0x09 */ u8 g0;
    /** 0x0A */ u8 b0;
    /** 0x0B */ u8 code;
    /** 0x0C */ s16 x0;
    /** 0x0E */ s16 y0;
    /** 0x10 */ u8 u0;
    /** 0x11 */ u8 v0;
    /** 0x12 */ u16 clut;
    /** 0x14 */ s16 w;
    /** 0x16 */ s16 h;
} func_801E6B1C_prim;

typedef struct {
    /** 0x00 */ u8 magic[2]; // "SC"
    /** 0x02 */ u8 type;
    /** 0x03 */ u8 blockCount;
    /** 0x04 */ u8 documentName[64];
    /** 0x44 */ u8 pad44[12];
    /** 0x50 */ u16 fileListIconCount;
    /** 0x52 */ u8 fileType[4]; // "MCX0" in a PocketStation program, "CRD0" in a data file
    /** 0x56 */ u8 gameSelectionPageCount;
    /** 0x57 */ u8 deviceDriverCount;
    /** 0x58 */ u8 pad58[4];
    /** 0x5C */ u32 programStart;
    /** 0x60 */ u16 clut[16];
    /** 0x80 */ u8 icon[128]; // 16x16, 4 bits per pixel
    /** 0x100 */ u8 fileListIcon[128]; // 32x32, 1 bit per pixel, shown in the PocketStation's file list
} MemoryCardFileHeader; // PS1 specific header

typedef struct {
    /** 0x00 */ u16 checksum;
    /** 0x02 */ u16 writeMarker;
    /** 0x04 */ u16 locationId;
    /** 0x06 */ u16 leaderHp;
    /** 0x08 */ u16 leaderMaxHp;
    /** 0x0A */ u16 saveCount;
    /** 0x0C */ u32 gil;
    /** 0x10 */ u32 playTimeSeconds;
    /** 0x14 */ u8 leaderLevel;
    /** 0x15 */ u8 partyCharacterIds[3];
    /** 0x18 */ u8 squallName[12];
    /** 0x24 */ u8 rinoaName[12];
    /** 0x30 */ u8 angeloName[12];
    /** 0x3C */ u8 bokoName[12];
    /** 0x48 */ u8 disc;
    /** 0x49 */ u8 pad49[3];
    /** 0x4C */ u32 saveSequence;
    /** 0x50 */ u8 pad50[2];
    /** 0x52 */ u8 unk52[4];
    /** 0x56 */ u8 pad56[0x2A];
} SaveBlockHeader;

typedef struct {
    /** 0x000 */ MemoryCardFileHeader card;
    /** 0x180 */ SaveBlockHeader save;
} SaveHeaders;

#define SAVE_BLOCK_HEADERS ((SaveBlockHeader *)MENU_LOAD_BUFFER_ADDR)

#define SAVE_MARKER_COMPLETE 0x08FF
#define SAVE_MARKER_INCOMPLETE 0xFFFF

#define SJIS_DIGIT_ZERO 0x824F // https://en.wikipedia.org/wiki/Shift_JIS

typedef struct {
    /** 0x0000 */ GameState state;
    /** 0x13A0 */ u16 checksum;
} SaveData;

typedef struct {
    /** 0x0000 */ MemoryCardFileHeader card;
    /** 0x0180 */ SaveData data;
} SaveFile;

typedef struct {
    /** 0x00 */ s32 task[4];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[4];
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u8 pad1C[4];
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ u8 *unk24;
    /** 0x28 */ u8 pad28[4];
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 unk3A;
    /** 0x3B */ u8 unk3B;
    /** 0x3C */ u8 unk3C;
    /** 0x3D */ u8 unk3D;
    /** 0x3E */ u8 unk3E;
    /** 0x3F */ s8 unk3F;
    /** 0x40 */ u8 pad40;
    /** 0x41 */ u8 unk41;
    /** 0x42 */ u8 unk42;
    /** 0x43 */ u8 pad43;
    /** 0x44 */ u8 unk44;
    /** 0x45 */ u8 unk45;
    /** 0x46 */ s8 unk46;
    /** 0x47 */ s8 unk47;
    /** 0x48 */ u8 unk48;
    /** 0x49 */ u8 unk49;
    /** 0x4A */ u8 unk4A;
    /** 0x4B */ u8 unk4B;
    /** 0x4C */ u8 pad4C[2];
    /** 0x4E */ u8 unk4E;
    /** 0x4F */ u8 unk4F;
    /** 0x50 */ u8 unk50[4];
    /** 0x54 */ s16 unk54;
    /** 0x56 */ u8 unk56;
} func_801E7BE8_arg0;

#define FUNC_801EAE98_RESULT_FLAG_UNK10 0x10
#define FUNC_801E7BE8_UNK45_FLAG_0 (1 << 0)
#define FUNC_801E7BE8_UNK45_FLAG_1 (1 << 1)
#define FUNC_801E7BE8_UNK45_FLAG_2 (1 << 2)
#define FUNC_801E7BE8_UNK45_FLAG_3 (1 << 3)
#define CHOCOBO_WORLD_FLAG_2 (1 << 2)
#define CHOCOBO_LEVEL_MAX 100

#define FUNC_801EB890_MUL 9U
#define FUNC_801EB890_SHIFT 7
#define FUNC_801EB890_SCALE 10
#define FUNC_801EB890_BIAS 0x200

#define CARD_STATUS_UNK2 2

#define FUNC_801E6204_LABEL_X_OFFSET 24
#define FUNC_801E6204_LABEL_Y_OFFSET 21
#define FUNC_801E6204_BOX_WIDTH 336
#define FUNC_801E6204_BOX_HEIGHT 53
#define FUNC_801E6204_RGB_HALF_MASK 0x7F7F7F
#define FUNC_801E6204_RGB_QUARTER_MASK 0x3F3F3F
#define FUNC_801E6204_DIM_COLOR(color) (((((color) >> 1) & FUNC_801E6204_RGB_HALF_MASK) + (((color) >> 2) & FUNC_801E6204_RGB_QUARTER_MASK)) | ((color) & COLOUR_WORD_CODE))

#define FUNC_801E700C_BOX_PADDING 14 // added to a label's text width to get its box width
#define FUNC_801E700C_SCREEN_WIDTH 384
#define FUNC_801E700C_HALF_WIDTH (FUNC_801E700C_SCREEN_WIDTH / 2)
#define FUNC_801E9DE8_SCREEN_WIDTH 384
#define FUNC_801E9DE8_TEXT_ID 3
#define FUNC_801E9DE8_LINE_HEIGHT 13
#define FUNC_801E9DE8_HEIGHT_ROUNDING 4
#define FUNC_801E9DE8_HEIGHT_SHIFT 4
#define FUNC_801E9DE8_TEXT_Y_OFFSET 9
#define FUNC_801E9DE8_BOX_MARGIN 10 // gap between the box's left edge and the text
#define FUNC_801E9DE8_BOX_PADDING_W 20
#define FUNC_801E9DE8_BOX_PADDING_H 18

#define MEMORY_CARD_BLOCK_COUNT 15
#define BLOCK_ROWS_PER_PAGE 3
#define FUNC_801E653C_ROW_SPACING 53
#define FUNC_801E653C_LIST_X 24
#define FUNC_801E653C_LIST_Y 56
#define FUNC_801E653C_SLIDE_WIDTH 384
#define FUNC_801E653C_BOX_X 16
#define FUNC_801E653C_BOX_W 352
#define FUNC_801E653C_BOX_H 79

typedef struct {
    /** 0x00 */ u8 pad0[0x52];
    /** 0x52 */ u8 unk52[4];
    /** 0x56 */ u8 pad56[0x2A];
} func_801E7BE8_sp40;

typedef union {
    /** 0x00 */ ChocoboWorldData unk0;
    struct {
        /** 0x00 */ u8 pad0[3];
        /** 0x03 */ u8 unk3;
        /** 0x04 */ char unk4[0xA];
        /** 0x0E */ u8 unkE;
        /** 0x0F */ u8 padF[0x19];
        /** 0x28 */ s32 unk28;
    } unk;
} func_801E7BE8_D_801D1000;

typedef struct {
    /** 0x00 */ u8 pad0[0x17];
    /** 0x17 */ u8 unk17;
    /** 0x18 */ u8 pad18[0x2C];
} D_801EBD5C_Entry;

// The window size is written as one word across the two s16 fields.
typedef union {
    /** 0x00 */ s32 word;
    /** 0x00 */ struct {
        /** 0x00 */ s16 w;
        /** 0x02 */ s16 h;
    } sv;
} func_801E9F10_wh;

extern u8 D_80085148[];
extern u32 g_highestSaveSequence;
extern u8 g_memoryCardBlockStatus[];
extern MemoryCardFileHeader *g_saveHeaderTemplates[16];
extern u8 D_801EBD34[];
extern u16 D_801EC290;
extern u16 D_801EC292;
extern u16 D_80083792[];
extern char D_801EB9E0[];
extern char D_801EB9E4[];
extern char D_8005624C[];
extern char D_80056260[];
extern u8 D_801EBD3C[];
extern ST_D_801FAB98 D_801EBD38[2];
extern u16 D_801EBD4C[];
extern u16 D_801EBD54[];
extern D_801EBD5C_Entry D_801EBD5C[];
extern u8 D_801EC08C[];
extern struct DIRENTRY D_801EC2B0;
extern s32 D_801EC2D0;
extern u16 D_801EC2E0;
extern u8 D_801EC2F4;
extern s32 D_801EC2F8;

void initCardDataBlock(void);
void initCardEventHandlers(void);
void dispatchVsyncCallback(void);
s32 pollCardStatus(s32);
s32 openFirstFileRetry(s32, char *, struct DIRENTRY *);
s32 cardNextFile(struct DIRENTRY *);
s32 compareBytes(void *, void *, s32);
s32 readCardFileSync(s32, char *, void *, s32, s32);
s32 pollCardEventsDiscard(void);
void closeFileDescriptorWrapper(s32);
s32 createCardFile(s32, char *, s32);
s32 writeCardSector(s32, char *, s32, s32, s32);
static void func_801EAE74(void);
static void func_801EAE4C(void);
s32 func_801E6BE0(SaveMenuCtx *ctx, s32 arg1, s32 arg2);
static s32 func_801E5A8C(SaveMenuCtx *, s32, s32);
static s32 func_801E5464(s32, s32, s32, s32, u8 *);
s32 func_801E5510(SaveMenuCtx *, s32, s32, s32, s32);
void *func_801E55C4(SaveMenuCtx *, void *, void *, s32, s32, s32);
s32 func_801E5688(SaveMenuCtx *, s32, s32, s32, s32, s32);
s32 func_801E579C(SaveMenuCtx *, s32, s32, s32, s32, s32);
s32 func_801E6204(SaveMenuCtx *, s32, s32, s32, s32, s32);
s32 func_801E5BCC(s32, s32, s32, s32, s32);
s32 func_801E5C38(s32, s32, s32, s32, s32);
s32 func_801E5D04(s32, s32, s32, s32, s32);
s32 func_801E5DC4(s32, s32, s32, s32, s32);
s32 func_801E5E30(s32, s32, s32, s32, s32);
s32 func_801E5EE0(s32, s32, s32, s32, s32);
s32 func_801E6060(s32, s32, s32, s32, s32);
static s32 func_801E613C(s32, s32, s32, s32, s32);
s32 func_801E653C(SaveMenuCtx *, s32, s32);
s32 func_801E6754(SaveMenuCtx *, s32, s32);
s32 func_801E6918(s32, s32, s32);
s32 func_801E6A80(s32, s32, s32, s32);
void func_801E700C(s32 arg0, SaveMenuCtx *ctx);
void func_801F7954(void);
void func_801F7928(void);
static void func_801E73C0(void);
static void func_801E73E8(void);
static void func_801E7408(void);
static s32 GetHeaderSize(void);
static u8 *GetSaveMenuLabel(SaveMenuText id);
static s32 func_801EB458(u8 arg0);
static MemoryCardFileHeader *GetSaveErrorHeader(void);
static void func_801E283C(void);
static void LoadInitOut(void);
static s32 BuildSaveHeaders(s32 slot, SaveHeaders *dst);
static s32 BuildSaveFile(s32 slot, u8 *dst);
void func_801E2DDC(SaveMenuCtx *);
s32 func_801E2E9C(SaveMenuCtx *);
void func_801E2F6C(void);

static void DrawHandPointer(SaveMenuCtx *ctx, s32 slot, s32 column);
static u8 *func_801E2ECC(SaveMenuCtx *a0, s32 a1);
static s32 func_801E3098(SaveMenuCtx *ctx);
static void func_801E7B18(s32 a0);
static s32 func_801E7A84(func_801E7BE8_arg0 *a0, func_801E7BE8_D_801D1000 *a1);
static D_801EBD5C_Entry *func_801E7B40(s32 a0);
static void func_801E7BE8(func_801E7BE8_arg0 *arg0);
static void func_801EB890(void);
static void func_801EB6B4(void);
static void *func_801EA904(SaveMenuCtx *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801EA180(SaveMenuCtx *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
// Only this file calls these. Declared static, they would warn as used but never defined while their bodies are INCLUDE_ASM.
void *func_801EA4E0(SaveMenuCtx *, void *, void *, s32, s32);
void *func_801EA640(SaveMenuCtx *, void *, void *, s32, s32);
s32 func_801EA034(s32, s32, s32, s32, s32);
static void *func_801E9DE8(void *arg0, void *arg1, s32 arg2, s32 arg3, u32 arg4);
static void *func_801E9F10(void *arg0, void *arg1, s32 arg2, s32 arg3, u32 arg4);
static s32 func_801EB334(s32 a0);
static s32 func_801EB1DC(s32 arg0);
static void func_801EB1AC(s32 arg0, u8 *arg1, s32 arg2);
static s32 func_801EB270(u8 arg0, s32 arg1);
s32 readCardCreate(s32, char *, void *, s32, s32);
s32 func_801E760C(func_801E7BE8_arg0 *);
s32 func_801E76C4(func_801E7BE8_arg0 *, func_801E7BE8_D_801D1000 *);
void func_801E7830(ChocoboWorldData *);
void func_801E7938(func_801E7BE8_arg0 *, s32, s32);
s32 func_801E79CC(func_801E7BE8_arg0 *, func_801E7BE8_D_801D1000 *);
void func_801E7B5C(func_801E7BE8_arg0 *);
s32 func_801E6B1C(s32, func_801E6B1C_prim *, s32);
s32 func_801EAE98(s32);
s32 func_801EB00C(s32, s32, s32, s32);
s32 func_801EB054(s32, s32);
SpriteTable *func_801E9AD0(void);
void *func_801E9ADC(void *, TSPRT *, MenuDisplayConfig *, u32, MagazinePageEntry *);
void *func_801E9BC4(void *, void *, MenuDisplayConfig *, u32, MagazinePageEntry *);

static SaveBlockHeader *GetSaveBlockHeader(s32 block) {
    return &SAVE_BLOCK_HEADERS[block];
}

static void SetChocoboWorldChanged(void) {
    g_chocoboWorldChanged = 1;
}

static s32 GetHeaderSize(void) {
    return sizeof(MemoryCardFileHeader);
}

static MemoryCardFileHeader *GetSaveErrorHeader(void) {
    return g_saveHeaderTemplates[0];
}

static void func_801E283C(void) {
    u8 *buf = (u8 *)MENU_SUBOVERLAY_ADDR;
    s32 count;

    for (count = MENU_LOAD_BUFFER_ADDR - MENU_SUBOVERLAY_ADDR; count > 0; count--) {
        *buf++ = 0;
    }
}

static void LoadInitOut(void) {
    s32 id = DISC_FILE_INIT_OUT;
    s32 size;

    func_801E283C();
    LoadDiscFile(id, MENU_SUBOVERLAY_ADDR);
    while (pollCdReadStatus() != 0);
    size = D_80097424[id * 2];
    btlMemcpyForward((u8 *)MENU_SUBOVERLAY_ADDR, (u8 *)g_gameState.gfs, size);
}

static u8 *WriteTwoDigitNumber(u8 *dst, s32 value) {
    s32 tens = value / 10;
    s32 ones = value % 10;

    // The SJIS encoding has 0-9 all in a row, use encoded 0 as offset and add number
    tens += SJIS_DIGIT_ZERO;
    ones += SJIS_DIGIT_ZERO;
    *dst++ = tens >> 8;
    *dst++ = tens;
    *dst++ = ones >> 8;
    *dst++ = ones;
    return dst;
}

static s32 IsSaveFullyWritten(s32 block) {
    return GetSaveBlockHeader(block)->writeMarker == SAVE_MARKER_COMPLETE;
}

/**
 * @brief Build the headers of a save file.
 *
 * The title shows the play time, and the save is marked as fully written. It also lists the block as an FF8 save.
 *
 * @param slot Save slot on the memory card, 0 to 14.
 * @param dst Buffer for the headers.
 * @return Number of bytes to write to the card.
 */
static s32 BuildSaveHeaders(s32 slot, SaveHeaders *dst) {
    SaveBlockHeader *saveHeader;
    u32 playTime;
    u8 *cursor;
    s32 hours;
    s32 minutes;

    // Copy this block's card header template, then its save header marked as fully written.
    slot++;
    cursor = (u8 *)g_saveHeaderTemplates[slot];
    saveHeader = GetSaveBlockHeader(slot - 1);
    saveHeader->writeMarker = SAVE_MARKER_COMPLETE;
    btlMemcpyForward(cursor, (u8 *)&dst->card, sizeof(dst->card));
    btlMemcpyForward((u8 *)saveHeader, (u8 *)&dst->save, sizeof(dst->save));

    // Play time in minutes. The counter ticks every 59.8 frames, so a minute is 60 ticks on NTSC and 50 on PAL.
    playTime = saveHeader->playTimeSeconds;
    if (GetVideoMode() == MODE_NTSC) {
        playTime /= 60;
    } else {
        playTime /= 50;
    }

    // Append the play time to the title as hours and minutes, at most 99:59.
    cursor = dst->card.documentName;
    cursor += btlStrlen(cursor);
    playTime = min(playTime, 5999);
    minutes = playTime % 60;
    hours = playTime / 60;
    cursor = WriteTwoDigitNumber(cursor, hours);
    btlStrcat2(cursor, D_801EBD34);
    WriteTwoDigitNumber(cursor + btlStrlen(cursor), minutes);

    g_memoryCardBlockStatus[slot - 1] = BLOCK_FF8_SAVE;
    return sizeof(*dst);
}

/**
 * @brief Build a whole save file from the current game state.
 *
 * The file is the card header, then the game state with its checksum, padded with zeros to a whole card frame.
 * It starts with the error header and the save marked as not fully written, until BuildSaveHeaders writes the
 * slot's own headers. It also updates the save list's copy of the slot's header.
 *
 * @param slot Save slot on the memory card, 0 to 14.
 * @param dst Buffer for the file.
 * @return Number of bytes to write to the card.
 */
static s32 BuildSaveFile(s32 slot, u8 *dst) {
    MemoryCardFileHeader *src;
    SaveData *save;
    s32 i;
    s32 leader;
    s32 id;

    // Clear the buffer, so the file is padded with zeros up to a whole card frame.
    src = g_saveHeaderTemplates[0];
    func_801E283C();

    // Start with the error header, which the second write replaces with the slot's own header.
    btlMemcpyForward((u8 *)src, dst, sizeof(MemoryCardFileHeader));
    dst += sizeof(MemoryCardFileHeader);

    // Copy the game state after the card header.
    g_gameState.saveCount++;
    btlMemcpyForward((u8 *)&g_gameState, dst, sizeof(SaveData));
    save = (SaveData *)dst;

    // Checksum the state from the GF records to the end, and mark the save as not fully written yet.
    save->checksum = 0;
    leader = func_800377B4(0x1350, (u8 *)save->state.gfs);
    save->state.checksum = leader;
    save->checksum = leader;
    save->state.writeMarker = SAVE_MARKER_INCOMPLETE;

    // Fill in the summary that the save list shows. The leader is the first filled party slot.
    leader = 0;
    for (i = 0; i < 3; i++) {
        if (save->state.mainData.party.partyMembers[i] != 0xFF) {
            leader = i;
            break;
        }
    }
    save->state.leaderLevel = g_battleChars.chars[leader].currentLevel;
    for (i = 0; i < 3; i++) {
        id = save->state.mainData.party.partyMembers[i];
        if (id != 0xFF) {
            id = save->state.chars[id].characterId;
        }
        save->state.partyCharacterIds[i] = id;
    }
    save->state.leaderHp = g_battleChars.chars[leader].currentHp;
    save->state.leaderMaxHp = g_battleChars.chars[leader].maxHp;
    if (g_gameState.mainData.partyLockFlag & PARTY_LOCK_LOCKED) {
        save->state.gil = save->state.mainData.party.dreamGil;
    } else {
        save->state.gil = save->state.mainData.party.gil;
    }
    save->state.playTimeSeconds = save->state.mainData.playTimeSeconds;
    save->state.saveSequence = ++g_highestSaveSequence;

    // Update the save list's copy of this slot's header.
    btlMemcpyForward((u8 *)save, (u8 *)GetSaveBlockHeader(slot), sizeof(SaveBlockHeader));

    // The card writes whole frames.
    return (sizeof(SaveFile) + MEMORY_CARD_FRAME_SIZE - 1) / MEMORY_CARD_FRAME_SIZE * MEMORY_CARD_FRAME_SIZE;
}

static u8 *GetSaveMenuLabel(SaveMenuText id) {
    return func_801F08D4(MENU_TEXT_TABLE_MNGRP, MNGRP1_SECTION_SAVE_MENU, id, MENU_TEXT_LABEL);
}

static u8 *GetSaveMenuHelpText(SaveMenuText id) {
    return func_801F08D4(MENU_TEXT_TABLE_MNGRP, MNGRP1_SECTION_SAVE_MENU, id, MENU_TEXT_HELP);
}

static void DrawHandPointer(SaveMenuCtx *ctx, s32 slot, s32 column) {
    s32 y = slot ? 152 : 100;
    s32 x = column ? ctx->chocoboColumnX + 7 : ctx->cardColumnX + 7;

    func_801F0994(0, x, y);
}

/**
 * @brief Draw the title menu's hand pointer next to a row.
 *
 * @param brightness The hand's brightness in fixed point. ONE (4096) draws it at
 * full brightness, and 0 makes it black.
 * @param x The screen X the hand points at.
 * @param row 0 for NEW GAME, 1 for Continue.
 */
static void DrawTitleHandPointer(s32 brightness, s32 x, s32 row) {
    func_801F0954(1, brightness, x, row * 24 + 163);
}

static void DrawHandPointerAtMemoryCardBlock(s32 block) {
    func_801F0994(0, 34, (block % 3) * 53 + 60);
}

/**
 * @brief Process memory card read result and update save slot status.
 *
 * Reads card data via func_801EAE98 using a0[0x57] as the read mode.
 * If read succeeds, extracts status bits and stores them:
 * - Mode 0 (first read): stores to a0[0x2E], a0[0x2C], clears
 *   D_80085148 if no data, sets a0[0x57] to 0x10
 * - Mode != 0 (second read): stores to a0[0x2F], a0[0x2D], clears
 *   D_80085149 if no data, sets a0[0x57] to 0
 *
 * @param ctx Save context pointer.
 */
void func_801E2DDC(SaveMenuCtx *ctx) {
    s32 status;

    status = func_801EAE98(ctx->pollPort);
    if (status != -1) {
        // pollPort holds a Psy-Q memory card channel: 0x00 is card slot 1, 0x10 is card slot 2.
        // The two slots are written out separately because an indexed form doesn't match.
        if (ctx->pollPort == 0) {
            ctx->cardStatus[0] = status & ~FUNC_801EAE98_RESULT_FLAG_UNK10;
            if (ctx->cardStatus[0] != 0) {
                D_80085148[0] = 0;
            }
            if (status & FUNC_801EAE98_RESULT_FLAG_UNK10) {
                ctx->hasPocketStation[0] = 1;
            } else {
                ctx->hasPocketStation[0] = 0;
            }
            ctx->pollPort = 0x10;
        } else {
            ctx->cardStatus[1] = status & ~FUNC_801EAE98_RESULT_FLAG_UNK10;
            if (ctx->cardStatus[1] != 0) {
                D_80085148[1] = 0;
            }
            if (status & FUNC_801EAE98_RESULT_FLAG_UNK10) {
                ctx->hasPocketStation[1] = 1;
            } else {
                ctx->hasPocketStation[1] = 0;
            }
            ctx->pollPort = 0;
        }
    }
}

/**
 * @brief Check save slot validity flags and store result.
 *
 * Sets a0[0x4B] to 1 if either a0[0x2E] or a0[0x2F] is less than 2,
 * otherwise stores (a0[0x2E] < 2).
 *
 * @param a0 Save context pointer.
 * @return The stored flag value.
 */
/**
 * @brief Check if either save slot flag indicates availability.
 *
 * If byte at a0+0x2F >= 2, result is 1. Otherwise result is
 * whether byte at a0+0x2E < 2. Stores and returns the result.
 *
 * @param a0 Save context pointer.
 * @return 1 if available, 0 otherwise.
 */
s32 func_801E2E9C(SaveMenuCtx *ctx) {
    s32 ready;
    u32 status;

    status = ctx->cardStatus[0];
    ready = status < 2;
    status = ctx->cardStatus[1];
    if (status < 2) {
        ready = 1;
    }
    ctx->anyCardReady = ready;
    return ready;
}

/**
 * @brief Select and decode a string ID based on save slot status.
 *
 * Reads the active slot index from a0[0x58], checks the status byte
 * at offset 0x2E of that slot. Depending on a1 (mode selector):
 * - a1 != 0: checks slot status and sub-status byte at 0x2C
 *   to determine string ID (0x20 or 0x25)
 * - a1 == 0: checks slot status and flag at a0[0x49]
 *   to determine string ID (0x28, 0x1F, or 0x0A)
 *
 * @param a0 Save context pointer.
 * @param a1 Mode selector (0 or non-zero).
 * @return Decoded string pointer.
 */
static u8 *func_801E2ECC(SaveMenuCtx *a0, s32 a1) {
    s32 idx;
    s32 v0;

    idx = a0->selectedCard;
    v0 = a0->cardStatus[idx];

    if (a1 != 0) {
        if ((u32)v0 < 2) {
            if (a0->hasPocketStation[idx] == 1) {
                return GetSaveMenuHelpText(0x20);
            }
            return GetSaveMenuLabel(0x25);
        }
        return GetSaveMenuLabel(0x25);
    } else {
        if ((u32)v0 < 2) {
            s32 id = 0x1F;
            if (a0->isLoading == 1) {
                id = 0x28;
            }
            return GetSaveMenuHelpText(id);
        }
        return GetSaveMenuLabel(0x0A);
    }
}

void func_801E2F6C(void) {
    s32 i;
    u8 member;

    copyString(g_gameState.squallName, GetSaveMenuLabel(SAVE_TEXT_SQUALL));
    copyString(g_gameState.rinoaName, GetSaveMenuLabel(SAVE_TEXT_RINOA));
    copyString(g_gameState.angeloName, GetSaveMenuLabel(SAVE_TEXT_ANGELO));
    copyString(g_gameState.bokoName, GetSaveMenuLabel(SAVE_TEXT_BOKO));
    copyString(g_gameState.mainData.party.grieverName, GetSaveMenuLabel(SAVE_TEXT_GRIEVER));
    for (i = 0; i < 3; i++) {
        member = g_gameState.mainData.party.partyMembers[i];
        if (member != 0xFF && !(g_gameState.chars[member].exists & CHAR_FLAG_PRESENT)) {
            g_gameState.mainData.party.partyMembers[i] = 0xFF;
        }
        member = g_gameState.battleParty[i];
        if (member != 0xFF && !(g_gameState.chars[member].exists & CHAR_FLAG_PRESENT)) {
            g_gameState.battleParty[i] = 0xFF;
        }
    }
    g_gameState.writeMarker = 0x8FF;
}

static s32 func_801E3098(SaveMenuCtx *ctx) {
    struct DIRENTRY dirEntry;
    char fileNames[16][32];
    char searchPattern[32];
    char slotName[32];
    char slotName2[32];
    char slotName3[32];
    char slotName4[32];
    char slotName5[32];
    MenuDisplayConfig *cfg;
    SaveData *save;
    s32 result;
    u16 *stepPtr;
    u8 *slotStates;
    s32 hasSharedFile;
    s32 sum0;
    s32 sum1;
    char (*nameTable)[32];
    s32 blocksLeft;
    s32 row;
    u16 state;
    u16 inputRepeat;
    u16 inputNew;
    u16 repeat;
    s32 one;
    s32 slotAvailable;
    // One result variable per case: sharing a single variable changes the register allocation.
    s32 poll1;
    s32 poll2;
    s32 poll3;
    s32 poll4;
    s32 poll5;
    s32 poll6;
    s32 poll7;
    s32 poll8;
    s32 poll9;
    s32 poll10;
    s32 poll11;
    s32 poll12;
    s32 poll13;
    s32 poll14;
    s32 poll15;
    s32 poll16;
    s32 slotStatus;
    s32 blockSize;
    s32 writeSize;
    s32 writeSize2;
    s32 fileFound;
    s32 usedBytes;
    s32 checksum;
    s32 fileCount;
    s32 matchCount;
    s32 usedCount;
    s32 slotB;
    s32 freeCount;
    s32 partial;
    s32 i;
    s32 slotIndex;
    s32 clearSlot;
    s32 slot;
    s32 fillSlot;
    s32 j;
    s32 rowUp;
    s32 rowDown;
    s32 moved;
    s32 colUp;
    s32 colDown;

    result = 1;
    stepPtr = &ctx->state;
    cfg = &g_menuDisplayCfg;
    inputRepeat = cfg->inputRepeat;
    inputNew = cfg->inputNew;
    state = *stepPtr;

dispatch:
    switch (state) {
    case SAVE_MENU_INIT:
        if (ctx->isLoading == 1) {
            ctx->selectedBlock = 0xFF;
            *stepPtr = SAVE_MENU_TITLE_INIT;
            break;
        }
        ctx->selectedBlock = 0xFF;
        *stepPtr = SAVE_MENU_CARD_SELECT_FADE_IN;
        ctx->cardStatus[0] = 3;
        ctx->cardStatus[1] = 3;
        ctx->hasPocketStation[0] = 0;
        ctx->hasPocketStation[1] = 0;
        ctx->selectedCard = 0;
        initCardDataBlock();
        func_801EAE74();
        break;
    case SAVE_MENU_CARD_SELECT_FADE_IN:
        ctx->layout = 1;
        ctx->brightness += 0x199;
        func_801E2DDC(ctx);
        ctx->helpMsg = func_801E2ECC(ctx, ctx->columnCursor);
        if (ctx->brightness >= 0x1000) {
            ctx->brightness = 0x1000;
            *stepPtr = SAVE_MENU_CARD_SELECT_ENTER;
        }
        func_801F0948(ctx->brightness);
        DrawHandPointer(ctx, ctx->selectedCard, ctx->columnCursor);
        break;
    case SAVE_MENU_TITLE_INIT:
        one = 1;
        initCardEventHandlers();
        if (ctx->isLoading == one) {
            func_801F1DB0(0);
        }
        ctx->pollPort = 0;
        ctx->layout = 0;
        ctx->titleCursor = one;
        initCardDataBlock();
        func_801EAE74();
        DrawTitleHandPointer(0, ctx->titleMenuX, ctx->titleCursor);
        *stepPtr = SAVE_MENU_UNK_03;
        break;
    case SAVE_MENU_UNK_03:
        func_801E2DDC(ctx);
        func_801E2E9C(ctx);
        if (pollCdReadStatus() == 0) {
            *stepPtr = SAVE_MENU_UNK_04;
        }
        DrawTitleHandPointer(0, ctx->titleMenuX, ctx->titleCursor);
        break;
    case SAVE_MENU_UNK_04:
        func_801E2DDC(ctx);
        func_801E2E9C(ctx);
        ctx->brightness += 0x199;
        if (ctx->brightness >= 0x1000) {
            ctx->brightness = 0x1000;
            state = SAVE_MENU_UNK_05;
            goto dispatch;
        }
        DrawTitleHandPointer(ctx->brightness, ctx->titleMenuX, ctx->titleCursor);
        break;
    case SAVE_MENU_UNK_05:
        func_801E2DDC(ctx);
        func_801E2E9C(ctx);
        *stepPtr = SAVE_MENU_TITLE_INPUT;
    case SAVE_MENU_TITLE_INPUT:
        func_801E2DDC(ctx);
        slotAvailable = func_801E2E9C(ctx);
        ctx->helpMsg = func_801E2ECC(ctx, ctx->columnCursor);
        if (inputRepeat & (PADLup | PADLdown)) {
            ctx->unk4C = 0xFF;
            ctx->titleCursor = func_801F6768(inputRepeat, 2, ctx->titleCursor);
        }
        DrawTitleHandPointer(ctx->brightness, ctx->titleMenuX, ctx->titleCursor);
        if (inputNew & PADRdown) {
            if (ctx->titleCursor != 0) {
                if (slotAvailable != 0) {
                    sendSpuCommand(2);
                    func_801EAE4C();
                    initCardEventHandlers();
                    *stepPtr = SAVE_MENU_CARD_SELECT_ENTER;
                } else {
                    sendSpuCommand(5);
                }
            } else {
                *stepPtr = SAVE_MENU_UNK_07;
            }
        }
        break;
    case SAVE_MENU_UNK_07:
        playSoundEffect(0xC);
        playSoundEffect(0xD);
        playSoundEffect(0xE);
        playSoundEffect(0xF);
        func_801E73C0();
        func_801E73E8();
        LoadInitOut();
        func_801E7408();
        func_801E2F6C();
        setModeBit(1);
        func_801F7954();
        func_801F798C();
        func_801F7928();
        DrawTitleHandPointer(ctx->brightness, ctx->titleMenuX, ctx->titleCursor);
        D_80085148[0] = 0;
        D_80085148[1] = 0;
        *stepPtr = SAVE_MENU_EXIT_START;
        break;
    case SAVE_MENU_CARD_SELECT_ENTER:
        ctx->pollPort = 0;
        ctx->layout = 1;
        ctx->showProgress = 0;
        ctx->savedPopupTimer = 0;
        initCardDataBlock();
        func_801EAE74();
        *stepPtr = SAVE_MENU_CARD_SELECT_INPUT;
        DrawHandPointer(ctx, ctx->selectedCard, ctx->columnCursor);
        break;
    case SAVE_MENU_CARD_CHECK_FAILED:
        sendSpuCommand(5);
        ctx->layout = 3;
        ctx->showProgress = 0;
        ctx->timer = 60;
        ctx->helpMsg = 0;
        initCardDataBlock();
        func_801EAE74();
        *stepPtr = SAVE_MENU_UNK_0A;
    case SAVE_MENU_UNK_0A:
        func_801E2DDC(ctx);
        ctx->timer--;
        if (inputNew & (PADRup | PADRdown)) {
            func_801F7BEC(inputNew);
            ctx->timer = 0;
        }
        if (ctx->timer <= 0) {
            *stepPtr = SAVE_MENU_UNK_0B;
        }
        break;
    case SAVE_MENU_UNK_0B:
        ctx->layout = 1;
        ctx->cardStatus[ctx->selectedCard] = 3;
        ctx->hasPocketStation[ctx->selectedCard] = 0;
        D_80085148[ctx->selectedCard] = 0;
        ctx->selectedBlock = 0xFF;
        func_801E2DDC(ctx);
        state = SAVE_MENU_CARD_SELECT_ENTER;
        goto dispatch;
    case SAVE_MENU_CARD_SELECT_INPUT:
        func_801E2DDC(ctx);
        // The mask is redundant on a u16, but the original has this andi.
        repeat = inputRepeat & 0xFFFF;
        ctx->selectedCard = func_801F6768(repeat, 2, ctx->selectedCard);
        if (ctx->showChocoboColumn != 0) {
            ctx->columnCursor = func_801F6800(repeat, 2, ctx->columnCursor);
        }
        DrawHandPointer(ctx, ctx->selectedCard, ctx->columnCursor);
        ctx->helpMsg = func_801E2ECC(ctx, ctx->columnCursor);
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            if (ctx->isLoading == 0) {
                if (g_chocoboWorldChanged != 0) {
                    *stepPtr = SAVE_MENU_CHOCOBO_CHANGED;
                } else {
                    *stepPtr = SAVE_MENU_EXIT_START;
                }
            } else {
                *stepPtr = SAVE_MENU_TITLE_INIT;
            }
        }
        if (inputNew & PADRdown) {
            if (ctx->cardStatus[ctx->selectedCard] < 2) {
                if (ctx->columnCursor != 0) {
                    if (ctx->hasPocketStation[ctx->selectedCard] == 1) {
                        sendSpuCommand(2);
                        func_801EAE4C();
                        initCardEventHandlers();
                        dispatchVsyncCallback();
                        loadSubOverlay(7, 0x801CD000);
                        loadSubOverlay(0x5A, 0x801CE800);
                        loadOverlayWithTimCallback(0xC, 0x801D3000);
                        *stepPtr = SAVE_MENU_UNK_0D;
                    } else {
                        sendSpuCommand(5);
                    }
                } else {
                    func_801EAE4C();
                    initCardEventHandlers();
                    sendSpuCommand(2);
                    *stepPtr = SAVE_MENU_LIST_OPEN;
                }
            } else {
                sendSpuCommand(5);
            }
        }
        break;
    case SAVE_MENU_UNK_0D:
        ctx->brightness -= 0x199;
        if (ctx->brightness <= 0) {
            ctx->brightness = 0;
            *stepPtr = SAVE_MENU_UNK_0E;
        }
        func_801F0948(ctx->brightness);
        DrawHandPointer(ctx, ctx->selectedCard, ctx->columnCursor);
        break;
    case SAVE_MENU_UNK_0E:
        func_801F0C5C(0x1B, ctx);
        *stepPtr = SAVE_MENU_CHOCOBO_WAIT;
        break;
    case SAVE_MENU_CHOCOBO_WAIT:
        if (func_801F0D84() == 6 || func_801F0D84() == 0x10) {
            *stepPtr = SAVE_MENU_UNK_10;
        }
        break;
    case SAVE_MENU_UNK_10:
        initCardDataBlock();
        func_801EAE74();
        *stepPtr = SAVE_MENU_UNK_11;
        break;
    case SAVE_MENU_UNK_11:
        ctx->brightness += 0x199;
        func_801E2DDC(ctx);
        ctx->helpMsg = func_801E2ECC(ctx, ctx->columnCursor);
        if (ctx->brightness >= 0x1000) {
            ctx->brightness = 0x1000;
            if (pollCdReadStatus() == 0) {
                *stepPtr = SAVE_MENU_CARD_SELECT_ENTER;
            }
        }
        func_801F0948(ctx->brightness);
        DrawHandPointer(ctx, ctx->selectedCard, ctx->columnCursor);
        break;
    case SAVE_MENU_LIST_OPEN:
        ctx->layout = 2;
        ctx->scanBlock = 0;
        ctx->readRetries = 0;
        slotStatus = ctx->cardStatus[ctx->selectedCard];
        g_highestSaveSequence = 0;
        ctx->infoMsg = GetSaveMenuLabel(ctx->selectedCard + 0x22);
        if (slotStatus == 1) {
            ctx->helpMsg = GetSaveMenuLabel(0x19);
            D_80085148[ctx->selectedCard] = 0;
            ctx->selectedBlock = 0xFF;
        } else {
            ctx->helpMsg = GetSaveMenuLabel(0x10);
        }
        *stepPtr = SAVE_MENU_LIST_PREPARE;
        break;
    case SAVE_MENU_LIST_PREPARE:
        *stepPtr = SAVE_MENU_LIST_CHECK_CARD;
        break;
    case SAVE_MENU_LIST_CHECK_CARD:
        result = pollCardReady(ctx->selectedCard << 4);
        switch (result) {
        case 0:
            ctx->showProgress = 1;
            ctx->progress = 0;
            ctx->cardReadyResult = 0;
            break;
        case 2:
            ctx->selectedBlock = 0xFF;
            ctx->cardReadyResult = result;
            break;
        case 3:
        default:
            ctx->selectedBlock = 0xFF;
            state = SAVE_MENU_CARD_CHECK_FAILED;
            goto dispatch;
        }
        *stepPtr = SAVE_MENU_LIST_READ_DIRECTORY;
        break;
    case SAVE_MENU_LIST_READ_DIRECTORY:
        ctx->showProgress = 1;
        ctx->progress = 0;
        ctx->helpMsg = GetSaveMenuLabel(0x10);
        ctx->progress = 0x100;
        if (ctx->cardReadyResult == 2) {
            for (i = 0; i < 15; i++) {
                g_memoryCardBlockStatus[i] = BLOCK_UNUSED;
            }
            ctx->freeBlocks = i;
        } else {
            copyString(searchPattern, D_801EB9E0);
            fileCount = 0;
            dirEntry.name[0] = 0;
            fileNames[0][0] = 0;
            fileFound = openFirstFileRetry(ctx->selectedCard << 4, searchPattern, &dirEntry);
            nameTable = fileNames;
            if (fileFound != 0) {
                copyString(*nameTable, dirEntry.name);
            }
            usedBytes = 0;
            if (fileFound != 0) {
                while (1) {
                    fileCount++;
                    usedBytes += dirEntry.size;
                    dirEntry.name[0] = 0;
                    fileFound = cardNextFile(&dirEntry);
                    nameTable[fileCount][0] = 0;
                    if (fileFound == 0) {
                        break;
                    }
                    copyString(nameTable[fileCount], dirEntry.name);
                }
            }
            ctx->freeBlocks = 15 - usedBytes / 8192;
            matchCount = 0;
            hasSharedFile = 0;
            for (i = 0; i < 15; i++) {
                g_memoryCardBlockStatus[i] = BLOCK_UNUSED;
                for (j = 0; j < fileCount; j++) {
                    func_801F7C98(i, searchPattern);
                    if (compareBytes(fileNames[j], D_8005624C, btlStrlen(D_8005624C)) != 0) {
                        hasSharedFile = 1;
                    }
                    if (compareBytes(searchPattern, fileNames[j], btlStrlen(searchPattern)) != 0) {
                        g_memoryCardBlockStatus[i] = BLOCK_FF8_SAVE;
                        matchCount++;
                        break;
                    }
                }
            }
            blocksLeft = (15 - ctx->freeBlocks) - matchCount;
            ctx->unk59 = hasSharedFile;
            if (hasSharedFile == 1) {
                blocksLeft -= 7;
            }
            matchCount = 14;
            while (blocksLeft > 0) {
                if (g_memoryCardBlockStatus[matchCount] == BLOCK_UNUSED) {
                    g_memoryCardBlockStatus[matchCount] = BLOCK_OTHER_TITLE;
                    blocksLeft--;
                }
                matchCount--;
            }
            if (hasSharedFile != 0) {
                blocksLeft = 7;
                while (blocksLeft > 0) {
                    if (g_memoryCardBlockStatus[matchCount] == BLOCK_UNUSED) {
                        g_memoryCardBlockStatus[matchCount] = BLOCK_CHOCOBO_WORLD;
                        blocksLeft--;
                    }
                    matchCount--;
                }
            }
        }
        initCardDataBlock();
        *stepPtr = SAVE_MENU_LIST_NEXT_BLOCK;
        break;
    case SAVE_MENU_LIST_NEXT_BLOCK:
        if (ctx->scanBlock >= 15) {
            state = SAVE_MENU_UNK_19;
            goto dispatch;
        }
        ctx->progress += 0x40;
        ctx->progressLimit = (ctx->scanBlock + 2) << 8;
        if (ctx->progress > ctx->progressLimit) {
            ctx->progress = ctx->progressLimit;
        }
        slotStates = g_memoryCardBlockStatus;
        if (slotStates[ctx->scanBlock] == BLOCK_FF8_SAVE) {
            func_801F7C98(ctx->scanBlock, slotName);
            result = readCardFileSync(ctx->selectedCard << 4, slotName, GetSaveBlockHeader(ctx->scanBlock), 0x80, 0x180);
            ctx->fileHandle = result;
            if (result == -1) {
                slotStates[ctx->scanBlock] = BLOCK_UNUSED;
                ctx->selectedBlock = 0xFF;
                ctx->showProgress = 0;
                state = SAVE_MENU_CARD_CHECK_FAILED;
                goto dispatch;
            }
            ctx->timer = 60;
            *stepPtr = SAVE_MENU_LIST_WAIT_READ;
            break;
        }
        if (slotStates[ctx->scanBlock] == BLOCK_CHOCOBO_WORLD && ctx->unk59 != 0) {
            result = readCardFileSync(ctx->selectedCard << 4, D_8005624C, GetSaveBlockHeader(ctx->scanBlock), 0x80, 0);
            ctx->fileHandle = result;
            if (result == -1) {
                slotStates[ctx->scanBlock] = BLOCK_UNUSED;
                ctx->selectedBlock = 0xFF;
                ctx->showProgress = 0;
                state = SAVE_MENU_CARD_CHECK_FAILED;
                goto dispatch;
            }
            ctx->timer = 60;
            *stepPtr = SAVE_MENU_LIST_WAIT_READ;
            break;
        }
        initCardDataBlock();
        poll1 = pollCardStatus(ctx->selectedCard << 4);
        if (poll1 != -1) {
            if (poll1 != 0) {
                if (poll1 != 1 || ctx->cardReadyResult != 2) {
                    state = SAVE_MENU_CARD_CHECK_FAILED;
                    goto dispatch;
                }
            }
        }
        *stepPtr = SAVE_MENU_LIST_WAIT_CARD;
        break;
    case SAVE_MENU_LIST_WAIT_CARD:
        poll2 = pollCardStatus(ctx->selectedCard << 4);
        if (poll2 != -1) {
            if (poll2 != 0) {
                if (poll2 != 1 || ctx->cardReadyResult != 2) {
                    state = SAVE_MENU_CARD_CHECK_FAILED;
                    goto dispatch;
                }
            }
        }
        ctx->progress += 0x40;
        if (ctx->progress > ctx->progressLimit) {
            ctx->progress = ctx->progressLimit;
            ctx->scanBlock++;
            *stepPtr = SAVE_MENU_LIST_NEXT_BLOCK;
        }
        break;
    case SAVE_MENU_LIST_WAIT_READ:
        poll3 = pollCardEventsDiscard();
        ctx->progress += 0x40;
        if (ctx->progress > ctx->progressLimit) {
            ctx->progress = ctx->progressLimit;
        }
        switch (poll3) {
        case 0:
            closeFileDescriptorWrapper(ctx->fileHandle);
            if (g_memoryCardBlockStatus[ctx->scanBlock] == BLOCK_CHOCOBO_WORLD && ctx->unk59 != 0) {
                ctx->unk59 = 0;
                if (compareBytes((GetSaveBlockHeader(ctx->scanBlock))->unk52, D_801EB9E4, 4) == 0) {
                    for (slotIndex = 0; slotIndex < 15; slotIndex++) {
                        if (g_memoryCardBlockStatus[slotIndex] == BLOCK_CHOCOBO_WORLD) {
                            g_memoryCardBlockStatus[slotIndex] = BLOCK_CHOCOBO_WORLD_FAILED;
                        }
                    }
                }
            } else {
                SaveBlockHeader *header = GetSaveBlockHeader(ctx->scanBlock);

                if (g_highestSaveSequence < header->saveSequence) {
                    g_highestSaveSequence = header->saveSequence;
                    D_80085148[ctx->selectedCard] = ctx->scanBlock;
                }
                if (IsSaveFullyWritten(ctx->scanBlock) == 0) {
                    g_memoryCardBlockStatus[ctx->scanBlock] = BLOCK_DAMAGED;
                }
            }
            ctx->readRetries = 0;
            ctx->scanBlock++;
            *stepPtr = SAVE_MENU_LIST_NEXT_BLOCK;
            break;
        case 1:
        case 2:
        case 3:
            closeFileDescriptorWrapper(ctx->fileHandle);
            if (ctx->readRetries < 2) {
                ctx->readRetries++;
                state = SAVE_MENU_LIST_NEXT_BLOCK;
                goto dispatch;
            }
            ctx->showProgress = 0;
            state = SAVE_MENU_CARD_CHECK_FAILED;
            goto dispatch;
        default:
            ctx->timer--;
            if (ctx->timer != 0) {
                break;
            }
            closeFileDescriptorWrapper(ctx->fileHandle);
            ctx->showProgress = 0;
            state = SAVE_MENU_CARD_CHECK_FAILED;
            goto dispatch;
        }
        break;
    case SAVE_MENU_UNK_19:
        initCardEventHandlers();
        initCardDataBlock();
        initCardEventHandlers();
        result = pollCardReady(ctx->selectedCard << 4);
        switch (result) {
        case 0:
            ctx->progress = 0x1000;
            *stepPtr = SAVE_MENU_LIST_LOADED;
            break;
        case 2:
            ctx->progress = 0x1000;
            ctx->cardReadyResult = result;
            for (clearSlot = 0; clearSlot < 15; clearSlot++) {
                g_memoryCardBlockStatus[clearSlot] = BLOCK_UNUSED;
            }
            ctx->freeBlocks = 15;
            *stepPtr = SAVE_MENU_LIST_LOADED;
            break;
        case 3:
            sendSpuCommand(5);
            ctx->selectedBlock = 0xFF;
            state = SAVE_MENU_CARD_CHECK_FAILED;
            goto dispatch;
        default:
            sendSpuCommand(5);
            break;
        }
        break;
    case SAVE_MENU_LIST_LOADED:
        ctx->showProgress = 0;
        if (ctx->isLoading == 1) {
            freeCount = 0;
            for (slot = 0; slot < 15; slot++) {
                if (g_memoryCardBlockStatus[slot] == BLOCK_FF8_SAVE) {
                    freeCount++;
                }
            }
            if (freeCount == 0) {
                state = SAVE_MENU_NO_SAVE_DATA;
                goto dispatch;
            }
        }
        if (ctx->isLoading == 0) {
            usedCount = 0;
            for (slotB = 0; slotB < 15; slotB++) {
                if (g_memoryCardBlockStatus[slotB] == BLOCK_OTHER_TITLE) {
                    usedCount++;
                }
            }
            if (usedCount == 15) {
                state = SAVE_MENU_NO_EMPTY_BLOCKS;
                goto dispatch;
            }
        }
        playSoundEffect(0x10);
        *stepPtr = SAVE_MENU_LIST_ENTER;
        break;
    case SAVE_MENU_LIST_ENTER:
        initCardEventHandlers();
        initCardDataBlock();
        if (ctx->selectedBlock == 0xFF) {
            ctx->selectedBlock = D_80085148[ctx->selectedCard];
        }
        *stepPtr = SAVE_MENU_UNK_1C;
    case SAVE_MENU_UNK_1C:
        if (pollCdReadStatus() != 0) {
            break;
        }
        state = SAVE_MENU_LIST_SHOW;
        goto dispatch;
    case SAVE_MENU_LIST_SHOW:
        ctx->layout = 5;
        if (ctx->isLoading == 0) {
            ctx->helpMsg = GetSaveMenuLabel(4);
        } else {
            ctx->helpMsg = GetSaveMenuLabel(0x1D);
        }
        initCardEventHandlers();
        initCardDataBlock();
        ctx->noCardPolls = 0;
        DrawHandPointerAtMemoryCardBlock(ctx->selectedBlock);
        *stepPtr = SAVE_MENU_LIST_INPUT;
        break;
    case SAVE_MENU_NO_CARD:
        ctx->savedPopupTimer = 0;
        ctx->helpMsg = GetSaveMenuLabel(0xA);
        for (fillSlot = 0; fillSlot < 15; fillSlot++) {
            g_memoryCardBlockStatus[fillSlot] = BLOCK_NO_CARD;
        }
        D_80085148[ctx->selectedCard] = 0;
        markCardBusy(ctx->selectedCard << 4);
        *stepPtr = SAVE_MENU_NO_CARD_WAIT;
    case SAVE_MENU_NO_CARD_WAIT:
        if ((u32)pollCardStatus(ctx->selectedCard << 4) < 2) {
            *stepPtr = SAVE_MENU_LIST_OPEN;
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            ctx->savedPopupTimer = 0;
            ctx->selectedBlock = 0xFF;
            initCardDataBlock();
            func_801EAE74();
            state = SAVE_MENU_UNK_0B;
            goto dispatch;
        }
        break;
    case SAVE_MENU_LIST_INPUT:
        poll4 = pollCardStatus(ctx->selectedCard << 4);
        if (poll4 != -1) {
            if (poll4 == 3) {
                ctx->noCardPolls++;
                if (ctx->noCardPolls >= 3) {
                    state = SAVE_MENU_NO_CARD;
                    goto dispatch;
                }
            } else {
                ctx->noCardPolls = 0;
            }
        }
        // The (u8) casts on the row and column are needed for the match.
        row = (u8)(ctx->selectedBlock / 3);
        moved = func_801F6768(inputRepeat, 3, (u8)(ctx->selectedBlock % 3));
        if (inputRepeat & (PADLup | PADLdown)) {
            ctx->savedPopupTimer = 0;
        }
        if (inputRepeat & PADLleft) {
            ctx->savedPopupTimer = 0;
            *stepPtr = SAVE_MENU_PAGE_LEFT_START;
        }
        if (inputRepeat & PADLright) {
            ctx->savedPopupTimer = 0;
            *stepPtr = SAVE_MENU_PAGE_RIGHT_START;
        }
        ctx->selectedBlock = moved + row * 3;
        DrawHandPointerAtMemoryCardBlock(ctx->selectedBlock);
        if (inputNew & PADRdown) {
            ctx->savedPopupTimer = 0;
            if (ctx->isLoading == 1) {
                if (g_memoryCardBlockStatus[ctx->selectedBlock] == BLOCK_FF8_SAVE) {
                    sendSpuCommand(2);
                    initCardEventHandlers();
                    *stepPtr = SAVE_MENU_LOAD_OPEN;
                } else {
                    sendSpuCommand(5);
                }
            } else {
                switch (g_memoryCardBlockStatus[ctx->selectedBlock]) {
                case BLOCK_FF8_SAVE:
                case BLOCK_DAMAGED:
                    sendSpuCommand(2);
                    initCardEventHandlers();
                    *stepPtr = SAVE_MENU_OVERWRITE_OPEN;
                    break;
                case BLOCK_UNUSED:
                    sendSpuCommand(2);
                    initCardEventHandlers();
                    *stepPtr = SAVE_MENU_SAVE_CHECK_FORMAT;
                    break;
                default:
                    sendSpuCommand(5);
                    break;
                }
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            ctx->savedPopupTimer = 0;
            ctx->selectedBlock = 0xFF;
            state = SAVE_MENU_CARD_SELECT_ENTER;
            goto dispatch;
        }
        break;
    case SAVE_MENU_PAGE_LEFT_START:
        // The (u8) casts on the row and column are needed for the match.
        colUp = (u8)(ctx->selectedBlock % 3);
        rowUp = (u8)(ctx->selectedBlock / 3);
        rowUp--;
        if (rowUp < 0) {
            rowUp = 4;
        }
        ctx->selectedBlock = colUp + rowUp * 3;
        sendSpuCommand(1);
        ctx->pageSlide = -0xF80;
        DrawHandPointerAtMemoryCardBlock(ctx->selectedBlock);
        poll5 = pollCardStatus(ctx->selectedCard << 4);
        if (poll5 != -1) {
            if (poll5 == 3) {
                ctx->noCardPolls++;
                if (ctx->noCardPolls >= 3) {
                    ctx->pageSlide = 0;
                    state = SAVE_MENU_NO_CARD;
                    goto dispatch;
                }
            } else {
                ctx->noCardPolls = 0;
            }
        }
        *stepPtr = SAVE_MENU_PAGE_LEFT_SLIDE;
        break;
    case SAVE_MENU_PAGE_LEFT_SLIDE:
        poll6 = pollCardStatus(ctx->selectedCard << 4);
        if (poll6 != -1) {
            if (poll6 == 3) {
                ctx->noCardPolls++;
                if (ctx->noCardPolls >= 3) {
                    ctx->pageSlide = 0;
                    state = SAVE_MENU_NO_CARD;
                    goto dispatch;
                }
            } else {
                ctx->noCardPolls = 0;
            }
        }
        DrawHandPointerAtMemoryCardBlock(ctx->selectedBlock);
        ctx->pageSlide += 0x80;
        if (ctx->pageSlide >= 0) {
            ctx->pageSlide = 0;
            *stepPtr = SAVE_MENU_LIST_SHOW;
        }
        if (inputNew & PADLright) {
            *stepPtr = SAVE_MENU_PAGE_RIGHT_START;
        }
        if (inputNew & PADLleft) {
            *stepPtr = SAVE_MENU_PAGE_LEFT_START;
        }
        break;
    case SAVE_MENU_PAGE_RIGHT_START:
        // The (u8) casts on the row and column are needed for the match.
        colDown = (u8)(ctx->selectedBlock % 3);
        rowDown = (u8)(ctx->selectedBlock / 3);
        rowDown++;
        if (rowDown >= 5) {
            rowDown = 0;
        }
        ctx->selectedBlock = colDown + rowDown * 3;
        sendSpuCommand(1);
        ctx->pageSlide = 0xF80;
        DrawHandPointerAtMemoryCardBlock(ctx->selectedBlock);
        poll7 = pollCardStatus(ctx->selectedCard << 4);
        if (poll7 != -1) {
            if (poll7 == 3) {
                ctx->noCardPolls++;
                if (ctx->noCardPolls >= 3) {
                    ctx->pageSlide = 0;
                    state = SAVE_MENU_NO_CARD;
                    goto dispatch;
                }
            } else {
                ctx->noCardPolls = 0;
            }
        }
        *stepPtr = SAVE_MENU_PAGE_RIGHT_SLIDE;
        break;
    case SAVE_MENU_PAGE_RIGHT_SLIDE:
        poll8 = pollCardStatus(ctx->selectedCard << 4);
        if (poll8 != -1) {
            if (poll8 == 3) {
                ctx->noCardPolls++;
                if (ctx->noCardPolls >= 3) {
                    ctx->pageSlide = 0;
                    state = SAVE_MENU_NO_CARD;
                    goto dispatch;
                }
            } else {
                ctx->noCardPolls = 0;
            }
        }
        DrawHandPointerAtMemoryCardBlock(ctx->selectedBlock);
        ctx->pageSlide -= 0x80;
        if (ctx->pageSlide <= 0) {
            ctx->pageSlide = 0;
            *stepPtr = SAVE_MENU_LIST_SHOW;
        }
        if (inputNew & PADLright) {
            *stepPtr = SAVE_MENU_PAGE_RIGHT_START;
        }
        if (inputNew & PADLleft) {
            *stepPtr = SAVE_MENU_PAGE_LEFT_START;
        }
        break;
    case SAVE_MENU_NO_EMPTY_BLOCKS:
        sendSpuCommand(5);
        initCardDataBlock();
        ctx->layout = 0xA;
        ctx->timer = 300;
        *stepPtr = SAVE_MENU_MESSAGE_WAIT;
        break;
    case SAVE_MENU_NO_SAVE_DATA:
        sendSpuCommand(5);
        initCardDataBlock();
        ctx->layout = 0xB;
        ctx->timer = 300;
        *stepPtr = SAVE_MENU_MESSAGE_WAIT;
        break;
    case SAVE_MENU_MESSAGE_WAIT:
        ctx->noCardPolls = 0;
        ctx->timer--;
        poll9 = pollCardStatus(ctx->selectedCard << 4);
        if (poll9 != -1) {
            if (poll9 == 3) {
                ctx->noCardPolls++;
                if (ctx->noCardPolls >= 3) {
                    state = SAVE_MENU_UNK_0B;
                    goto dispatch;
                }
            } else {
                ctx->noCardPolls = 0;
            }
        }
        if (inputNew & (PADRup | PADRdown)) {
            func_801F7BEC(inputNew);
            ctx->timer = 0;
        }
        if (ctx->timer <= 0) {
            *stepPtr = SAVE_MENU_CARD_SELECT_ENTER;
        }
        break;
    case SAVE_MENU_OVERWRITE_OPEN:
        ctx->layout = 4;
        ctx->yesNoCursor = 1;
        func_801F728C(GetSaveMenuLabel(5), 0x54);
        initCardDataBlock();
        ctx->noCardPolls = 0;
        *stepPtr = SAVE_MENU_OVERWRITE_INPUT;
    case SAVE_MENU_OVERWRITE_INPUT:
        poll10 = pollCardStatus(ctx->selectedCard << 4);
        if (poll10 != -1) {
            if (poll10 == 3) {
                ctx->noCardPolls++;
                if (ctx->noCardPolls >= 4) {
                    ctx->layout = 5;
                    state = SAVE_MENU_NO_CARD;
                    goto dispatch;
                }
            } else {
                ctx->noCardPolls = 0;
            }
        }
        ctx->yesNoCursor = func_801F6768(inputRepeat, 2, ctx->yesNoCursor);
        func_801F6F88(ctx->yesNoCursor);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            if (ctx->yesNoCursor == 0) {
                *stepPtr = SAVE_MENU_SAVE_CHECK_FORMAT;
            } else {
                *stepPtr = SAVE_MENU_LIST_SHOW;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *stepPtr = SAVE_MENU_LIST_SHOW;
        }
        break;
    case SAVE_MENU_SAVE_CHECK_FORMAT:
        if (ctx->cardReadyResult == 2) {
            *stepPtr = SAVE_MENU_FORMAT_PROMPT_OPEN;
            break;
        }
    case SAVE_MENU_UNK_36:
        initCardDataBlock();
        if (g_memoryCardBlockStatus[ctx->selectedBlock] == BLOCK_UNUSED) {
            blockSize = BuildSaveFile(ctx->selectedBlock, (u8 *)MENU_SUBOVERLAY_ADDR);
            if (ctx->freeBlocks < (blockSize + 0x1FFF) / 8192) {
                state = SAVE_MENU_SAVE_NO_ROOM;
                goto dispatch;
            }
        }
        ctx->layout = 7;
        ctx->helpMsg = GetSaveMenuLabel(9);
        *stepPtr = SAVE_MENU_UNK_37;
        break;
    case SAVE_MENU_UNK_37:
        initCardDataBlock();
        *stepPtr = SAVE_MENU_SAVE_WRITE;
        break;
    case SAVE_MENU_SAVE_WRITE:
        ctx->progress = 0;
        func_801F7C98(ctx->selectedBlock, slotName);
        func_801F7A08();
        writeSize = BuildSaveFile(ctx->selectedBlock, (u8 *)MENU_SUBOVERLAY_ADDR);
        ctx->writeSize = writeSize;
        if (g_memoryCardBlockStatus[ctx->selectedBlock] == BLOCK_UNUSED) {
            if (createCardFile(ctx->selectedCard << 4, slotName, writeSize) == -1) {
                state = SAVE_MENU_SAVE_FAILED;
                goto dispatch;
            }
        }
        poll11 = writeCardSector(ctx->selectedCard << 4, slotName, 0x801D1000, writeSize, 0);
        ctx->timer = 300;
        ctx->fileHandle = poll11;
        if (poll11 != writeSize) {
            state = SAVE_MENU_SAVE_FAILED;
            goto dispatch;
        }
        *stepPtr = SAVE_MENU_SAVE_WRITE_DONE;
        break;
    case SAVE_MENU_SAVE_WRITE_DONE:
        *stepPtr = SAVE_MENU_UNK_3E;
        break;
    case SAVE_MENU_UNK_3A:
        func_801F7C98(ctx->scanBlock, slotName2);
        result = readCardFileSync(ctx->selectedCard << 4, slotName2, (u8 *)MENU_SUBOVERLAY_ADDR, 0x80, 0x180);
        ctx->fileHandle = result;
        if (result == -1) {
            state = SAVE_MENU_SAVE_FAILED;
            goto dispatch;
        }
        ctx->progress += 0x2A;
        *stepPtr = SAVE_MENU_UNK_3B;
    case SAVE_MENU_UNK_3B:
        poll12 = pollCardEventsDiscard();
        ctx->progress += 0x2A;
        if (ctx->progress >= 0x1000) {
            ctx->progress = 0xFD6;
        }
        switch (poll12) {
        case 0:
            closeFileDescriptorWrapper(ctx->fileHandle);
            // The original reads these words of the save buffer through hard-coded addresses.
            D_801EC290 = *PSX_RAM(u16, 0x801D1000);
            *stepPtr = SAVE_MENU_UNK_3C;
            break;
        case 1:
        case 2:
        case 3:
            sendSpuCommand(5);
            closeFileDescriptorWrapper(ctx->fileHandle);
            state = SAVE_MENU_SAVE_FAILED;
            goto dispatch;
        default:
            ctx->timer--;
            if (ctx->timer != 0) {
                break;
            }
            sendSpuCommand(5);
            closeFileDescriptorWrapper(ctx->fileHandle);
            state = SAVE_MENU_SAVE_FAILED;
            goto dispatch;
        }
        break;
    case SAVE_MENU_UNK_3C:
        ctx->progress += 0x2A;
        if (ctx->progress >= 0x1000) {
            ctx->progress = 0xFD6;
        }
        func_801F7C98(ctx->scanBlock, slotName3);
        result = readCardFileSync(ctx->selectedCard << 4, slotName3, (u8 *)MENU_SUBOVERLAY_ADDR + 0x1380, 0x80, 0x1A7);
        ctx->fileHandle = result;
        if (result == -1) {
            state = SAVE_MENU_SAVE_FAILED;
            goto dispatch;
        }
        ctx->progress += 0x2A;
        *stepPtr = SAVE_MENU_UNK_3D;
    case SAVE_MENU_UNK_3D:
        poll13 = pollCardEventsDiscard();
        ctx->progress += 0x2A;
        if (ctx->progress >= 0x1000) {
            ctx->progress = 0xFD6;
        }
        switch (poll13) {
        case 0:
            closeFileDescriptorWrapper(ctx->fileHandle);
            if (D_801EC290 != (D_801EC292 = *PSX_RAM(u16, 0x801D23A0))) {
                state = SAVE_MENU_SAVE_FAILED;
                goto dispatch;
            }
            *stepPtr = SAVE_MENU_UNK_3E;
            break;
        case 1:
        case 2:
        case 3:
            sendSpuCommand(5);
            closeFileDescriptorWrapper(ctx->fileHandle);
            state = SAVE_MENU_SAVE_FAILED;
            goto dispatch;
        default:
            ctx->timer--;
            if (ctx->timer != 0) {
                break;
            }
            sendSpuCommand(5);
            closeFileDescriptorWrapper(ctx->fileHandle);
            state = SAVE_MENU_SAVE_FAILED;
            goto dispatch;
        }
        break;
    case SAVE_MENU_UNK_3E:
        ctx->progress += 0x2A;
        if (ctx->progress >= 0x1000) {
            ctx->progress = 0xFD6;
        }
        *stepPtr = SAVE_MENU_SAVE_WRITE_2;
    case SAVE_MENU_SAVE_WRITE_2:
        ctx->progress += 0x2A;
        if (ctx->progress >= 0x1000) {
            ctx->progress = 0xFD6;
        }
        func_801F7C98(ctx->selectedBlock, slotName4);
        writeSize2 = BuildSaveHeaders(ctx->selectedBlock, (SaveHeaders *)MENU_SUBOVERLAY_ADDR);
        poll14 = writeCardSector(ctx->selectedCard << 4, slotName4, 0x801D1000, writeSize2, 0);
        ctx->writeSize = writeSize2;
        ctx->timer = 300;
        ctx->fileHandle = poll14;
        if (poll14 != writeSize2) {
            state = SAVE_MENU_SAVE_FAILED;
            goto dispatch;
        }
        playSoundEffect(0x13);
        g_chocoboWorldChanged = 0;
        *stepPtr = SAVE_MENU_UNK_40;
        break;
    case SAVE_MENU_UNK_40:
        ctx->progress += 0x2A;
        if (ctx->progress >= 0x1000) {
            ctx->progress = 0xFD6;
        }
        *stepPtr = SAVE_MENU_SAVE_DONE;
        break;
    case SAVE_MENU_SAVE_DONE:
        ctx->showProgress = 0;
        ctx->savedPopupTimer = 0x40;
        *stepPtr = SAVE_MENU_LIST_ENTER;
        break;
    case SAVE_MENU_SAVE_FAILED:
        sendSpuCommand(5);
        ctx->showProgress = 0;
        ctx->layout = 9;
        *stepPtr = SAVE_MENU_UNK_44;
        break;
    case SAVE_MENU_SAVE_NO_ROOM:
        sendSpuCommand(5);
        ctx->showProgress = 0;
        ctx->layout = 0xA;
        *stepPtr = SAVE_MENU_UNK_44;
        break;
    case SAVE_MENU_LOAD_OPEN:
        ctx->layout = 6;
        ctx->helpMsg = GetSaveMenuLabel(8);
        ctx->showProgress = 1;
        ctx->progress = 0;
        *stepPtr = SAVE_MENU_UNK_46;
    case SAVE_MENU_UNK_46:
        *stepPtr = SAVE_MENU_UNK_47;
    case SAVE_MENU_UNK_47:
        func_801F7C98(ctx->selectedBlock, slotName5);
        if (g_memoryCardBlockStatus[ctx->selectedBlock] == BLOCK_UNUSED) {
            *stepPtr = SAVE_MENU_LOAD_READ_FAILED;
        }
        func_801E283C();
        func_801E283C();
        poll15 = readCardFileSync(ctx->selectedCard << 4, slotName5, (u8 *)MENU_SUBOVERLAY_ADDR, 0x1400, 0x180);
        ctx->timer = 300;
        ctx->fileHandle = poll15;
        if (poll15 == -1) {
            *stepPtr = SAVE_MENU_LOAD_READ_FAILED;
        }
        *stepPtr = SAVE_MENU_LOAD_WAIT;
        break;
    case SAVE_MENU_LOAD_WAIT:
        poll16 = pollCardEventsDiscard();
        ctx->progress += 0x33;
        if (ctx->progress >= 0x1000) {
            ctx->progress = 0xFCD;
        }
        switch (poll16) {
        case 0:
            closeFileDescriptorWrapper(ctx->fileHandle);
            *stepPtr = SAVE_MENU_LOAD_VERIFY;
            break;
        case 1:
        case 2:
        case 3:
            closeFileDescriptorWrapper(ctx->fileHandle);
            *stepPtr = SAVE_MENU_LOAD_READ_FAILED;
        default:
            ctx->timer--;
            if (ctx->timer != 0) {
                break;
            }
            closeFileDescriptorWrapper(ctx->fileHandle);
            *stepPtr = SAVE_MENU_LOAD_READ_FAILED;
            break;
        }
        break;
    case SAVE_MENU_LOAD_VERIFY:
        save = (SaveData *)MENU_SUBOVERLAY_ADDR;
        checksum = func_800377B4(0x1350, (u8 *)(MENU_SUBOVERLAY_ADDR + 0x50));
        // The first compare uses the raw return value, the second the narrowed one.
        if (checksum == save->state.checksum && (u16)checksum == save->checksum) {
            sum0 = save->state.mainData.playTimeSeconds;
            sum1 = (u16)save->state.mainData.fieldCDC + sum0;
            partial = save->state.saveCount + sum1;
            D_80083792[0] = partial + save->state.mainData.fieldCE0 + save->state.mainData.fieldCE2;
            ctx->progress = 0x1000;
            btlMemcpyForward((u8 *)MENU_SUBOVERLAY_ADDR, (u8 *)&g_gameState, 0x13A4);
            recalcPartyStats();
            func_801F7954();
            func_801F798C();
            func_801F7928();
            playSoundEffect(0x13);
            g_chocoboWorldChanged = 0;
            *stepPtr = SAVE_MENU_EXIT_START;
            break;
        }
        sendSpuCommand(5);
        *stepPtr = SAVE_MENU_LOAD_DAMAGED;
        break;
    case SAVE_MENU_LOAD_READ_FAILED:
        sendSpuCommand(5);
        ctx->showProgress = 0;
        ctx->layout = 0xC;
        *stepPtr = SAVE_MENU_UNK_4C;
        break;
    case SAVE_MENU_LOAD_DAMAGED:
        sendSpuCommand(5);
        ctx->showProgress = 0;
        ctx->layout = 0xD;
        *stepPtr = SAVE_MENU_UNK_4C;
        break;
    case SAVE_MENU_FORMAT_PROMPT_OPEN:
        func_801F728C(GetSaveMenuLabel(ctx->selectedCard + 0xB), 0x42);
        ctx->layout = 8;
        ctx->yesNoCursor = 1;
        initCardDataBlock();
        *stepPtr = SAVE_MENU_UNK_26;
        break;
    case SAVE_MENU_UNK_26:
        *stepPtr = SAVE_MENU_UNK_27;
    case SAVE_MENU_UNK_27:
        ctx->helpMsg = 0;
        *stepPtr = SAVE_MENU_UNK_28;
    case SAVE_MENU_UNK_28:
        result = pollCardStatus(ctx->selectedCard << 4);
        if (result == 3) {
            initCardEventHandlers();
            state = SAVE_MENU_UNK_0B;
            goto dispatch;
        }
        ctx->yesNoCursor = func_801F6768(inputRepeat, 2, ctx->yesNoCursor);
        func_801F6F88(ctx->yesNoCursor);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            if (ctx->yesNoCursor == 0) {
                initCardEventHandlers();
                *stepPtr = SAVE_MENU_UNK_29;
            } else {
                *stepPtr = SAVE_MENU_LIST_ENTER;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *stepPtr = SAVE_MENU_LIST_ENTER;
        }
        break;
    case SAVE_MENU_UNK_29:
        ctx->helpMsg = 0;
        ctx->layout = 0xF;
        *stepPtr = SAVE_MENU_UNK_2A;
        break;
    case SAVE_MENU_UNK_2A:
        *stepPtr = SAVE_MENU_UNK_2B;
        break;
    case SAVE_MENU_UNK_2B:
        result = func_800379AC(ctx->selectedCard << 4);
        if (result == 1) {
            ctx->cardReadyResult = 0;
            *stepPtr = SAVE_MENU_FORMAT_OK;
            break;
        }
        *stepPtr = SAVE_MENU_FORMAT_FAILED;
        break;
    case SAVE_MENU_FORMAT_OK:
        ctx->layout = 0x11;
        ctx->timer = 60;
        playSoundEffect(0x10);
        initCardDataBlock();
        *stepPtr = SAVE_MENU_UNK_2D;
        break;
    case SAVE_MENU_UNK_2D:
        result = pollCardStatus(ctx->selectedCard << 4);
        ctx->timer--;
        if (result != -1) {
            if (result == 3) {
                ctx->noCardPolls++;
                if (ctx->noCardPolls >= 4) {
                    state = SAVE_MENU_UNK_0B;
                    goto dispatch;
                }
            } else {
                ctx->noCardPolls = 0;
            }
        }
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            ctx->cardStatus[ctx->selectedCard] = 1;
            *stepPtr = SAVE_MENU_UNK_36;
        }
        if (ctx->timer < 0) {
            ctx->cardStatus[ctx->selectedCard] = 1;
            *stepPtr = SAVE_MENU_UNK_36;
        }
        break;
    case SAVE_MENU_FORMAT_FAILED:
        ctx->layout = 0x10;
        sendSpuCommand(5);
        *stepPtr = SAVE_MENU_UNK_2F;
        break;
    case SAVE_MENU_UNK_2F:
    case SAVE_MENU_UNK_44:
    case SAVE_MENU_UNK_4C:
        if (inputNew & (PADRup | PADRdown)) {
            func_801F7BEC(inputNew);
            state = SAVE_MENU_UNK_0B;
            goto dispatch;
        }
        break;
    case SAVE_MENU_CHOCOBO_CHANGED:
        sendSpuCommand(5);
        ctx->showProgress = 0;
        ctx->layout = 0xE;
        initCardDataBlock();
        func_801EAE74();
        *stepPtr = SAVE_MENU_UNK_4E;
        break;
    case SAVE_MENU_UNK_4E:
        func_801E2DDC(ctx);
        ctx->helpMsg = func_801E2ECC(ctx, ctx->columnCursor);
        if (inputNew & (PADRup | PADRdown)) {
            func_801F7BEC(inputNew);
            g_chocoboWorldChanged = 0;
            *stepPtr = SAVE_MENU_CARD_SELECT_ENTER;
        }
        break;
    case SAVE_MENU_EXIT_START:
        func_801EAE4C();
        initCardEventHandlers();
        loadOverlayWithTimCallback(9, 0x801CD000);
        loadOverlayWithTimCallback(0xA, 0x801D5000);
        *stepPtr = SAVE_MENU_EXIT;
    case SAVE_MENU_EXIT:
        ctx->brightness -= 0x199;
        if (ctx->brightness < 0) {
            ctx->brightness = 0;
            clearCdBusyFlag();
            func_801F18FC(ctx->task);
            func_801F0BB0();
            if (ctx->isLoading == 1) {
                func_801F1D34(NULL);
            }
        }
        if (ctx->isLoading == 1) {
            if (ctx->titleCursor == 0) {
                DrawTitleHandPointer(ctx->brightness, ctx->titleMenuX, ctx->titleCursor);
                break;
            }
            func_801F1DB0(ctx->brightness);
            break;
        }
        func_801F0948(ctx->brightness);
        DrawHandPointer(ctx, ctx->selectedCard, ctx->columnCursor);
        break;
    }
    if (ctx->savedPopupTimer != 0) {
        ctx->savedPopupTimer--;
    }
    if (func_801EFFB8() == 0x18) {
        func_801F1DB0(ctx->brightness);
    }
    return result;
}


static s32 func_801E5464(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    // The save menu keeps its ordering table and display list cursor in integers.
    void *ot = (void *)arg0;
    void *prim = (void *)arg1;
    u8 *text = arg4;

    if (text != NULL) {
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
        prim = (void *)func_801F0FEC(ot, prim, arg2 + 10, arg3 + 9, text, 7);
    }
    cfg->iconType = ICON_HELP;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.y = arg3;
    // Width 324 and height 26 go in with one word store, which the match needs.
    *(s32 *)&cfg->windowBackgroundRect.w = 26 << 16 | 324;
    return (s32)DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

s32 func_801E5510(SaveMenuCtx *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    void *ot = (void *)arg1;
    void *prim = (void *)arg2;
    u8 *text = ctx->infoMsg;

    if (text != NULL) {
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
        prim = (void *)func_801F0FEC(ot, prim, arg3 + 32, arg4 + 7, text, 7);
    }
    cfg->iconType = ICON_INFO;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    // Width 244 and height 22 go in with one word store, which the match needs.
    *(s32 *)&cfg->windowBackgroundRect.w = 22 << 16 | 244;
    return (s32)DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

void *func_801E55C4(SaveMenuCtx *ctx, void *ot, void *prim, s32 arg3, s32 arg4, s32 arg5) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    arg3 -= 4;
    arg4 -= 8;
    // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
    prim = (void *)func_801F0FEC(ot, prim, arg3 + 7, arg4 + 6, GetSaveMenuLabel(arg5 + 2), 7);
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = ctx->slotLabelWidth;
    cfg->windowBackgroundRect.h = 21;
    return DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

s32 func_801E5688(SaveMenuCtx *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    MenuDisplayConfig *cfg;
    void *ot = (void *)arg1;
    void *prim = (void *)arg2;
    s32 color;
    s32 x;
    s32 y;
    u8 *text;

    prim = func_801E55C4(ctx, ot, prim, arg3, arg4, arg5 & 1);
    color = DIALOG_COLOR_GRAY;
    cfg = &g_menuDisplayCfg;
    if (ctx->cardStatus[arg5] < CARD_STATUS_UNK2) {
        color = DIALOG_COLOR_WHITE;
    }
    x = arg3 + 7;
    y = arg4 + 16;
    text = GetSaveMenuLabel(SAVE_TEXT_FINAL_FANTASY_SAVE);
    // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
    prim = (void *)func_801F0FEC(ot, prim, x, y, text, color);
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = ctx->cardColumnWidth;
    cfg->windowBackgroundRect.h = 34;
    return (s32)DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

s32 func_801E579C(SaveMenuCtx *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    MenuDisplayConfig *cfg;
    void *ot = (void *)arg1;
    void *prim = (void *)arg2;
    s32 color;
    s32 x;
    s32 y;
    u8 *text;

    prim = func_801E55C4(ctx, ot, prim, arg3, arg4, arg5 & 1);
    color = DIALOG_COLOR_GRAY;
    cfg = &g_menuDisplayCfg;
    if (ctx->cardStatus[arg5] < CARD_STATUS_UNK2) {
        color = DIALOG_COLOR_WHITE;
    }
    if (ctx->hasPocketStation[arg5] == 0) {
        color = DIALOG_COLOR_UNK0;
    }
    x = arg3 + 7;
    y = arg4 + 16;
    text = GetSaveMenuLabel(SAVE_TEXT_CHOCOBO_WORLD);
    // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
    prim = (void *)func_801F0FEC(ot, prim, x, y, text, color);
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = ctx->chocoboColumnWidth;
    cfg->windowBackgroundRect.h = 34;
    return (s32)DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/**
 * @brief Render save menu entry with string ID 0x26 (save slot label).
 * @param a0 Unused parameter
 * @param a1 X position for rendering
 * @param a2 Y position for rendering
 */
s32 func_801E58C0(SaveMenuCtx *a0, s32 a1, s32 a2) {
    u8 *v0 = GetSaveMenuLabel(0x26);
    return func_801F4274(a1, a2, v0, 0xC0, 0x6B, 0x1000);
}

/**
 * @brief Render save menu entry with string ID 0x0F.
 * @param a0 Unused parameter
 * @param a1 X position for rendering
 * @param a2 Y position for rendering
 */
s32 func_801E591C(SaveMenuCtx *a0, s32 a1, s32 a2) {
    u8 *v0 = GetSaveMenuLabel(0x0F);
    return func_801F4274(a1, a2, v0, 0xC0, 0x87, 0x1000);
}

/**
 * @brief Render save menu entry with string ID 0x12.
 * @param a0 Unused parameter
 * @param a1 X position for rendering
 * @param a2 Y position for rendering
 */
s32 func_801E5978(SaveMenuCtx *a0, s32 a1, s32 a2) {
    u8 *v0 = GetSaveMenuLabel(0x12);
    return func_801F4274(a1, a2, v0, 0xC0, 0x6B, 0x1000);
}

/**
 * @brief Render save menu entry with string ID 0x18.
 * @param a0 Unused parameter
 * @param a1 X position for rendering
 * @param a2 Y position for rendering
 */
s32 func_801E59D4(SaveMenuCtx *a0, s32 a1, s32 a2) {
    u8 *v0 = GetSaveMenuLabel(0x18);
    return func_801F4274(a1, a2, v0, 0xC0, 0x6B, 0x1000);
}

/**
 * @brief Render save menu entry with string ID 0x27.
 * @param a0 Unused parameter
 * @param a1 X position for rendering
 * @param a2 Y position for rendering
 */
s32 func_801E5A30(SaveMenuCtx *a0, s32 a1, s32 a2) {
    u8 *v0 = GetSaveMenuLabel(0x27);
    return func_801F4274(a1, a2, v0, 0xC0, 0x6B, 0x1000);
}

/**
 * @brief Render save menu entry with string ID 0x13.
 * @param a0 Unused parameter
 * @param a1 X position for rendering
 * @param a2 Y position for rendering
 */
static s32 func_801E5A8C(SaveMenuCtx *a0, s32 a1, s32 a2) {
    u8 *v0 = GetSaveMenuLabel(0x13);
    return func_801F4274(a1, a2, v0, 0xC0, 0x6B, 0x1000);
}

/**
 * @brief Conditionally render a save menu entry based on status.
 *
 * Checks the signed halfword at a0[0x3C]. If positive, selects
 * string ID 0x29 (if a0[0x53] == 2) or 0x1C (otherwise), and
 * renders via GetSaveMenuLabel + func_801F4274.
 *
 * @param a0 Save context pointer.
 * @param a1 X position for rendering.
 * @param a2 Y position for rendering.
 * @return Render result, or a2 if skipped.
 */
s32 func_801E5AE8(SaveMenuCtx *a0, s32 a1, s32 a2) {
    s32 s0 = a2;
    if (a0->timer > 0) {
        s32 id = 0x1C;
        if (a0->cardReadyResult == 2) {
            id = 0x29;
        }
        s0 = func_801F4274(a1, s0, GetSaveMenuLabel(id), 0xC0, 0x6B, 0x1000);
    }
    return s0;
}

/**
 * @brief Render save menu entry with string ID 0x17.
 * @param a0 Unused parameter
 * @param a1 X position for rendering
 * @param a2 Y position for rendering
 */
s32 func_801E5B70(SaveMenuCtx *a0, s32 a1, s32 a2) {
    u8 *v0 = GetSaveMenuLabel(0x17);
    return func_801F4274(a1, a2, v0, 0xC0, 0x6B, 0x1000);
}

/**
 * The first two arguments are pointers that func_801F3824 takes and returns, but with pointer
 * types gcc gives arg0 and arg1 each other's saved registers, so the match needs integers here.
 * Returning through arg1 is needed for the match as well.
 */
s32 func_801E5BCC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SaveBlockHeader *header;

    arg2 += 256;
    arg3 += 20;
    header = GetSaveBlockHeader(arg4);
    arg1 = (s32)func_801F3824((void *)arg0, (void *)arg1, arg2, arg3, header->gil);
    return arg1;
}

s32 func_801E5C38(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SaveBlockHeader *header;
    u8 buf[16];
    s32 x;
    s32 y;
    s32 prev;

    header = GetSaveBlockHeader(arg4);
    x = arg2 + 196;
    y = arg3 + 19;
    // The save menu keeps its ordering table and display list cursor in integers.
    prev = (s32)drawIcon((void *)arg0, (void *)arg1, ICON_DISC, x, y, g_menuTint[MENU_TINT_NORMAL]);
    x = arg2 + 228;
    buf[0] = getMenuString(11)[2] + header->disc;
    buf[1] = 0;
    return (s32)func_8002C56C((void *)arg0, (void *)prev, x, y, buf, DIALOG_COLOR_WHITE);
}

s32 func_801E5D04(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SaveBlockHeader *header;
    s32 x;
    s32 y;

    header = GetSaveBlockHeader(arg4);
    x = arg2 + 0x88;
    y = arg3 + 0x11;
    getMenuString(0xB);
    // The save menu keeps its ordering table and display list cursor in integers.
    arg1 = func_801F0FEC((void *)arg0, (void *)arg1, x, y, func_801F6AFC(0x12), 7);
    x = arg2 + 0xB0;
    arg1 = drawNumberMenuTint(arg0, arg1, (y << 16) | (x & 0xFFFF), header->leaderLevel, 7);
    return arg1;
}

s32 func_801E5DC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SaveBlockHeader *header;

    arg2 += 256;
    arg3 += 8;
    header = GetSaveBlockHeader(arg4);
    // The first two arguments are pointers that func_801F3270 takes and returns, but with
    // pointer types gcc gives arg0 and arg1 each other's saved registers, so the match needs
    // integers here. Returning through arg1 is needed for the match as well.
    arg1 = (s32)func_801F3270((void *)arg0, (void *)arg1, arg2, arg3, header->playTimeSeconds);
    return arg1;
}

s32 func_801E5E30(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SaveBlockHeader *header;
    s32 i;
    s32 x;
    s32 y;
    u8 portrait;

    x = arg2 + 22;
    y = arg3 + 2;
    header = GetSaveBlockHeader(arg4);
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        portrait = header->partyCharacterIds[i];
        if (portrait != PARTY_SLOT_EMPTY) {
            // The first two arguments are pointers that DrawPortraitNormalTint takes and returns,
            // but the save menu passes them around as integers.
            arg1 = (s32)DrawPortraitNormalTint((void *)arg0, (void *)arg1, portrait, x, y);
        }
        x += 34;
    }
    return arg1;
}

s32 func_801E5EE0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SaveBlockHeader *header;
    u8 buf[256];
    u8 decoded[256];
    u8 *squallName;
    u8 *rinoaName;
    u8 *angeloName;
    u8 *src;
    u8 *dst;
    s32 c;
    s32 x;
    s32 y;
    void *ot;
    void *prim;

    dst = buf;
    header = GetSaveBlockHeader(arg4);
    squallName = header->squallName;
    rinoaName = header->rinoaName;
    angeloName = header->angeloName;
    x = arg2 + 136;
    y = arg3 + 37;
    src = func_801F6324(header->locationId);
    while (1) {
        c = *src++;
        if (c == MSG_END) {
            break;
        }
        if (c == MSG_CTRL_UNK_03) {
            c = *src++;
            switch (c) {
            case MSG_CTRL_03_UNK_30:
                copyString(dst, squallName);
                dst += btlStrlen(squallName);
                break;
            case MSG_CTRL_03_UNK_34:
                copyString(dst, rinoaName);
                dst += btlStrlen(rinoaName);
                break;
            case MSG_CTRL_03_UNK_40:
                copyString(dst, angeloName);
                dst += btlStrlen(angeloName);
                break;
            default:
                *dst++ = MSG_CTRL_UNK_03;
                *dst++ = c;
                break;
            }
        } else {
            *dst++ = c;
        }
    }
    *dst = 0;
    decodeMessage(buf, decoded, -1);
    // The save menu keeps its ordering table and display list cursor in integers.
    ot = (void *)arg0;
    prim = (void *)arg1;
    arg1 = func_801F0FEC(ot, prim, x, y, decoded, DIALOG_COLOR_WHITE);
    return arg1;
}

s32 func_801E6060(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SaveBlockHeader *header;
    u8 *name;
    s32 x;
    s32 y;
    s32 id;
    s32 i;

    x = arg2 + 0x88;
    y = arg3 + 4;
    header = GetSaveBlockHeader(arg4);
    id = PARTY_SLOT_EMPTY;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (header->partyCharacterIds[i] != PARTY_SLOT_EMPTY) {
            id = header->partyCharacterIds[i];
            break;
        }
    }
    if (id != PARTY_SLOT_EMPTY) {
        if (id == CHAR_SQUALL) {
            name = header->squallName;
        } else if (id == CHAR_RINOA) {
            name = header->rinoaName;
        } else {
            name = getCharName(id);
        }
        // The first two arguments are pointers that func_801F0FEC takes and returns, but
        // the save menu passes them around as integers. Returning through arg1 is needed
        // for the match as well.
        arg1 = func_801F0FEC((void *)arg0, (void *)arg1, x, y, name, 7);
    }
    return arg1;
}

static s32 func_801E613C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 buffer[16];
    s32 x;

    x = arg2 + 3;
    intToDecStringShort(arg4 + 1, &buffer[0], ICON_BIG_DIGIT_0);
    // The first two arguments are pointers that func_801F0884 takes and returns, but with
    // pointer types gcc gives arg0 and arg1 each other's saved registers, so the match needs
    // integers here. Returning through arg1 is needed for the match as well.
    arg1 = (s32)func_801F0884((void *)arg0, (void *)arg1, (arg3 << 16) | (x & 0xFFFF), &buffer[3], g_menuTint[MENU_TINT_NORMAL]);
    return arg1;
}

/**
 * @brief Build a parameter struct on the stack and call func_8002B898.
 *
 * Constructs a 3-field struct: {u16 a2+0x80, u16 a3+0x1F, u32 0x1600D0}
 * and passes it along with g_menuTint[MENU_TINT_NORMAL] to func_8002B898.
 *
 * @param a0 First parameter (passed through).
 * @param a1 Second parameter (passed through).
 * @param a2 Width value (0x80 added).
 * @param a3 Height value (0x1F added).
 */
s32 func_801E61C0(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 buf[2];
    *(u16 *)((u8 *)buf + 0) = a2 + 0x80;
    *(u16 *)((u8 *)buf + 2) = a3 + 0x1F;
    *(s32 *)((u8 *)buf + 4) = 0x1600D0;
    return func_8002B898(a0, a1, (s32)buf, g_menuTint[MENU_TINT_NORMAL]);
}

s32 func_801E6204(SaveMenuCtx *ctx, s32 ot, s32 prim, s32 x, s32 y, s32 block) {
    // The save menu keeps its ordering table and display list cursor in integers.
    u8 *text;
    u32 color;
    s32 textColor;
    s32 drawText;
    s32 textX;
    s32 textY;
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    color = g_menuTint[MENU_TINT_NORMAL];
    textColor = DIALOG_COLOR_WHITE;
    drawText = 1;
    textX = x + FUNC_801E6204_LABEL_X_OFFSET;
    textY = y + FUNC_801E6204_LABEL_Y_OFFSET;

    switch (g_memoryCardBlockStatus[block]) {
    case BLOCK_FF8_SAVE:
        prim = func_801E5C38(ot, prim, x, y, block);
        prim = func_801E5BCC(ot, prim, x, y, block);
        prim = func_801E6060(ot, prim, x, y, block);
        prim = func_801E5D04(ot, prim, x, y, block);
        prim = func_801E5E30(ot, prim, x, y, block);
        prim = func_801E5DC4(ot, prim, x, y, block);
        prim = func_801E5EE0(ot, prim, x, y, block);
        prim = func_801E61C0(ot, prim, x, y);
        break;
    case BLOCK_DAMAGED:
        if (ctx->isLoading == 1) {
            text = GetSaveMenuLabel(SAVE_TEXT_CANT_LOAD_DAMAGED);
        } else {
            text = GetSaveMenuLabel(SAVE_TEXT_DATA_DAMAGED);
        }
        prim = func_801F0FEC((void *)ot, (void *)prim, textX, textY, text, textColor);
        break;
    case BLOCK_CHOCOBO_WORLD:
        text = GetSaveMenuLabel(SAVE_TEXT_CHOCOBO_WORLD);
        prim = func_801F0FEC((void *)ot, (void *)prim, textX, textY, text, textColor);
        color = FUNC_801E6204_DIM_COLOR(color);
        break;
    case BLOCK_CHOCOBO_WORLD_FAILED:
        text = GetSaveMenuLabel(SAVE_TEXT_CHOCOBO_WORLD_BAD_DOWNLOAD);
        prim = func_801F0FEC((void *)ot, (void *)prim, textX, textY, text, textColor);
        color = FUNC_801E6204_DIM_COLOR(color);
        break;
    case BLOCK_OTHER_TITLE:
        text = GetSaveMenuLabel(SAVE_TEXT_OTHER_TITLE);
        prim = func_801F0FEC((void *)ot, (void *)prim, textX, textY, text, textColor);
        color = FUNC_801E6204_DIM_COLOR(color);
        break;
    case BLOCK_UNUSED:
        text = GetSaveMenuLabel(SAVE_TEXT_UNUSED_BLOCK);
        prim = func_801F0FEC((void *)ot, (void *)prim, textX, textY, text, textColor);
        if (ctx->isLoading == 1) {
            color = FUNC_801E6204_DIM_COLOR(color);
        }
        break;
    case BLOCK_NO_CARD:
        drawText = 0;
        color = FUNC_801E6204_DIM_COLOR(color);
        break;
    }

    if (drawText != 0) {
        prim = func_801E613C(ot, prim, x, y, block);
    }
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = x;
    cfg->windowBackgroundRect.y = y;
    // The width and height go in with one word store, which the match needs.
    *(s32 *)&cfg->windowBackgroundRect.w = FUNC_801E6204_BOX_HEIGHT << 16 | FUNC_801E6204_BOX_WIDTH;
    return (s32)DrawMenuWindow((void *)ot, (void *)prim, ONE, color);
}

s32 func_801E653C(SaveMenuCtx *ctx, s32 ot, s32 prim) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 slide = ctx->pageSlide;
    s32 x = FUNC_801E653C_LIST_X;
    s32 y = FUNC_801E653C_LIST_Y;
    // The (u8) cast is needed for the match; a u8 local for the page doesn't match.
    s32 block = (u8)(ctx->selectedBlock / BLOCK_ROWS_PER_PAGE) * BLOCK_ROWS_PER_PAGE;
    s32 i;
    s32 column;
    s32 tableValue;

    if (slide != 0) {
        tableValue = D_801FA3C8[(slide < 0 ? -slide : slide) / 64];
        if (slide < 0) {
            tableValue = -tableValue;
            // Two statements, because the single expression doesn't match the original.
            column = block + BLOCK_ROWS_PER_PAGE;
            column %= MEMORY_CARD_BLOCK_COUNT;
        } else {
            column = block - BLOCK_ROWS_PER_PAGE;
            if (column < 0) {
                column = block + MEMORY_CARD_BLOCK_COUNT - BLOCK_ROWS_PER_PAGE;
            }
        }
        tableValue = tableValue * FUNC_801E653C_SLIDE_WIDTH / 4096;
        x += tableValue;
        if (slide > 0) {
            x -= FUNC_801E653C_SLIDE_WIDTH;
        } else {
            x += FUNC_801E653C_SLIDE_WIDTH;
        }
        for (i = 0; i < BLOCK_ROWS_PER_PAGE; i++) {
            prim = func_801E6204(ctx, ot, prim, x, y, i + column);
            y += FUNC_801E653C_ROW_SPACING;
        }
        x = tableValue + FUNC_801E653C_LIST_X;
        y = FUNC_801E653C_LIST_Y;
    }
    for (i = 0; i < BLOCK_ROWS_PER_PAGE; i++) {
        prim = func_801E6204(ctx, ot, prim, x, y, i + block);
        y += FUNC_801E653C_ROW_SPACING;
    }
    if (g_memoryCardBlockStatus[0] != BLOCK_NO_CARD) {
        cfg->iconType = 0;
        cfg->windowBackgroundRect.x = FUNC_801E653C_BOX_X;
        cfg->windowBackgroundRect.y = FUNC_801E653C_LIST_Y;
        cfg->windowBackgroundRect.w = FUNC_801E653C_BOX_W;
        cfg->iconSubType = 0;
        cfg->windowBackgroundRect.h = FUNC_801E653C_BOX_H;
        prim = func_801F5F60(ot, prim, g_menuTint[MENU_TINT_NORMAL], 3);
    }
    return prim;
}

s32 func_801E6754(SaveMenuCtx *ctx, s32 ot, s32 prim) {
    s32 clutFlags = 7;
    s32 x = ctx->titleMenuX;
    u8 *label;

    prim = func_801F0FEC((void *)ot, (void *)prim, x, 163, GetSaveMenuLabel(SAVE_TEXT_NEW_GAME), clutFlags);
    label = GetSaveMenuLabel(SAVE_TEXT_CONTINUE);
    if (ctx->anyCardReady == 0) {
        clutFlags = 1;
    }
    return func_801F0FEC((void *)ot, (void *)prim, x, 187, label, clutFlags);
}

/**
 * @brief Render save menu entry with string ID 0x0D.
 * @param a0 X position for rendering
 * @param a1 Y position for rendering
 */
s32 func_801E6804(s32 a0, s32 a1) {
    u8 *v0 = GetSaveMenuLabel(0x0D);
    return func_801F4274(a0, a1, v0, 0xC0, 0x64, 0x1000);
}

/**
 * @brief Render save menu entry with string ID 0x0E.
 * @param a0 X position for rendering
 * @param a1 Y position for rendering
 */
s32 func_801E6860(s32 a0, s32 a1) {
    u8 *v0 = GetSaveMenuLabel(0x0E);
    return func_801F4274(a0, a1, v0, 0xC0, 0x64, 0x1000);
}

/**
 * @brief Render save menu entry with string ID 0x16.
 * @param a0 X position for rendering
 * @param a1 Y position for rendering
 */
s32 func_801E68BC(s32 a0, s32 a1) {
    u8 *v0 = GetSaveMenuLabel(0x16);
    return func_801F4274(a0, a1, v0, 0xC0, 0x64, 0x1000);
}

// The save menu passes its ordering table and display list cursor around as integers, so ot and prim stay s32 to agree with func_801E6BE0.
s32 func_801E6918(s32 ot, s32 prim, s32 progress) {
    MenuDisplayConfig *cfg;
    ModeSprt *p;
    DR_TWIN *tw;
    u32 color;
    s32 width;
    s32 x;
    s32 y;
    s32 boxX;
    s32 boxY;

    width = (progress * 160) / 4096;
    width &= 0xFFFE;
    // The positions go through x, y, boxX and boxY because the match needs them loaded here, before the first packet. Writing the constants inline doesn't match.
    x = 112;
    y = 109;
    color = g_menuTint[MENU_TINT_NORMAL];
    cfg = &g_menuDisplayCfg;
    boxX = 104;
    boxY = 100;
    // The SDK builds this packet only through the SetTexWindow call, which the original doesn't make.
    tw = (DR_TWIN *)prim;
    setlen(tw, 2);
    tw->code[0] = TEXWINDOW_OFF;
    tw->code[1] = 0;
    addPrimFast(ot, tw);
    prim += sizeof(DR_TWIN);
    p = (ModeSprt *)prim;
    setSprtRGBC(p, color);
    setlen(p, 7);
    p->drawMode = _get_mode(1, 0, getTPage(0, 0, ICON_TPAGE_X, ICON_TPAGE_Y));
    p->texWindow[0] = TEXWINDOW(31, 31, 0, 2);
    p->texWindow[1] = 0;
    p->code = SPRT_CODE >> SPRT_CODE_SHIFT;
    setXY0(p, x, y);
    setWH(p, width, 8);
    // u0, v0 and clut go in with one word store, which the match needs.
    *(u32 *)&p->u0 = getClut(256, 229) << 16;
    addPrimFast(ot, p);
    prim += sizeof(ModeSprt);
    p = (ModeSprt *)prim;
    x = 111;
    y = 108;
    setSprtRGBC(p, color);
    setlen(p, 7);
    p->drawMode = _get_mode(1, 0, getTPage(0, 0, ICON_TPAGE_X, ICON_TPAGE_Y));
    p->texWindow[0] = TEXWINDOW(31, 31, 2, 3);
    p->texWindow[1] = 0;
    p->code = SPRT_CODE >> SPRT_CODE_SHIFT;
    setXY0(p, x, y);
    // Width 162 and height 8 go in with one word store, which the match needs.
    setSprtWH(p, 8 << 16 | 162);
    *(u32 *)&p->u0 = getClut(256, 226) << 16;
    addPrimFast(ot, p);
    cfg->iconType = ICON_INFO;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = boxX;
    cfg->windowBackgroundRect.y = boxY;
    // Width 176 and height 24 go in with one word store, which the match needs.
    *(s32 *)&cfg->windowBackgroundRect.w = 24 << 16 | 176;
    return (s32)DrawMenuWindow((void *)ot, p + 1, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

s32 func_801E6A80(s32 ot, s32 prim, s32 arg2, s32 arg3) {
    s32 progress;

    arg3 *= 53;
    progress = 4096;
    if (arg2 < 8) {
        progress = arg2 << 9;
    }
    // The result goes back into prim because the match needs it.
    prim = (s32)func_801F4168((void *)ot, (void *)prim, GetSaveMenuLabel(SAVE_TEXT_DATA_SAVED), 192, arg3 + 68, progress, 87);
    return prim;
}

s32 func_801E6B1C(s32 ot, func_801E6B1C_prim *prim, s32 brightness) {
    s32 shade;
    s32 i, x, y, tx;
    s32 ty = 256;

    shade = brightness / 32;
    y = x = tx = 0;
    for (i = 0; i < 384; i += 128, x += 128, tx += 64) {
        setlen(prim, 5);
        prim->tpage.code[0] = _get_mode(1, 0, getTPage(1, 0, tx, ty));
        prim->code = 0x64;
        prim->r0 = shade;
        prim->g0 = shade;
        prim->b0 = shade;
        prim->x0 = x;
        prim->y0 = y;
        prim->w = 128;
        prim->h = 145;
        prim->u0 = 0;
        prim->v0 = 0;
        prim->clut = 0x36A0;
        addPrimFast(ot, prim);
        prim++;
    }
    return (s32)prim;
}

s32 func_801E6BE0(SaveMenuCtx *ctx, s32 arg1, s32 arg2) {
    s32 result = arg2;
    s32 displayListHead;
    // Going through y keeps these constants out of saved registers, which the match needs.
    s32 y;

    if (ctx->brightness != 0) {
        displayListHead = getDisplayListHead();
        func_801F1AFC();
        setMenuBrightness(ctx->brightness);
        if (ctx->savedPopupTimer != 0) {
            result = func_801E6A80(arg1, result, ctx->savedPopupTimer, (ctx->selectedBlock % 3) & 0xFF);
        }
        if (ctx->showProgress != 0) {
            result = func_801E6918(arg1, result, ctx->progress);
        }
        switch (ctx->layout) {
        case 0:
            ctx->helpMsg = 0;
            result = func_801E6B1C(arg1, (func_801E6B1C_prim *)func_801E6754(ctx, arg1, result), ctx->brightness);
            break;
        case 1:
            ctx->infoMsg = GetSaveMenuLabel(SAVE_TEXT_MEMORY_CARD);
            if (ctx->showChocoboColumn != 0) {
                y = 0x54;
                result = func_801E5688(ctx, arg1, result, ctx->cardColumnX, y, 0);
                y = 0x88;
                result = func_801E5688(ctx, arg1, result, ctx->cardColumnX, y, 1);
                y = 0x54;
                result = func_801E579C(ctx, arg1, result, ctx->chocoboColumnX, y, 0);
                y = 0x88;
                result = func_801E579C(ctx, arg1, result, ctx->chocoboColumnX, y, 1);
            } else {
                y = 0x54;
                result = func_801E5688(ctx, arg1, result, ctx->cardColumnX, y, 0);
                y = 0x88;
                result = func_801E5688(ctx, arg1, result, ctx->cardColumnX, y, 1);
            }
            break;
        case 3:
            result = func_801E58C0(ctx, arg1, result);
            break;
        case 2:
            result = func_801E591C(ctx, arg1, result);
            break;
        case 4:
            // The original keeps the display-list cursor in an integer.
            result = (s32)func_801F6FE4((void *)arg1, (void *)result, 1, 0x1000);
            // Layout 4 falls through into layout 5.
        case 5:
            result = func_801E653C(ctx, arg1, result);
            break;
        case 6:
            result = func_801E591C(ctx, arg1, result);
            break;
        case 11:
            ctx->helpMsg = 0;
            result = func_801E5AE8(ctx, arg1, result);
            break;
        case 12:
            ctx->helpMsg = 0;
            result = func_801E5A8C(ctx, arg1, result);
            break;
        case 13:
            ctx->helpMsg = 0;
            result = func_801E5B70(ctx, arg1, result);
            break;
        case 7:
            result = func_801E591C(ctx, arg1, result);
            break;
        case 9:
            ctx->helpMsg = 0;
            result = func_801E5978(ctx, arg1, result);
            break;
        case 10:
            ctx->helpMsg = 0;
            result = func_801E59D4(ctx, arg1, result);
            break;
        case 14:
            ctx->helpMsg = 0;
            result = func_801E5A30(ctx, arg1, result);
            break;
        case 8:
            ctx->helpMsg = 0;
            // The original keeps the display-list cursor in an integer.
            result = (s32)func_801F6FE4((void *)arg1, (void *)result, 1, 0x1000);
            break;
        case 15:
            ctx->helpMsg = 0;
            result = func_801E591C(ctx, arg1, func_801E6804(arg1, result));
            break;
        case 16:
            ctx->helpMsg = 0;
            result = func_801E68BC(arg1, result);
            break;
        case 17:
            ctx->helpMsg = 0;
            result = func_801E591C(ctx, arg1, func_801E6860(arg1, result));
            break;
        }
        if (ctx->layout != 0) {
            y = 6;
            displayListHead = func_801E5464(arg1, func_801E5510(ctx, arg1, displayListHead, 0x18, y), 0x1E, 0x1D, ctx->helpMsg);
            if (func_801EFFB8() != MENU_SAVE) {
                func_801F1DB0(0x1000);
            }
        }
        func_801F1B10();
        storeGpuPacket(displayListHead);
    }
    return result;
}

void func_801E700C(s32 arg0, SaveMenuCtx *ctx) {
    s32 width;
    s32 slotWidth;
    u8 *label;

    ctx->pollPort = 0;
    ctx->cardStatus[0] = 3;
    ctx->cardStatus[1] = 3;
    ctx->hasPocketStation[0] = 0;
    ctx->hasPocketStation[1] = 0;
    if (ctx->showChocoboColumn != 0) {
        ctx->cardColumnWidth = getFirstLineWidth(GetSaveMenuLabel(SAVE_TEXT_FINAL_FANTASY_SAVE)) + FUNC_801E700C_BOX_PADDING;
        ctx->cardColumnX = (FUNC_801E700C_HALF_WIDTH - ctx->cardColumnWidth) / 2 + 16;
        ctx->chocoboColumnWidth = getFirstLineWidth(GetSaveMenuLabel(SAVE_TEXT_CHOCOBO_WORLD)) + FUNC_801E700C_BOX_PADDING;
        // The chocobo column is centred using the card column's width, not its own.
        ctx->chocoboColumnX = (FUNC_801E700C_HALF_WIDTH - ctx->cardColumnWidth) / 2 + FUNC_801E700C_HALF_WIDTH;
    } else {
        ctx->cardColumnWidth = getFirstLineWidth(GetSaveMenuLabel(SAVE_TEXT_FINAL_FANTASY_SAVE)) + FUNC_801E700C_BOX_PADDING;
        ctx->cardColumnX = (FUNC_801E700C_SCREEN_WIDTH - ctx->cardColumnWidth) / 2;
    }
    width = getFirstLineWidth(GetSaveMenuLabel(SAVE_TEXT_SLOT_1));
    label = GetSaveMenuLabel(SAVE_TEXT_SLOT_2);
    if (width < getFirstLineWidth(label)) {
        slotWidth = getFirstLineWidth(label);
    } else {
        slotWidth = width;
    }
    // Going through width keeps the padded value in a saved register, which the match needs.
    width = slotWidth + FUNC_801E700C_BOX_PADDING;
    ctx->slotLabelWidth = width;

    // The original also works out the wider of the Yes and No labels, then never uses it.
    width = getFirstLineWidth(GetSaveMenuLabel(SAVE_TEXT_YES));
    label = GetSaveMenuLabel(SAVE_TEXT_NO);
    if (width < getFirstLineWidth(label)) {
        getFirstLineWidth(label);
    }
    ctx->helpMsg = 0;
}

void func_801E7190(s32 arg0) {
    SaveMenuCtx *ctx;

    // The menu task calls the tick callback with the task pointer and ignores its result.
    ctx = func_801F179C((MenuTickCallback)func_801E3098, func_801E6BE0);
    func_801F1DBC(8);
    setCdBusyFlag();
    PSX_NULLABLE(ctx)->showChocoboColumn = 0;
    if (ctx != NULL) {
        if (func_801EFFB8() != MENU_SAVE) {
            if (getChocoboWorldPtr()->flags & CHOCOBO_FLAG_ENABLED) {
                ctx->showChocoboColumn = 1;
            }
        }
        func_801E700C(arg0, ctx);
        ctx->isLoading = 0;
        ctx->layout = 1;
        func_801E3098(ctx);
    }
    if (func_801EFFB8() == MENU_SAVE) {
        PSX_NULLABLE(ctx)->brightness = 0;
        func_801F1DB0(0);
    }
    g_chocoboWorldChanged = 0;
}

void func_801E7268(s32 arg0) {
    SaveMenuCtx *ctx;
    s32 width;

    // The menu task calls the tick callback with the task pointer and ignores its result.
    ctx = func_801F179C((MenuTickCallback)func_801E3098, func_801E6BE0);
    g_gameState.config.flags = 0;
    g_gameState.config.analogVolume = 2;
    func_801F798C();
    func_801F7928();
    func_801F7954();
    if (func_801EFFB8() == MENU_TITLE) {
        func_801F1D34(D_801EBD38);
        func_801F1DB0(0);
    }
    setCdBusyFlag();
    loadOverlayWithTimCallback(0x10, MENU_SUBOVERLAY_ADDR);
    if (ctx != NULL) {
        ctx->showChocoboColumn = 0;
        func_801E700C(arg0, ctx);
        ctx->isLoading = 1;
        ctx->layout = 0;
        width = getFirstLineWidth(GetSaveMenuLabel(SAVE_TEXT_NEW_GAME));
        // CLAMP evaluates its second argument twice, so when the CONTINUE label is wider it is looked up again.
        width = CLAMP(width, getFirstLineWidth(GetSaveMenuLabel(SAVE_TEXT_CONTINUE)), width);
        ctx->titleMenuX = (384 - width) / 2;
        func_801E3098(ctx);
    }
    g_chocoboWorldChanged = 0;
    if (GetVideoMode() == MODE_PAL) {
        g_engine.repeatDelays.b.lo = 13;
        g_engine.repeatDelays.b.hi = 4;
    }
}

/** @brief Call memzero16 with g_gameState and 0x13A. */
static void func_801E73C0(void) {
    memzero16((s32 *)&g_gameState, 0x13A);
}

/**
 * @brief Wrapper that calls func_801E7428 (save menu handler).
 */
static void func_801E73E8(void) {
    func_801E7428();
}

/**
 * @brief Wrapper that calls recalcPartyStats (save menu input handler).
 */
static void func_801E7408(void) {
    recalcPartyStats();
}

/**
 * @brief Initialize save menu handler state.
 *
 * Gets the save handler context, clears the first 0x6E bytes and bytes
 * 0x6E-0x72, clears bit 24 of the flags word at offset 0x70, sets
 * the word at 0x7C to 1, then registers 0x21 menu items via
 * modifyItemQuantity.
 */
void func_801E7428(void) {
    s32 s0;
    u8 *a1 = (u8 *)getTripleTriadData();
    s32 v0;

    s0 = 0x6D;
    v0 = (s32)a1 + 0x6D;
    do {
        *(u8 *)v0 = 0;
        s0--;
        v0--;
    } while (s0 >= 0);

    s0 = 4;
    v0 = (s32)a1 + 4;
    do {
        *(u8 *)(v0 + 0x6E) = 0;
        s0--;
        v0--;
    } while (s0 >= 0);

    *(s32 *)(a1 + 0x70) = *(s32 *)(a1 + 0x70) & (s32)0xFEFFFFFF;
    *(s32 *)(a1 + 0x7C) = 1;

    s0 = 0;
    do {
        modifyItemQuantity(s0 + 0x4D, s0 + 0xC8);
        s0++;
    } while (s0 < 0x21);
}

/**
 * @brief Read save menu checksum value.
 * @return Value of D_801EC2E4.
 */
s32 func_801E74BC(void) {
    return D_801EC2E4;
}

/** @brief Draw inner panel with section id 0xE and clear flag. */
u8 *func_801E74CC(s32 a0) {
    return func_801F08D4(1, 0xE, a0, 0);
}

/** @brief Draw inner panel with section id 0xE and set flag. */
u8 *func_801E74F8(s32 a0) {
    return func_801F08D4(1, 0xE, a0, 1);
}

/**
 * @brief Compute save menu state from input flags.
 *
 * Returns -1 if input is -1, clears bit 4 and returns the result
 * if bit 4 is set, otherwise returns 4.
 *
 * @param a0 Input flags value.
 * @return Processed state value.
 */
s32 func_801E7524(s32 a0) {
    if (a0 == -1) {
        return -1;
    }
    if ((a0 & 0x10) == 0) {
        return 4;
    }
    return a0 & ~0x10;
}

/**
 * @brief Compute XOR checksum from game state fields.
 *
 * XORs three values from the g_gameState region (at offsets 0xCD0, 0xB0C,
 * and 0xCDC with the latter shifted left 16), then XORs with the result
 * of func_801E74BC.
 *
 * @return XOR checksum value.
 */
s32 func_801E7550(void) {
    s32 result;

    result = g_gameState.mainData.playTimeSeconds ^ g_gameState.mainData.party.gil ^ (g_gameState.mainData.fieldCDC << 0x10);
    return result ^ func_801E74BC();
}

/**
 * @brief Compute and store save data checksum fields.
 *
 * Gets save data pointer, checks bit 15 of halfword at offset 0xC.
 * If not set, calls several computation functions and stores results
 * at offsets 0x28 (XOR checksum) and 0x2C (combined checksum byte).
 */
void func_801E7598(void) {
    s32 s0;
    u8 *s1 = (u8 *)getChocoboWorldPtr();
    if ((*(u16 *)(s1 + 0xC) & 0x8000) == 0) {
        func_801EB928();
        func_801EB890();
        *(s32 *)(s1 + 0x28) = func_801E7550();
        s0 = func_801EB0B8();
        s0 += func_801E74BC();
        s1[0x2C] = s0;
    }
}

/**
 * @brief Process save menu input and update state flags.
 *
 * Reads a gamepad input byte from s0[0x3C], shifts left 4,
 * passes through func_801EAE98 then func_801E7524. Based on result:
 * - 0: checks flags at s1[0] and updates s0[0x45] with bit manipulation
 * - -1: stores 8 to s0[0x45]
 * - positive: stores result to s0[0x45]
 *
 * @param a0 Save menu context pointer.
 * @return Processed input result.
 */
/**
 * @brief Process save menu input and update state flags.
 *
 * Reads a gamepad input byte from a0[0x3C], shifts left 4,
 * passes through func_801EAE98 then func_801E7524. Based on result:
 * - 0: checks flags at save data and updates a0[0x45] with bit manipulation
 * - -1: stores 8 to a0[0x45]
 * - positive: stores result to a0[0x45]
 *
 * @param a0 Save menu context pointer.
 * @return Processed input result.
 */
s32 func_801E760C(func_801E7BE8_arg0 *arg0) {
    s32 state;
    ChocoboWorldData *chocobo;

    chocobo = getChocoboWorldPtr();
    state = func_801EAE98(arg0->unk3C << 4);
    state = func_801E7524(state);
    if (state != 0) {
        if (state > 0) {
            arg0->unk45 = FUNC_801E7BE8_UNK45_FLAG_3;
        } else {
            if (state != -1) {
                arg0->unk45 = FUNC_801E7BE8_UNK45_FLAG_3;
            }
        }
        return state;
    }
    if (chocobo->flags & CHOCOBO_FLAG_ENABLED) {
        if (chocobo->flags & CHOCOBO_FLAG_IN_WORLD) {
            arg0->unk45 |= FUNC_801E7BE8_UNK45_FLAG_1 | FUNC_801E7BE8_UNK45_FLAG_2;
            arg0->unk45 &= ~FUNC_801E7BE8_UNK45_FLAG_0;
        } else {
            arg0->unk45 |= FUNC_801E7BE8_UNK45_FLAG_0 | FUNC_801E7BE8_UNK45_FLAG_2;
            arg0->unk45 &= ~FUNC_801E7BE8_UNK45_FLAG_1;
        }
    }
    return state;
}

INCLUDE_ASM("asm/ovl/menusav/nonmatchings/menusav", func_801E76C4); /* 0x16C */

void func_801E7830(ChocoboWorldData *arg0) {
    ChocoboWorldData *chocobo = getChocoboWorldPtr();

    mcZeroFrame((u8 *)arg0);
    *arg0 = *chocobo;
    arg0->itemClassACount = 0;
    arg0->itemClassBCount = 0;
    arg0->itemClassCCount = 0;
    arg0->itemClassDCount = 0;
    arg0->flags |= CHOCOBO_FLAG_IN_WORLD;
    if (chocobo->level == CHOCOBO_LEVEL_MAX) {
        arg0->level = 0;
    } else {
        arg0->level = func_801EB1DC(arg0->level);
    }
    arg0->unkE = 1;
    arg0->idRelated &= ~CHOCOBO_ID_RELATED_FLAG_8000;
}

/**
 * @brief Initialize save data structure with checksum and set active flag.
 *
 * Calls getChocoboWorldPtr to get the save data pointer, then func_801E74BC to
 * compute a checksum/value which is stored at offset 0x14. Sets bit 0x2
 * in the flags byte at offset 0x0.
 */
void func_801E78FC(void) {
    u8 *s0 = (u8 *)getChocoboWorldPtr();
    s32 v0 = func_801E74BC();
    *(s32 *)(s0 + 0x14) = v0;
    s0[0] |= 2;
}

void func_801E7938(func_801E7BE8_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 x = 39;
    s32 y = (arg2 % 4) * 15 + 65;
    s32 scaled = D_801FA3C8[arg0->unk32 / 64] * 384;
    s32 offset = scaled >> 12;

    /**
     * A plain "/ 4096" puts the rounding add in the branch delay slot, but the original
     * shifts first and rounds a negative value afterwards. Setting x before subtracting
     * is also needed for the match.
     */
    if (scaled < 0) {
        offset = (scaled + 4095) >> 12;
    }
    x -= offset;
    func_801F0A34(arg1, 0, x, y);
}

INCLUDE_ASM("asm/ovl/menusav/nonmatchings/menusav", func_801E79CC); /* 0xB8 */

/**
 * @brief Poll for card data availability, up to 8 attempts.
 *
 * Tries func_8004F200 up to 8 times. If it succeeds, extracts
 * data via sfxUpdate and stores status 2. Returns the
 * result from the stack local.
 *
 * @param a0 Save context pointer (byte at 0x3C used as port).
 * @param a1 Second parameter for func_8004F200.
 * @return Card data result, or 2 if successful.
 */
static s32 func_801E7A84(func_801E7BE8_arg0 *a0, func_801E7BE8_D_801D1000 *a1) {
    s32 s0 = 0;
    s32 result;

    do {
        if (func_8004F200(a0->unk3C << 4, a1, 0x280, 0x80) != 0) {
            sfxUpdate(0, 0, &result);
            break;
        }
        s0++;
    } while (s0 < 8);

    if (s0 == 8) {
        result = 2;
    }

    return result;
}

/** @brief Call loadSubOverlay with a0 + 0xB4 and 0x801D3000. */
static void func_801E7B18(s32 a0) {
    loadSubOverlay(a0 + 0xB4, 0x801D3000);
}

/**
 * @brief Compute pointer to save slot data entry by index.
 * @param a0 Save slot index (stride 68).
 * @return Address of D_801EBD5C + a0 * 68.
 *
 */
static D_801EBD5C_Entry *func_801E7B40(s32 a0) {
    D_801EBD5C_Entry *base = D_801EBD5C;
    return &base[a0];
}

/**
 * @brief Advance save data loading state machine.
 *
 * Polls pollCdReadStatus for DMA completion. When complete, advances
 * the state byte at a0[0x44]:
 * - State 0: transition to 1
 * - State 1: initiate read via loadSubOverlay, transition to 2
 * - State 2: transition to 3
 * - State 3+: no-op
 *
 * @param a0 Save context pointer.
 */
/**
 * @brief Advance save data loading state machine.
 *
 * Polls pollCdReadStatus for DMA completion. When complete, advances
 * the state byte at a0[0x44]:
 * - State 0: transition to 1
 * - State 1: initiate read via loadSubOverlay, transition to 2
 * - State 2: transition to 3
 * - State 3+: no-op
 *
 * @param a0 Save context pointer.
 */
void func_801E7B5C(func_801E7BE8_arg0 *a0) {
    if (pollCdReadStatus() == 0) {
        switch (a0->unk44) {
        case 0:
            a0->unk44 = 1;
            break;
        case 1:
            loadSubOverlay(3, MENU_SUBOVERLAY_ADDR + 0x800);
            a0->unk44 = 2;
            break;
        case 2:
            a0->unk44 = 3;
            break;
        }
    }
}

static void func_801E7BE8(func_801E7BE8_arg0 *arg0) {
    u16 temp_fp;
    u16 temp_s2;
    u16 var_v0;
    u16 *temp_s6;

    temp_fp = g_menuDisplayCfg.inputRepeat;
    temp_s2 = g_menuDisplayCfg.inputNew;
    temp_s6 = &arg0->unk10;
    var_v0 = *temp_s6;
loop_1:
    switch (var_v0) {
    case 0x0:
        arg0->unk20 = func_801E74CC(0);
        *temp_s6 = 1;
        break;
    case 0x1:
        arg0->unk2C += 0x100;
        if (arg0->unk2C >= 0x1000) {
            arg0->unk2C = 0x1000;
            if (pollCdReadStatus() == 0) {
                *temp_s6 = 2;
            }
        }
        break;
    case 0x2:
        arg0->unk56 = 0;
        arg0->unk20 = func_801E74CC(0);
        *temp_s6 = 3;
        break;
    case 0x3:
        *temp_s6 = 4;
        break;
    case 0x4: {
        s32 temp_v0;

        func_801EAE74();
        do {
            temp_v0 = func_801EAE98(arg0->unk3C << 4);
        } while (temp_v0 == -1);
        temp_v0 = func_801E7524(temp_v0);
        if (temp_v0 < 0 || temp_v0 >= 2) {
            arg0->unk24 = func_801E74CC(0xA);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
        } else {
            arg0->unk3E = 0;
            initCardEventHandlers();
            temp_v0 = pollCardReady(arg0->unk3C << 4);
            switch (temp_v0) {
            case 2:
                arg0->unk3E = 1;
            case 0:
                *temp_s6 = 5;
                break;
            default:
                arg0->unk24 = func_801E74CC(0xA);
                arg0->unk16 = 0x46;
                arg0->unk18 = 0x46;
                *temp_s6 = 0x4A;
                break;
            }
        }
        break;
    }
    case 0x5: {
        s32 temp_v0;

        if (arg0->unk3E == 0) {
            D_801EC2B0.name[0] = 0;
            temp_v0 = openFirstFileRetry(arg0->unk3C << 4, D_8005624C, &D_801EC2B0);
        } else {
            temp_v0 = 0;
        }
        if (temp_v0 == 0) {
            D_801EC2D0 = 0xFFFF;
            *temp_s6 = 6;
        } else {
            *temp_s6 = 0x1E;
        }
        break;
    }
    case 0x6: {
        struct DIRENTRY sp18;
        s32 var_s0;
        s32 temp_v0;

        if (arg0->unk3E == 0) {
            sp18.name[0] = 0;
            temp_v0 = openFirstFileRetry(arg0->unk3C << 4, "*", &sp18);
            for (var_s0 = 0; temp_v0 != 0; temp_v0 = cardNextFile(&sp18)) {
                var_s0 += sp18.size;
            }
        } else {
            var_s0 = 0;
        }
        arg0->unk42 = 0xF - var_s0 / 0x2000;
        if (arg0->unk42 >= 7) {
            *temp_s6 = 7;
        } else {
            arg0->unk24 = func_801E74CC(2);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
        }
        break;
    }
    case 0x7:
        func_801EAE74();
        playSoundEffect(0x10);
        arg0->unk3F = 0;
        func_801F728C(func_801E74CC(1), 0x46);
        arg0->unk3D = 1;
        loadOverlayWithTimCallback(0xB4, 0x801D3000);
        D_801EC2F4 = 1;
        arg0->unk44 = 0;
        *temp_s6 = 8;
    case 0x8: {
        u32 temp_s0;

        temp_s0 = func_801E7524(func_801EAE98(arg0->unk3C << 4));
        func_801E7B5C(arg0);
        // The result is held unsigned and compared signed. A signed variable makes gcc merge the two compares.
        if ((s32)temp_s0 >= 2 || (s32)temp_s0 < -1) {
            arg0->unk24 = func_801E74CC(0xA);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
            break;
        }
        arg0->unk3F = func_801F6768(temp_fp, 2, arg0->unk3F);
        func_801F6F88(arg0->unk3F);
        if (temp_s2 & PADRdown) {
            sendSpuCommand(2);
            arg0->unk3D = 0;
            if (arg0->unk3F != 0) {
                *temp_s6 = 0x46;
            } else {
                *temp_s6 = 0xA;
            }
        }
        if (temp_s2 & PADRup) {
            sendSpuCommand(3);
            *temp_s6 = 0x46;
        }
        break;
    }
    case 0x9:
        loadOverlayWithTimCallback(0xB4, 0x801D3000);
        D_801EC2F4 = 1;
        arg0->unk44 = 0;
        *temp_s6 = 0xA;
        break;
    case 0xA:
        func_801EAE4C();
        *temp_s6 = 0xB;
        break;
    case 0xB: {
        s32 temp_v0;

        func_801E7B5C(arg0);
        if ((temp_v0 = func_801E7524(func_801EAE98(arg0->unk3C << 4))) >= 2 || temp_v0 < -1) {
            arg0->unk24 = func_801E74CC(0xA);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
            break;
        }
        if (arg0->unk44 == 3) {
            if (arg0->unk3E == 0) {
                *temp_s6 = 0x13;
            } else {
                *temp_s6 = 0xC;
            }
        }
        break;
    }
    case 0xC: {
        u8 *temp_s0;

        arg0->unk20 = 0;
        playSoundEffect(0x10);
        temp_s0 = func_801E74CC(arg0->unk3C + 8);
        func_801EAE74();
        arg0->unk3F = 1;
        func_801F728C(temp_s0, 0x37);
        arg0->unk3D = 1;
        *temp_s6 = 0xD;
    }
    case 0xD: {
        s32 temp_v0;

        if ((temp_v0 = func_801E7524(func_801EAE98(arg0->unk3C << 4))) >= 2 || temp_v0 < -1) {
            arg0->unk24 = func_801E74CC(0xA);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
            break;
        }
        arg0->unk3F = func_801F6768(temp_fp, 2, arg0->unk3F);
        func_801F6F88(arg0->unk3F);
        if (temp_s2 & PADRdown) {
            sendSpuCommand(2);
            arg0->unk3D = 0;
            if (arg0->unk3F != 0) {
                *temp_s6 = 0x46;
            } else {
                arg0->unk24 = GetSaveMenuLabel(0xD);
                arg0->unk30 = 1;
                *temp_s6 = 0xE;
            }
            if (temp_s2 & PADRup) {
                sendSpuCommand(3);
                *temp_s6 = 0x46;
            }
        }
        break;
    }
    case 0xE:
        *temp_s6 = 0xF;
        break;
    case 0xF:
        *temp_s6 = 0x10;
        break;
    case 0x10:
        if (func_800379AC(arg0->unk3C << 4) == 1) {
            *temp_s6 = 0x11;
        } else {
            arg0->unk24 = func_801E74CC(0x2A);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
        }
        break;
    case 0x11:
        playSoundEffect(0x10);
        arg0->unk24 = GetSaveMenuLabel(0xE);
        arg0->unk30 = 0x3C;
        *temp_s6 = 0x12;
        break;
    case 0x12:
        arg0->unk30--;
        if (temp_s2 & (PADRup | PADRdown)) {
            func_801F7BEC(temp_s2);
            arg0->unk30 = 0;
        }
        if (arg0->unk30 <= 0) {
            *temp_s6 = 0x13;
        }
        break;
    case 0x13:
        arg0->unk4A = 0;
        arg0->unk20 = func_801E74CC(0x14);
        arg0->unk41 = 1;
        arg0->unk2E = 0;
        arg0->unk4B = 0;
        *temp_s6 = 0x14;
        break;
    case 0x14:
        arg0->unk2E += 0x199;
        if (arg0->unk2E >= 0x1000) {
            arg0->unk2E = 0x1000;
            *temp_s6 = 0x15;
        }
        break;
    case 0x15:
        *temp_s6 = 0x16;
        break;
    case 0x16:
        *temp_s6 = 0x17;
        break;
    case 0x17: {
        func_801E7BE8_sp40 sp40;
        s32 temp_s0;
        s32 temp_s0_2;
        s32 temp_s0_3;
        s32 var_s3;
        s32 var_s3_2;
        s32 var_s5;
        s32 temp_v0;

        var_s5 = arg0->unk4B << 0xE;
        var_s3 = 0x4000;
        if (arg0->unk4B == 2) {
            var_s3 = 0x6000;
        }
        if (arg0->unk4B == 0) {
            temp_s0 = GetHeaderSize();
            temp_v0 = createCardFile(arg0->unk3C << 4, D_8005624C, 0xE000);
            if (temp_v0 == -1) {
                var_v0 = 0x1D;
                goto loop_1;
            }
            if (temp_v0 == 2 && readCardCreate(arg0->unk3C << 4, D_8005624C, &sp40, 0x80, 0) == 0x80 && compareBytes(sp40.unk52, "MCX0", 4) != 0) {
                arg0->unk41 = 0;
                arg0->unk20 = 0;
                arg0->unk4A = 1;
                loadOverlayWithTimCallback(9, 0x801D5000);
                func_801EAE74();
                *temp_s6 = 0x20;
                break;
            }
            btlMemcpyForward((u8 *)GetSaveErrorHeader(), (u8 *)MENU_SUBOVERLAY_ADDR, temp_s0);
            (PSX_RAM(func_801E7BE8_D_801D1000, 0x801D1000))->unk.unk3 = 7;
            copyString((PSX_RAM(func_801E7BE8_D_801D1000, 0x801D1000))->unk.unk4, D_80056260);
            func_801EB00C(1, arg0->unk3C << 4, 1, 0x36);
            temp_v0 = writeCardSector(arg0->unk3C << 4, D_8005624C, 0x801D1000, temp_s0, 0);
            var_s3 -= temp_v0;
            if (temp_v0 != temp_s0) {
                func_801EB054(1, arg0->unk3C << 4);
                var_v0 = 0x1D;
                goto loop_1;
            }
            var_s5 += temp_v0;
        }
        if (writeCardSector(arg0->unk3C << 4, D_8005624C, var_s5 + 0x801D1800, var_s3, var_s5) != var_s3) {
            func_801EB054(1, arg0->unk3C << 4);
            var_v0 = 0x1D;
            goto loop_1;
        }
        if (arg0->unk4B == 2) {
            var_s3_2 = 0x80;
            temp_s0_2 = GetHeaderSize() - 0x80;
            if (writeCardSector(arg0->unk3C << 4, D_8005624C, 0x801D1880, temp_s0_2, var_s3_2) != temp_s0_2) {
                func_801EB054(1, arg0->unk3C << 4);
                var_v0 = 0x1D;
                goto loop_1;
            }
            temp_s0_3 = writeCardSector(arg0->unk3C << 4, D_8005624C, 0x801D1800, 0x80, 0);
            func_801EB054(1, arg0->unk3C << 4);
            if (temp_s0_3 != var_s3_2) {
                var_v0 = 0x1D;
                goto loop_1;
            }
            arg0->unk20 = func_801E74CC(0x1A);
            playSoundEffect(0x13);
        }
        func_801EAE74();
        *temp_s6 = 0x18;
        break;
    }
    case 0x18: {
        s32 temp_v0;

        temp_v0 = func_801E7524(func_801EAE98(arg0->unk3C << 4));
        if (temp_v0 != -1 && temp_v0 != 0) {
            var_v0 = 0x1D;
            goto loop_1;
        }
        arg0->unk54 = D_801EBD54[arg0->unk4B];
        *temp_s6 = 0x19;
        break;
    }
    case 0x19: {
        s32 temp_v0;

        temp_v0 = func_801E7524(func_801EAE98(arg0->unk3C << 4));
        if (temp_v0 != -1 && temp_v0 != 0) {
            var_v0 = 0x1D;
            goto loop_1;
        }
        if (arg0->unk4B == 2 && (temp_s2 & PADRdown)) {
            sendSpuCommand(2);
            arg0->unk54 = 0;
        }
        if (--arg0->unk54 < 0) {
            *temp_s6 = 0x1A;
        }
        break;
    }
    case 0x1A: {
        s32 temp_v0;

        temp_v0 = func_801E7524(func_801EAE98(arg0->unk3C << 4));
        if (temp_v0 != -1 && temp_v0 != 0) {
            var_v0 = 0x1D;
            goto loop_1;
        }
        arg0->unk2E -= 0x199;
        if (arg0->unk2E <= 0) {
            arg0->unk2E = 0;
            arg0->unk4B++;
            if (arg0->unk4B >= 3) {
                arg0->unk41 = 0;
                *temp_s6 = 0x1C;
            } else {
                *temp_s6 = 0x1B;
            }
        }
        break;
    }
    case 0x1B: {
        s32 temp_v0;

        temp_v0 = func_801E7524(func_801EAE98(arg0->unk3C << 4));
        if (temp_v0 != -1 && temp_v0 != 0) {
            var_v0 = 0x1D;
            goto loop_1;
        }
        arg0->unk2E += 0x199;
        if (arg0->unk2E >= 0x1000) {
            arg0->unk2E = 0x1000;
            func_801EAE4C();
            *temp_s6 = 0x16;
        }
        break;
    }
    case 0x1C: {
        u8 *temp_s0;

        temp_s0 = func_801E74CC(0x1A);
        arg0->unk4A = 1;
        arg0->unk20 = temp_s0;
        if (D_801EC2F4 != 0) {
            loadOverlayWithTimCallback(9, 0x801D5000);
            D_801EC2F4 = 0;
        }
        *temp_s6 = 2;
        break;
    }
    case 0x1D:
        arg0->unk41 = 0;
        arg0->unk20 = 0;
        arg0->unk24 = func_801E74CC(7);
        arg0->unk16 = 0x46;
        arg0->unk18 = 0x46;
        *temp_s6 = 0x4A;
        break;
    case 0x1E: {
        u32 spC0;
        s32 var_a1;

        initCardEventHandlers();
        func_801EAE4C();
        if (func_800509C0(arg0->unk3C << 4, &D_801EC2E0) == 0) {
            arg0->unk24 = func_801E74CC(0xA);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
        } else {
            sfxUpdate(0, 0, &spC0);
            var_a1 = D_801EC2E0;
            switch (spC0) {
            case 0:
            case 3:
                if (var_a1 != 0 && var_a1 != D_801EC2D0 / 64) {
                    arg0->unk24 = func_801E74CC(4);
                    arg0->unk16 = 0x46;
                    arg0->unk18 = 0x46;
                    *temp_s6 = 0x4A;
                } else {
                    *temp_s6 = var_a1 == 0 ? 0x21 : 0x24;
                }
                break;
            case 1:
            case 2:
            default:
                arg0->unk24 = func_801E74CC(0xA);
                arg0->unk16 = 0x46;
                arg0->unk18 = 0x46;
                *temp_s6 = 0x4A;
                break;
            }
        }
        break;
    }
    case 0x1F:
        *temp_s6 = 0x46;
        break;
    case 0x20: {
        s32 temp_v0;

        if ((temp_v0 = func_801E7524(func_801EAE98(arg0->unk3C << 4))) >= 2 || temp_v0 < -1) {
            arg0->unk24 = func_801E74CC(0xA);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
            break;
        }
        if (pollCdReadStatus() == 0) {
            *temp_s6 = 2;
        }
        break;
    }
    case 0x21: {
        s32 var_s0;
        u8 *var_s1;

        playSoundEffect(0x10);
        var_s1 = func_801E74CC(5);
        func_801EAE74();
        arg0->unk3F = 0;
        var_s0 = 0x42;
        if (GetGameVersion() == VERSION_SPAIN) {
            var_s0 = 0x38;
        }
        func_801F728C(var_s1, var_s0);
        arg0->unk3D = 1;
        *temp_s6 = 0x22;
        break;
    }
    case 0x22: {
        s32 temp_v0;

        if ((temp_v0 = func_801E7524(func_801EAE98(arg0->unk3C << 4))) >= 2 || temp_v0 < -1) {
            arg0->unk24 = func_801E74CC(0xA);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
            break;
        }
        arg0->unk3F = func_801F6768(temp_fp, 2, arg0->unk3F);
        func_801F6F88(arg0->unk3F);
        if (temp_s2 & PADRdown) {
            sendSpuCommand(2);
            arg0->unk3D = 0;
            if (arg0->unk3F != 0) {
                *temp_s6 = 0x46;
            } else {
                *temp_s6 = 0x23;
            }
        }
        if (temp_s2 & PADRup) {
            sendSpuCommand(3);
            *temp_s6 = 0x46;
        }
        break;
    }
    case 0x23: {
        func_801E7BE8_sp40 spC8;
        u32 sp148;
        s32 temp_v0;

        temp_v0 = readCardCreate(arg0->unk3C << 4, D_8005624C, &spC8, 0x80, 0);
        sp148 = 2;
        if (temp_v0 == 0x80) {
            if (compareBytes(spC8.unk52, "MCX0", 4) != 0) {
                func_8004EC64(arg0->unk3C << 4, D_801EC2D0 / 64, 0);
                sfxUpdate(0, 0, &sp148);
            } else {
                func_801F728C(func_801E74CC(0x1B), 0x42);
                arg0->unk16 = 9;
                arg0->unk18 = 0x46;
                arg0->unk1A = 0x46;
                *temp_s6 = 0x48;
                break;
            }
        }
        if (sp148 == 0) {
            VSync(4);
            *temp_s6 = 2;
        } else {
            arg0->unk24 = func_801E74CC(0x13);
            arg0->unk16 = 0x46;
            arg0->unk18 = 0x46;
            *temp_s6 = 0x4A;
        }
        break;
    }
    case 0x24:
        func_801E7598();
        func_801EAE74();
        arg0->unk32 = 0x1000;
        arg0->unk45 = 8;
        *temp_s6 = 0x25;
        break;
    case 0x25:
        if (pollCdReadStatus() == 0) {
            var_v0 = *temp_s6 = 0x26;
            goto loop_1;
        }
        break;
    case 0x26:
        arg0->unk32 -= 0xAA;
        func_801E760C(arg0);
        if (arg0->unk45 & FUNC_801E7BE8_UNK45_FLAG_1) {
            arg0->unk46 = 1;
        } else {
            arg0->unk46 = 0;
        }
        if (arg0->unk32 <= 0) {
            arg0->unk32 = 0;
            *temp_s6 = 0x27;
        }
        func_801E7938(arg0, 1, arg0->unk46);
        break;
    case 0x27: {
        s32 temp_s0;

        arg0->unk56 = 0;
        arg0->unk46 = func_801F6768(temp_fp, 4, arg0->unk46);
        func_801E7938(arg0, 1, arg0->unk46);
        temp_s0 = func_801E760C(arg0);
        arg0->unk20 = func_801E74F8(D_801EBD4C[arg0->unk46]);
        if (temp_s0 == 1) {
            arg0->unk32 = 0x1000;
            *temp_s6 = 2;
            break;
        }
        if (temp_s2 & PADRup) {
            sendSpuCommand(3);
            *temp_s6 = 0x46;
        }
        if (temp_s2 & PADRdown) {
            if ((arg0->unk45 >> arg0->unk46) & 1) {
                switch (arg0->unk46) {
                case 0:
                    var_v0 = 0x28;
                    goto loop_1;
                case 1:
                    sendSpuCommand(2);
                    var_v0 = 0x2D;
                    goto loop_1;
                case 2:
                    sendSpuCommand(2);
                    var_v0 = 0x2A;
                    goto loop_1;
                case 3:
                    sendSpuCommand(2);
                    var_v0 = 0x36;
                    goto loop_1;
                }
            } else {
                sendSpuCommand(5);
            }
        }
        break;
    }
    case 0x28: {
        func_801E7BE8_D_801D1000 *var_s0;

        var_s0 = PSX_RAM(func_801E7BE8_D_801D1000, 0x801D1000);
        func_801EAE4C();
        if (func_801E79CC(arg0, var_s0) == 0) {
            if (var_s0->unk.unkE != 0) {
                sendSpuCommand(5);
                arg0->unk24 = func_801E74CC(0x15);
                arg0->unk16 = 0x27;
                arg0->unk18 = 2;
                *temp_s6 = 0x4A;
                break;
            }
        } else {
            func_801EAE74();
            arg0->unk24 = func_801E74CC(0xC);
            arg0->unk16 = 0x27;
            arg0->unk18 = 2;
            *temp_s6 = 0x4A;
            break;
        }
        sendSpuCommand(2);
        func_801E7830(&var_s0->unk0);
        if (func_801E7A84(arg0, var_s0) != 0) {
            func_801EAE74();
            arg0->unk24 = func_801E74CC(0xC);
            arg0->unk16 = 0x24;
            arg0->unk18 = 2;
            *temp_s6 = 0x4A;
        } else {
            SetChocoboWorldChanged();
            func_801E78FC();
            *temp_s6 = 0x29;
        }
        break;
    }
    case 0x29:
        func_801EAE74();
        var_v0 = *temp_s6 = 0x27;
        goto loop_1;
    case 0x2A: {
        s32 temp_v0;
        func_801E7BE8_D_801D1000 *var_s0;

        var_s0 = PSX_RAM(func_801E7BE8_D_801D1000, 0x801D1000);
        func_801EAE4C();
        arg0->unk56 = 1;
        if (func_801E79CC(arg0, var_s0) == 0) {
            temp_v0 = 0x16;
            if (var_s0->unk.unkE != 0) {
                temp_v0 = 0x17;
            }
            func_801F728C(func_801E74CC(temp_v0), 0x3E);
            arg0->unk16 = 0x2B;
            arg0->unk18 = 0x27;
            arg0->unk1A = 0x27;
            *temp_s6 = 0x48;
        } else {
            arg0->unk24 = func_801E74CC(0xC);
            arg0->unk16 = 0x27;
            arg0->unk18 = 2;
            *temp_s6 = 0x4A;
        }
        break;
    }
    case 0x2B: {
        s32 temp_s0;

        arg0->unk56 = 0;
        func_801E7830(&PSX_RAM(func_801E7BE8_D_801D1000, 0x801D1000)->unk0);
        temp_s0 = func_801E7550();
        (PSX_RAM(func_801E7BE8_D_801D1000, 0x801D1000))->unk.unk28 = temp_s0;
        if (func_801E7A84(arg0, PSX_RAM(func_801E7BE8_D_801D1000, 0x801D1000)) != 0) {
            func_801EAE74();
            arg0->unk24 = func_801E74CC(0xC);
            arg0->unk16 = 0x24;
            arg0->unk18 = 2;
            *temp_s6 = 0x4A;
        } else {
            SetChocoboWorldChanged();
            func_801E78FC();
            func_801E760C(arg0);
            ((ChocoboWorldData *)getChocoboWorldPtr())->associatedSaveId = temp_s0;
            *temp_s6 = 0x2C;
        }
        break;
    }
    case 0x2C:
        func_801EAE74();
        *temp_s6 = 0x27;
        break;
    case 0x2D: {
        s32 temp_s0;
        func_801E7BE8_D_801D1000 *var_s1;

        func_801E7938(arg0, 1, arg0->unk46);
        var_s1 = PSX_RAM(func_801E7BE8_D_801D1000, 0x801D1000);
        temp_s0 = func_801E79CC(arg0, var_s1);
        arg0->unk24 = func_801E74CC(0xC);
        if (temp_s0 == 0) {
            if (func_801E76C4(arg0, var_s1) == 0) {
                arg0->unk24 = func_801E74CC(0x18);
            } else {
                var_s1->unk.unkE = 3;
                if (func_801E7A84(arg0, var_s1) == 0) {
                    var_s1->unk.unk28 = func_801E7550();
                    var_s1->unk.unkE = 0;
                    SetChocoboWorldChanged();
                    *temp_s6 = 0x2E;
                    break;
                }
            }
        }
        arg0->unk16 = 0x27;
        arg0->unk18 = 2;
        *temp_s6 = 0x4A;
        break;
    }
    case 0x2E: {
        ChocoboWorldData *sp14C;
        u8 *temp_v1;
        u8 *var_s1;
        u8 *var_s2;
        s32 var_s3;
        u8 *var_s5;
        u8 *var_s8;
        s32 var_s0;
        s32 var_s1_2;

        sp14C = (ChocoboWorldData *)getChocoboWorldPtr();
        func_801E7938(arg0, 1, arg0->unk46);
        var_s5 = PSX_RAM(u8, 0x801D3000);
        for (var_s0 = 0; var_s0 < 0xC7; var_s0++) {
            *var_s5 = 0;
            var_s5++;
        }
        var_s3 = 0;
        var_s8 = D_801EC08C;
        var_s5 = PSX_RAM(u8, 0x801D3000);
        for (var_s0 = 0; var_s0 < 4; var_s0++) {
            for (var_s1_2 = 0; var_s1_2 < arg0->unk50[var_s0]; var_s1_2++) {
                temp_v1 = &var_s5[(var_s8 + var_s0)[(func_801EB0B8() % 128) * 4]];
                (*temp_v1)++;
                if (*temp_v1 >= 100) {
                    *temp_v1 = 100;
                }
                var_s3++;
            }
        }
        if (arg0->unk49 != 0) {
            var_s3++;
            var_s5[0x41]++;
        }
        if (var_s3 == 0) {
            VSync(4);
            *temp_s6 = 0x27;
        } else {
            var_s2 = PSX_RAM(u8, 0x801D3000);
            var_s1 = PSX_RAM(u8, 0x801D3100);
            var_s3 = 0;
            for (var_s0 = 0; var_s0 < 0xC7; var_s0++) {
                if (*var_s2 != 0) {
                    if (var_s0 == 0x64) {
                        setFieldFlag(0x7B);
                    }
                    if (var_s0 == 0x41 && !(sp14C->flags & CHOCOBO_WORLD_FLAG_2)) {
                        var_s0 = 0x6E;
                    }
                    *var_s1 = var_s0;
                    var_s1++;
                    var_s3++;
                    *var_s1 = *var_s2;
                    var_s1++;
                }
                var_s2++;
            }
            arg0->unk48 = var_s3;
            *temp_s6 = 0x2F;
        }
        break;
    }
    case 0x2F:
        arg0->unk20 = func_801E74CC(0x12);
        arg0->unk3A = 0;
        arg0->unk34 = 0x1000;
        func_801E760C(arg0);
        *temp_s6 = 0x30;
    case 0x30:
        func_801E7938(arg0, 0, arg0->unk46);
        func_801E760C(arg0);
        arg0->unk34 -= 0xAA;
        if (arg0->unk34 <= 0) {
            arg0->unk34 = 0;
            *temp_s6 = 0x31;
        }
        break;
    case 0x31:
        func_801E760C(arg0);
        func_801E7938(arg0, 0, arg0->unk46);
        *temp_s6 = 0x32;
        break;
    case 0x32:
        func_801E760C(arg0);
        func_801E7938(arg0, 0, arg0->unk46);
        if (temp_s2 & PADRdown) {
            sendSpuCommand(8);
            if ((arg0->unk3A + 1) * 11 >= arg0->unk48) {
                *temp_s6 = 0x34;
            } else {
                arg0->unk3B = arg0->unk3A;
                arg0->unk38 = 0xE67;
                arg0->unk3A++;
                *temp_s6 = 0x33;
            }
        }
        break;
    case 0x33:
        func_801E760C(arg0);
        arg0->unk38 -= 0x199;
        if (arg0->unk38 <= 0) {
            arg0->unk38 = 0;
            *temp_s6 = 0x32;
        }
        if (temp_s2 & PADRdown) {
            arg0->unk38 = 0;
            var_v0 = 0x32;
            goto loop_1;
        }
        func_801E7938(arg0, 0, arg0->unk46);
        break;
    case 0x34: {
        u8 temp_a0;
        u8 temp_a1;
        u8 *var_s0;
        s32 var_s1;

        var_s0 = PSX_RAM(u8, 0x801D3100);
        arg0->unk20 = 0;
        for (var_s1 = 0; var_s1 < arg0->unk48; var_s1++) {
            temp_a0 = *var_s0;
            var_s0++;
            temp_a1 = *var_s0;
            var_s0++;
            addItemToInventory(temp_a0, temp_a1);
        }
        func_801E760C(arg0);
        func_801F6888();
        *temp_s6 = 0x35;
    }
    case 0x35:
        func_801E7938(arg0, 0, arg0->unk46);
        func_801E760C(arg0);
        arg0->unk34 += 0xAA;
        if (arg0->unk34 >= 0x1000) {
            arg0->unk34 = 0x1000;
            *temp_s6 = 0x27;
        }
        break;
    case 0x36:
        arg0->unk4F = 0;
        *temp_s6 = 0x37;
        func_801E7938(arg0, 1, arg0->unk46);
        break;
    case 0x37:
        func_801E7B18(func_801E7B40(D_801EBD3C[arg0->unk4F])->unk17);
        D_801EC2F4 = 1;
        *temp_s6 = 0x38;
    case 0x38:
        func_801E760C(arg0);
        arg0->unk36 -= 0x199;
        if (arg0->unk36 <= 0) {
            arg0->unk36 = 0;
            arg0->unk4B = D_801EBD3C[arg0->unk4F];
            *temp_s6 = 0x39;
        }
        func_801E7938(arg0, 1, arg0->unk46);
        break;
    case 0x39:
        if (pollCdReadStatus() == 0) {
            *temp_s6 = 0x3A;
        }
        break;
    case 0x3A:
        loadTimImage(PSX_RAM(u8, 0x801D3000));
        arg0->unk41 = 1;
        arg0->unk20 = func_801E74CC(0x25);
        *temp_s6 = 0x3B;
        break;
    case 0x3B:
        func_801E760C(arg0);
        arg0->unk2E += 0x199;
        if (arg0->unk2E >= 0x1000) {
            arg0->unk2E = 0x1000;
            *temp_s6 = 0x3C;
        }
        break;
    case 0x3C:
        *temp_s6 = 0x3D;
    case 0x3D: {
        s32 temp_s0;

        temp_s0 = arg0->unk4F;
        arg0->unk4F = func_801F6800(temp_fp, arg0->unk4E, temp_s0);
        func_801E760C(arg0);
        if (arg0->unk4F != temp_s0) {
            *temp_s6 = 0x3E;
        }
        if (temp_s2 & PADRup) {
            sendSpuCommand(3);
            *temp_s6 = 0x41;
        }
        break;
    }
    case 0x3E:
        func_801E7B18(func_801E7B40(D_801EBD3C[arg0->unk4F])->unk17);
        *temp_s6 = 0x3F;
        break;
    case 0x3F:
        func_801E760C(arg0);
        arg0->unk2E -= 0x199;
        if (arg0->unk2E <= 0) {
            arg0->unk2E = 0;
            arg0->unk4B = D_801EBD3C[arg0->unk4F];
            *temp_s6 = 0x40;
        }
        break;
    case 0x40:
        func_801E760C(arg0);
        if (pollCdReadStatus() == 0) {
            *temp_s6 = 0x3A;
        }
        break;
    case 0x41:
        loadSubOverlay(9, 0x801D5000);
        *temp_s6 = 0x42;
    case 0x42:
        func_801E760C(arg0);
        arg0->unk2E -= 0x199;
        if (arg0->unk2E <= 0) {
            arg0->unk2E = 0;
            *temp_s6 = 0x43;
        }
        break;
    case 0x43:
        func_801E760C(arg0);
        arg0->unk41 = 0;
        *temp_s6 = 0x44;
        break;
    case 0x44:
        func_801E760C(arg0);
        if (pollCdReadStatus() == 0) {
            loadTimImage(PSX_RAM(u8, 0x801D5000));
            D_801EC2F4 = 0;
            arg0->unk20 = func_801E74F8(D_801EBD3C[arg0->unk4F]);
            if (arg0->unk45 == 8) {
                arg0->unk32 = 0x1000;
                arg0->unk36 = 0x1000;
                arg0->unk4A = 1;
                *temp_s6 = 2;
            } else {
                *temp_s6 = 0x45;
            }
        }
        break;
    case 0x45:
        func_801E760C(arg0);
        arg0->unk36 += 0x199;
        if (arg0->unk36 >= 0x1000) {
            arg0->unk36 = 0x1000;
            *temp_s6 = 0x27;
        }
        func_801E7938(arg0, 1, arg0->unk46);
        break;
    case 0x46:
        arg0->unk3D = 0;
        sndSeqPlayPan7bit(D_801EC2F8, 0, 0x10, 0);
        func_801EAE4C();
        if (D_801EC2F4 != 0) {
            loadOverlayWithTimCallback(9, 0x801D5000);
            D_801EC2F4 = 0;
        }
        *temp_s6 = 0x47;
        if (arg0->unk36 != 0) {
            func_801E7938(arg0, 1, arg0->unk46);
        }
        break;
    case 0x47:
        arg0->unk2C -= 0x100;
        if (arg0->unk2C <= 0) {
            arg0->unk2C = 0;
            sndCmd21(D_801EC2F8);
            dispatchDrawCallback();
            func_801F18FC(arg0->task);
            func_801F0BB0();
        }
        if (arg0->unk36 != 0) {
            func_801E7938(arg0, 1, arg0->unk46);
        }
        break;
    case 0x48:
        arg0->unk3F = 1;
        arg0->unk3D = 1;
        func_801EAE74();
        *temp_s6 = 0x49;
        break;
    case 0x49: {
        s32 temp_v0;

        if ((temp_v0 = func_801E7524(func_801EAE98(arg0->unk3C << 4))) >= 2 || temp_v0 < -1) {
            arg0->unk3D = 0;
            *temp_s6 = arg0->unk1A;
            break;
        }
        arg0->unk3F = func_801F6768(temp_fp, 2, arg0->unk3F);
        if (temp_s2 & PADRup) {
            sendSpuCommand(3);
            arg0->unk3D = 0;
            *temp_s6 = arg0->unk18;
        } else if (temp_s2 & PADRdown) {
            sendSpuCommand(2);
            arg0->unk3D = 0;
            if (arg0->unk3F != 0) {
                *temp_s6 = arg0->unk18;
            } else {
                *temp_s6 = arg0->unk16;
            }
        } else {
            func_801F6F88(arg0->unk3F);
        }
        break;
    }
    case 0x4A:
        arg0->unk3D = 0;
        arg0->unk30 = 0x258;
        func_801EAE74();
        arg0->unk47 = 0;
        *temp_s6 = 0x4B;
        break;
    case 0x4B: {
        s32 temp_v0;

        temp_v0 = func_801E760C(arg0);
        if (temp_v0 != -1) {
            if (temp_v0 == 1) {
                arg0->unk47 = 1;
            }
            if (temp_v0 == 3) {
                arg0->unk47 = 1;
            }
        }
        arg0->unk30--;
        if (temp_s2 & (PADRup | PADRdown)) {
            func_801F7BEC(temp_s2);
            arg0->unk30 = 0;
        }
        if (arg0->unk30 <= 0) {
            arg0->unk30 = 0;
            if (arg0->unk47 != 0) {
                arg0->unk32 = 0x1000;
                arg0->unk34 = 0x1000;
                *temp_s6 = arg0->unk18;
            } else {
                *temp_s6 = arg0->unk16;
            }
        }
        break;
    }
    }
    func_801F0948(arg0->unk2C * arg0->unk36 / 4096);
}

void *func_801E9804(func_801E7BE8_arg0 *ctx, void *ot, void *prim) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    u8 *text = func_801E74CC(ctx->unk3C + 0x2B);
    s32 x = (114 - getFirstLineWidth(text)) / 2 + 24;

    // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
    prim = (void *)func_801F0FEC(ot, prim, x, 13, text, DIALOG_COLOR_WHITE);
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    *(s32 *)&cfg->windowBackgroundRect.x = 6 << 16 | 24;
    *(s32 *)&cfg->windowBackgroundRect.w = 22 << 16 | 114;
    return DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

void *func_801E98C8(SaveMenuCtx *ctx, void *ot, void *prim) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    u8 *text = GetSaveMenuLabel(SAVE_TEXT_CHOCOBO_WORLD);
    s32 x = (130 - getFirstLineWidth(text)) / 2 + 138;

    // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
    prim = (void *)func_801F0FEC(ot, prim, x, 13, text, DIALOG_COLOR_WHITE);
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    *(s32 *)&cfg->windowBackgroundRect.x = 6 << 16 | 138;
    *(s32 *)&cfg->windowBackgroundRect.w = 22 << 16 | 130;
    return DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

void *func_801E9988(SaveMenuCtx *ctx, void *ot, void *prim) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    if (ctx->helpMsg != NULL) {
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
        prim = (void *)func_801F0FEC(ot, prim, 40, 38, ctx->helpMsg, DIALOG_COLOR_WHITE);
    }
    cfg->iconType = ICON_HELP;
    cfg->iconSubType = 0;
    // The rectangle X/Y and width/height pairs go in with one word store each, which the match needs.
    *(s32 *)&cfg->windowBackgroundRect.x = 29 << 16 | 30;
    *(s32 *)&cfg->windowBackgroundRect.w = 26 << 16 | 324;
    return DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/**
 * @brief Render a centered text string in the save menu.
 *
 * If the string pointer a2 is non-null, computes the pixel width
 * via measureMessage and func_801F7394, centers it within 0xD8 pixels,
 * and renders via func_801F4274.
 *
 * @param a0 First render parameter (passed through).
 * @param a1 Second render parameter / default return value.
 * @param a2 String pointer (null to skip rendering).
 * @return Render result from func_801F4274, or a1 if a2 is null.
 */
s32 func_801E9A30(s32 a0, s32 a1, u8 *a2) {
    s32 s0 = a1;
    if (a2 != NULL) {
        s32 v0 = measureMessage(a2);
        v0 = func_801F7394((u32)v0 >> 16);
        s0 = func_801F4274(a0, s0, a2, 0xC0, (u32)(0xD8 - v0) >> 1, 0x1000);
    }
    return s0;
}

/**
 * @brief Look up sprite data address from table at 0x801CE800.
 *
 * Reads halfword offset at index a0 from the table, adds to base.
 *
 * @param a0 Sprite index.
 * @return Base address + halfword offset from table entry.
 */
u8 *func_801E9AB4(s32 a0) {
    Mngrp_string *table = PSX_RAM(Mngrp_string, 0x801CE800);
    return (u8 *)table + table->offsets[a0]; // the offsets count from the start of the table
}

/** @brief Return base address of save sprite data (0x801CD000). */
SpriteTable *func_801E9AD0(void) {
    return PSX_RAM(SpriteTable, MENU_IMAGE_ADDR);
}

void *func_801E9ADC(void *arg0, TSPRT *arg1, MenuDisplayConfig *arg2, u32 arg3, MagazinePageEntry *arg4) {
    MagazinePageOverlay *overlay;
    s32 i;
    s32 x;
    s32 y;

    overlay = arg4->pictureOverlays;
    for (i = 0; i < MAGAZINE_PAGE_OVERLAY_COUNT; i++, overlay++) {
        if (overlay->id != INVALID_ID) {
            x = arg2->windowBackgroundRect.x + overlay->x;
            y = arg2->windowBackgroundRect.y + overlay->y;
            arg1 = DrawSpriteFromTable(arg0, arg1, func_801E9AD0(), overlay->id, x, y, arg3);
        }
    }
    return arg1;
}

void *func_801E9BC4(void *ot, void *prim, MenuDisplayConfig *cfg, u32 color, MagazinePageEntry *magPage) {
    MagazinePageOverlay *overlay;
    s32 i;
    s32 x;
    s32 y;
    u32 pkt; // getDisplayListHead and storeGpuPacket pass packet pointers as 32-bit integers

    overlay = magPage->textOverlays;
    for (i = 0; i < MAGAZINE_PAGE_OVERLAY_COUNT; i++, overlay++) {
        if (overlay->id != INVALID_ID) {
            x = cfg->windowBackgroundRect.x + overlay->x;
            y = cfg->windowBackgroundRect.y + overlay->y;
            if ((i & 1) == 0) {
                pkt = getDisplayListHead();
                storeGpuPacket((u32)prim);
            }
            drawMessageText(ot, x, y, func_801E9AB4(overlay->id));
            if ((i & 1) == 0) {
                prim = (void *)getDisplayListHead();
                storeGpuPacket(pkt);
            }
        }
    }
    return prim;
}

void *func_801E9CD4(void *ot, void *prim, MenuDisplayConfig *cfg, u32 color, MagazinePageEntry *magPage) {
    prim = func_801E9BC4(ot, prim, cfg, color, magPage);
    prim = func_801E9ADC(ot, prim, cfg, color, magPage);
    g_menuDisplayCfg.iconType = 0;
    g_menuDisplayCfg.iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect = cfg->windowBackgroundRect;
    return DrawMenuWindow(ot, prim, 0x1000, color);
}

/**
 * @brief Copy rectangle parameters with offset and dispatch rendering.
 *
 * Copies 4 halfwords from the 5th arg pointer into g_menuDisplayCfg,
 * adding a2 to the X coordinate and a3 to the Y coordinate.
 * Then calls func_801E9CD4 with the modified display config.
 *
 * @param a0 First render parameter (passed through).
 * @param a1 Second render parameter (passed through).
 * @param a2 X offset added to source X coordinate.
 * @param a3 Y offset added to source Y coordinate.
 * @param src Pointer to source rectangle (4 halfwords: x, y, w, h).
 */
void *func_801E9D84(void *a0, void *a1, s32 a2, s32 a3, MagazinePageEntry *src) {
    g_menuDisplayCfg.windowBackgroundRect.x = src->windowX + a2;
    g_menuDisplayCfg.windowBackgroundRect.y = src->windowY + a3;
    g_menuDisplayCfg.windowBackgroundRect.w = src->windowWidth;
    g_menuDisplayCfg.windowBackgroundRect.h = src->windowHeight;
    return func_801E9CD4(a0, a1, &g_menuDisplayCfg, g_menuTint[MENU_TINT_NORMAL], src);
}

static void *func_801E9DE8(void *arg0, void *arg1, s32 arg2, s32 arg3, u32 arg4) {
    MenuDisplayConfig *cfg;
    u32 x;
    u32 width;
    u8 *text;
    u32 size;

    if (arg4 == 0) {
        return arg1;
    }
    arg1 = func_801EF8D8(arg0, arg1);
    text = func_801E74CC(FUNC_801E9DE8_TEXT_ID);
    size = measureMessage(text);
    width = size & 0xFFFF;
    // The text height reuses size because a separate local for it breaks the match.
    size >>= 16;
    size = ((size + FUNC_801E9DE8_HEIGHT_ROUNDING) >> FUNC_801E9DE8_HEIGHT_SHIFT) * FUNC_801E9DE8_LINE_HEIGHT;
    x = (FUNC_801E9DE8_SCREEN_WIDTH - width) / 2;
    // func_801F0FEC returns the display list pointer as u32, and giving it a pointer return type breaks the match of func_801F3ABC in menumain.
    arg1 = (void *)func_801F0FEC(arg0, arg1, x, arg3 + FUNC_801E9DE8_TEXT_Y_OFFSET, text, DIALOG_COLOR_WHITE);
    x -= FUNC_801E9DE8_BOX_MARGIN;
    cfg = &g_menuDisplayCfg;
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = x;
    cfg->windowBackgroundRect.y = arg3;
    cfg->windowBackgroundRect.w = width + FUNC_801E9DE8_BOX_PADDING_W;
    cfg->windowBackgroundRect.h = size + FUNC_801E9DE8_BOX_PADDING_H;
    return DrawMenuWindow(arg0, arg1, arg4, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E9F10(void *arg0, void *arg1, s32 arg2, s32 arg3, u32 arg4) {
    MenuDisplayConfig *cfg;
    s32 i;
    s32 color;
    s32 x;
    s32 y;

    cfg = &g_menuDisplayCfg;
    x = arg2 + 13;
    y = arg3 + 9;
    for (i = 0; i < 4; i++) {
        if ((arg4 & (1 << i)) != 0) {
            color = DIALOG_COLOR_WHITE;
        } else {
            color = DIALOG_COLOR_GRAY;
        }
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer return type breaks the match of func_801F3ABC in menumain
        arg1 = (void *)func_801F0FEC(arg0, arg1, x, y, func_801E74CC(D_801EBD4C[i]), color);
        y += 15;
    }
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.y = arg3;
    ((func_801E9F10_wh *)&cfg->windowBackgroundRect.w)->word = 78 << 16 | 96;
    // Assigning DrawMenuWindow's result back to arg1 keeps the display list pointer in $s1; returning it directly moves it to $s4 and shifts the other saved registers.
    return arg1 = DrawMenuWindow(arg0, arg1, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

INCLUDE_ASM("asm/ovl/menusav/nonmatchings/menusav", func_801EA034); /* 0x14C */

static void *func_801EA180(SaveMenuCtx *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    void *prim;

    cfg->iconType = ICON_ITEM;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    // Width and height are written as one 32-bit store; separate s16 stores don't match.
    *(s32 *)&cfg->windowBackgroundRect.w = FUNC_801EA180_BOX_HEIGHT << 16 | FUNC_801EA180_BOX_WIDTH;
    cfg->columnCount = FUNC_801EA180_COLUMN_COUNT;
    cfg->pageStart = arg0->unk3A;
    cfg->pageEnd = arg0->unk3B;
    cfg->scrollOffset = arg0->slotLabelWidth;
    // dataPtr is an s32 shared with menus that store a bit mask in it, so a pointer is held as an integer.
    // The original builds the address with lui/ori, which a symbol does not match.
    cfg->dataPtr = (s32)PSX_RAM(u8, 0x801D3100);
    cfg->unk1E[0] = arg0->layout;

    prim = func_801F5EFC(arg1, arg2, arg3 + 28, arg4, g_menuTint[MENU_TINT_NORMAL], arg0->unk3A);
    if (arg0->layout >= FUNC_801EA180_UNK_12) {
        // func_801F5F60 takes and returns the OT and packet cursor as s32, as do most of its callers.
        prim = (void *)func_801F5F60((s32)arg1, (s32)prim, g_menuTint[MENU_TINT_NORMAL], 2);
    }
    return func_801EFBB4(arg1, prim, func_801EA034);
}

u32 func_801EA278(void *arg0, void *arg1, s32 arg2, s32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    u8 buf[9];
    u8 text[32];
    u8 *p;
    void *prim;

    func_801EB1AC(arg5, buf, g_numberFormat.digits[0]);
    // The copy has to sit here for the parameter to get the register the match needs.
    prim = arg1;
    buf[8] = 0;
    if (arg5 >= 0x10) {
        p = &buf[6];
    } else {
        p = &buf[7];
    }
    copyString(text, p);
    btlStrcat2(text, func_801F6AFC(0x10));
    func_801EB1AC(arg6, buf, g_numberFormat.digits[0]);
    buf[8] = 0;
    if (arg6 >= 0x10) {
        p = &buf[6];
    } else {
        p = &buf[7];
    }
    btlStrcat2(text, p);
    return func_801F0FEC(arg0, prim, arg2, arg3, text, arg4);
}

u32 func_801EA37C(void *arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, u32 arg5) {
    u8 buf[16];
    u8 *p;

    intToDecStringShort(arg5, buf, g_numberFormat.digits[0]);
    replaceLeadingZeros(buf, FUNC_801EA37C_BLANKABLE_DIGITS, g_numberFormat.digits[0], g_numberFormat.unk12);
    p = buf;
    if (buf[0] == g_numberFormat.unk12) {
        while (*p == buf[0]) {
            p++;
        }
    }
    // func_801F0FEC returns the display list pointer as u32, and the match needs the result written back into arg1.
    arg1 = func_801F0FEC(arg0, (void *)arg1, arg2, arg3, p, arg4);
    return arg1;
}

u32 func_801EA444(void *arg0, void *arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6) {
    u8 buf[9];

    func_801EB1AC(arg5, buf, g_numberFormat.digits[0]);
    buf[8] = 0;
    return func_801F0FEC(arg0, arg1, arg2, arg3, &buf[8 - arg6], arg4);
}

INCLUDE_ASM("asm/ovl/menusav/nonmatchings/menusav", func_801EA4E0); /* 0x160 */

INCLUDE_ASM("asm/ovl/menusav/nonmatchings/menusav", func_801EA640); /* 0x2C4 */

static void *func_801EA904(SaveMenuCtx *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    arg2 = func_801EA640(arg0, arg1, arg2, arg3, arg4);
    arg2 = func_801EA4E0(arg0, arg1, arg2, arg3, arg4);
    g_menuDisplayCfg.iconType = ICON_STATUS;
    g_menuDisplayCfg.iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = arg3;
    g_menuDisplayCfg.windowBackgroundRect.y = arg4;
    // Width and height are written as one 32-bit store; separate s16 stores don't match.
    *(s32 *)&g_menuDisplayCfg.windowBackgroundRect.w = 78 << 16 | 236;
    return DrawMenuWindow(arg1, arg2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

INCLUDE_ASM("asm/ovl/menusav/nonmatchings/menusav", func_801EA9AC); /* 0x37C */

INCLUDE_ASM("asm/ovl/menusav/nonmatchings/menusav", func_801EAD28); /* 0x124 */

/** @brief Call sfxInit with all arguments set to zero. */
static void func_801EAE4C(void) {
    sfxInit(0, 0, 0);
}

/**
 * @brief Call func_801EAE4C then clear D_801EC301.
 */
/**
 * @brief Call func_801EAE4C then clear D_801EC301.
 */
static void func_801EAE74(void) {
    func_801EAE4C();
    D_801EC301 = 0;
}

s32 func_801EAE98(s32 port) {
    s32 pocketStation = 0;
    s32 status = -1;
    s32 result;

    switch (D_801EC301) {
    case 0:
        if (func_80050848(port) != 0) {
            D_801EC301 = 1;
            D_801EC300 = port;
        }
        break;
    case 1:
        switch (sfxUpdate(1, 0, &result)) {
        case 0:
            break;
        case -1:
            D_801EC301 = 0;
            break;
        case 1:
            switch (result) {
            case 0:
                pocketStation = 0x10;
                status = readCardStatusDiscard(D_801EC300) != 0;
                break;
            case 1:
                status = 3;
                markCardBusy(D_801EC300);
                break;
            case 2:
                status = readCardStatusDiscard(D_801EC300) != 0;
                break;
            case 3:
                status = 1;
                markCardBusy(D_801EC300);
                pocketStation = 0x10;
                break;
            default:
                status = -1;
                break;
            }
            break;
        }
        break;
    }
    return status | pocketStation;
}

/**
 * @brief Conditionally read card data and extract value.
 * @param a0 Enable flag (non-zero to proceed)
 * @param a1 First parameter for func_800502C8
 * @param a2 Second parameter for func_800502C8
 * @param a3 Third parameter for func_800502C8
 * @return Extracted card data value, or 0 if disabled or read fails
 */
s32 func_801EB00C(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 result = 0;
    if (a0 != 0) {
        if (func_800502C8(a1, a2, a3) != 0) {
            sfxUpdate(0, 0, &result);
        }
    }
    return result;
}

/**
 * @brief Conditionally check card status and extract value.
 * @param a0 Enable flag (non-zero to proceed)
 * @param a1 Parameter for func_800503F8
 * @return Extracted card status value, or 0 if disabled or check fails
 */
s32 func_801EB054(s32 a0, s32 a1) {
    s32 result = 0;
    if (a0 != 0) {
        if (func_800503F8(a1) != 0) {
            sfxUpdate(0, 0, &result);
        }
    }
    return result;
}

/**
 * @brief Convert a BCD-encoded byte to binary.
 *
 * Extracts high nibble, multiplies by 10, adds low nibble.
 *
 * @param a0 BCD-encoded byte value.
 * @return Binary value (0-99).
 */
s32 func_801EB094(s32 a0) {
    s32 hi = (u32)(a0 & 0xFF) >> 4;
    return (hi * 10 + (a0 & 0xF)) & 0xFF;
}

/**
 * @brief Get low byte of save data value via signed modulo.
 * @return Low byte (0-255) of the value returned by func_801F6A5C
 */
s32 func_801EB0B8(void) {
    return (u8)(func_801F6A5C() % 256);
}

static const u32 D_801EBCF8[] = {
    1000000000, 100000000, 10000000, 1000000, 100000, 10000, 1000, 100, 10, 1, 0,
};

/**
 * @brief Convert a value to variable-radix digit string using D_801EBCF8 table.
 *
 * For each entry in the radix table, repeatedly subtracts the divisor from
 * a0 to extract a digit, adds the character offset a2, and stores the
 * result into output buffer a1. Null-terminates the output.
 *
 * @param a0 Value to convert.
 * @param a1 Output character buffer.
 * @param a2 Character offset added to each digit.
 */
/**
 * @brief Convert a value to variable-radix digit string using D_801EBCF8 table.
 *
 * For each entry in the radix table, repeatedly subtracts the divisor from
 * a0 to extract a digit, adds the character offset a2, and stores the
 * result into output buffer a1. Null-terminates the output.
 *
 * @param a0 Value to convert.
 * @param a1 Output character buffer.
 * @param a2 Character offset added to each digit.
 */
/**
 * @brief Convert a value to variable-radix digit string using D_801EBCF8 table.
 *
 * For each entry in the radix table, repeatedly subtracts the divisor from
 * a0 to extract a digit, adds the character offset a2, and stores the
 * result into output buffer a1. Null-terminates the output.
 *
 * @param a0 Value to convert.
 * @param a1 Output character buffer.
 * @param a2 Character offset added to each digit.
 */
void func_801EB0F4(u32 value, u8 *out, s32 offset) {
    const u32 *t;
    u32 d;
    s32 digit;

    t = D_801EBCF8;
    while (*t != 0) {
        digit = 0;
        d = *t++;
        while (value >= d) {
            value -= d;
            digit++;
        }
        digit += offset;
        *out = digit;
        out++;
    }
    *out = 0;
}

/**
 * @brief Convert a value to variable-radix digit string using D_801EBD14 table.
 *
 * Same algorithm as func_801EB0F4 but uses the D_801EBD14 radix table.
 *
 * @param a0 Value to convert.
 * @param a1 Output character buffer.
 * @param a2 Character offset added to each digit.
 */
void func_801EB150(u32 value, u8 *out, s32 offset) {
    const u32 *t;
    u32 d;
    s32 digit;

    t = &D_801EBCF8[7];
    while (*t != 0) {
        digit = 0;
        d = *t++;
        while (value >= d) {
            value -= d;
            digit++;
        }
        digit += offset;
        *out = digit;
        out++;
    }
    *out = 0;
}

/**
 * @brief Convert a 32-bit value to 8 hex digit characters.
 *
 * Extracts nibbles from a0 (LSB first) and writes them as characters
 * (with offset a2) into buffer a1, right-to-left. Null-terminates.
 *
 * @param a0 Value to convert.
 * @param a1 Output buffer pointer (writes 9 bytes: 8 chars + null).
 * @param a2 Character offset added to each nibble value.
 */
static void func_801EB1AC(s32 a0, u8 *a1, s32 a2) {
    s32 i;
    a1 += 8;
    *a1 = 0;
    i = 7;
    do {
        a1--;
        *a1 = (a0 & 0xF) + a2;
        i--;
        a0 = (u32)a0 >> 4;
    } while (i >= 0);
}

/**
 * @brief Accumulate 3 nibbles into a 12-bit value from func_801EB150 output.
 *
 * Calls func_801EB150 to fill a 3-byte buffer, then combines the bytes as:
 * result = (byte0 << 8) | (byte1 << 4) | byte2.
 *
 * @param a0 Parameter passed to func_801EB150
 * @return 12-bit accumulated value
 *
 */
static s32 func_801EB1DC(s32 arg0) {
    u8 buf[8];
    s32 result;
    s32 i;
    u8 *ptr;

    func_801EB150(arg0, buf, 0);
    ptr = buf;
    result = 0;
    i = 2;
    do {
        result = result << 4;
        result = result + *ptr;
        ptr++;
        i--;
    } while (i >= 0);
    return result;
}

/**
 * @brief Convert BCD value, add offset, clamp to 99, and encode.
 *
 * Converts a0 from BCD (upper nibble * 10 + lower nibble), adds a1,
 * clamps to maximum 99 (0x63), then encodes via func_801EB1DC.
 *
 * @param a0 BCD-encoded input value
 * @param a1 Offset to add
 * @return Encoded result masked to byte
 */
s32 func_801EB224(u8 arg0, s32 arg1) {
    s32 var_a0;

    var_a0 = (arg0 >> 4) * 10 + (arg0 & 0xF);
    var_a0 += arg1;
    if (var_a0 >= 100) {
        var_a0 = 99;
    }
    return func_801EB1DC(var_a0) & 0xFF;
}

/**
 * @brief Convert BCD value, subtract offset, clamp to 0, and encode.
 *
 * Converts a0 from BCD (upper nibble * 10 + lower nibble), subtracts a1,
 * clamps to minimum 0, then encodes via func_801EB1DC.
 *
 * @param a0 BCD-encoded input value
 * @param a1 Offset to subtract
 * @return Encoded result masked to byte
 */
static s32 func_801EB270(u8 arg0, s32 arg1) {
    s32 var_a0;

    var_a0 = (arg0 >> 4) * 10 + (arg0 & 0xF);
    var_a0 -= arg1;
    if (var_a0 < 0) {
        var_a0 = 0;
    }
    return func_801EB1DC(var_a0) & 0xFF;
}

/**
 * @brief Convert BCD-encoded byte to decimal, or return 100 if zero.
 *
 * If a0 is zero, returns 100 (0x64). Otherwise extracts high nibble,
 * multiplies by 10, adds low nibble for BCD-to-binary conversion.
 *
 * @param a0 BCD-encoded value.
 * @return Decimal value, or 100 if input is zero.
 */
/**
 * @brief Convert BCD-encoded byte to decimal, or return 100 if zero.
 *
 * If a0 is zero, returns 100 (0x64). Otherwise extracts high nibble,
 * multiplies by 10, adds low nibble for BCD-to-binary conversion.
 *
 * @param a0 BCD-encoded value.
 * @return Decimal value, or 100 if input is zero.
 */
s32 func_801EB2B8(s32 arg0) {
    s32 decimal;

    if (arg0 == 0) {
        decimal = 100;
    } else {
        decimal = (arg0 >> 4) * 10 + (arg0 & 0xF);
    }
    return decimal;
}

/**
 * @brief Convert save checksum to packed color value.
 *
 * Calls func_801E74BC to get checksum, masks to 24 bits, converts
 * via func_801EB0F4 to RGB bytes, then packs as (R << 8) + (G << 4) + B.
 *
 * @return Packed 12-bit color value.
 *
 */
s32 func_801EB2E4(void) {
    u8 buf[16];
    s32 v0;

    v0 = func_801E74BC();
    func_801EB0F4(v0 & 0xFFFFFF, buf, 0);
    return (buf[7] << 8) + (buf[8] << 4) + buf[9];
}

static s32 func_801EB334(s32 a0) {
    u8 buf[16];
    u8 *p; // reading buf through a pointer is needed for the match
    s32 hundreds;
    s32 tens;
    s32 ones;
    s32 number;
    s32 res;

    p = buf;
    func_801EB1AC(a0, p, 0);
    tens = p[6];
    ones = p[7];
    hundreds = p[5];
    number = ones + tens * 10 + hundreds * 100;
    res = 6;
    if (ones == 7) {
        res = 5;
        if (tens == ones) {
            res = 4;
        }
    }
    if (ones + tens == 0) {
        res = 3;
    }
    if (ones == tens && hundreds == tens) {
        res = 2;
    }
    if (number == 0) {
        res = 1;
    }
    if (number == 777) {
        res = 1;
    }
    if (number == 8) {
        res = 1;
    }
    if (number == 211) {
        res = 0;
    }
    return res;
}

/**
 * @brief Look up save icon display value from table.
 *
 * Converts a0 to BCD via func_801EB2B8 (masked to byte), shifts right by 2
 * and adds 6, then adds the halfword from D_801EBD24[a1] to compute
 * the final value passed to func_801EB1DC.
 *
 * @param a0 Input value (masked to byte)
 * @param a1 Table index into D_801EBD24
 * @return Result of func_801EB1DC
 */
s32 func_801EB408(s32 a0, s32 a1) {
    s32 v0;
    s32 a0_new;

    v0 = func_801EB2B8(a0 & 0xFF);
    a0_new = D_801EBD24[a1];
    v0 = (v0 >> 2) + 6;
    return func_801EB1DC(a0_new + v0);
}

// arg0 and the result are packed BCD, one decimal digit per nibble.
static s32 func_801EB458(u8 arg0) {
    s32 value;
    s32 result;
    u32 rand_val;
    s32 i;
    s32 clamped;
    s32 temp;
    s32 base;
    s32 digit;

    value = (arg0 >> 4) * 10 + (arg0 & 0xF);
    result = 0;
    rand_val = func_801EB0B8() & 0xFF;
    if (rand_val >= FUNC_801EB458_SPLIT_THRESHOLD) {
        for (i = 0; i < FUNC_801EB458_DIGITS; i++) {
            clamped = value;
            if (value >= BCD_DIGIT_MAX) {
                clamped = BCD_DIGIT_MAX;
            }
            result <<= 4;
            temp = ((clamped + 1) * (func_801EB0B8() & 0xFF)) >> 8;
            value -= temp;
            result += temp;
        }
    } else {
        rand_val = func_801EB0B8() & 0xFF;
        value = value * ((rand_val >> 1) + FUNC_801EB458_SCALE_BASE);
        value >>= 8;
        base = value >> 2;
        value &= 3;
        for (i = 0; i < FUNC_801EB458_DIGITS; i++) {
            result <<= 4;
            digit = base;
            if (value > 0) {
                value -= 1;
                digit += 1;
            }
            if (digit > BCD_DIGIT_MAX) {
                digit = BCD_DIGIT_MAX;
            }
            result += digit;
        }
    }
    if (result == 0) {
        result = 1;
    }
    return result;
}

/**
 * @brief Find a unique coordinate pair by repeated random sampling.
 *
 * Extracts target x from a0>>10 and target y from a1>>10. Repeatedly
 * calls func_801EB0B8 to get random values, converting to coordinates
 * via (val * 9) >> 7. Loops until the generated coordinates differ
 * from the targets.
 *
 * @param a0 Target x coordinate (encoded in bits 10+).
 * @param a1 Target y coordinate (encoded in bits 10+).
 * @return Combined coordinate: x | (y << 8).
 */
s32 func_801EB578(s32 a0, s32 a1) {
    s32 targetX = a0 >> 10;
    s32 targetY = a1 >> 10;
    s32 x, y;

    do {
        x = (u32)((func_801EB0B8() & 0xFF) * 9) >> 7;
        y = (u32)((func_801EB0B8() & 0xFF) * 9) >> 7;
    } while (x == targetX && y == targetY);

    return x | (y << 8);
}

/**
 * @brief Search a byte-pair table for a matching entry.
 *
 * Iterates through @p count consecutive byte pairs in @p table.
 * Returns 0 if a pair matching (@p key1, @p key2) is found,
 * or 1 if no match exists.
 *
 * @param key1 First byte to match.
 * @param key2 Second byte to match.
 * @param count Number of pairs to search.
 * @param table Pointer to byte pair array.
 * @return 0 if match found, 1 otherwise.
 */
s32 func_801EB5F0(s32 key1, s32 key2, s32 count, u8 *table) {
    s32 i;

    for (i = 0; i < count; i++) {
        u8 first = *table++;
        u8 second = *table++;

        if (key1 == first && key2 == second)
            return 0;
    }

    return 1;
}

INCLUDE_ASM("asm/ovl/menusav/nonmatchings/menusav", func_801EB630); /* 0x84 */

static void func_801EB6B4(void) {
    ChocoboWorldData *chocobo = getChocoboWorldPtr();
    s32 unk10 = chocobo->unk10;
    s32 unk12 = chocobo->unk12;
    s32 i;

    for (i = 0; i < 8; i++) {
        u32 value;
        s32 high;

        do {
            value = func_801EB578(unk10, unk12);
            high = value >> 8;
            value &= 0xFF;
        } while (func_801EB5F0(value, high, i, &chocobo->unk18[0]) == 0);

        chocobo->unk18[i * 2] = value;
        chocobo->unk18[i * 2 + 1] = high;
    }
}

void func_801EB768(void) {
    ChocoboWorldData *chocobo = getChocoboWorldPtr();
    s32 unk10 = chocobo->unk10;
    s32 unk12 = chocobo->unk12;
    s32 targetX = unk10 >> 10;
    s32 targetY = unk12 >> 10;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (targetX == chocobo->unk18[i * 2] && targetY == chocobo->unk18[i * 2 + 1]) {
            u32 value;
            s32 high;

            do {
                value = func_801EB578(unk10, unk12);
                high = value >> 8;
                value &= 0xFF;
            } while (func_801EB5F0(value, high, i, &chocobo->unk18[0]) == 0);

            chocobo->unk18[i * 2] = value;
            chocobo->unk18[i * 2 + 1] = high;
        }
    }
}

/**
 * @brief Update save data byte at offset 3 based on bytes at offsets 1 and 6.
 *
 * Gets save data pointer via getChocoboWorldPtr, refreshes via func_801EB6B4,
 * then computes a new value from bytes at offsets 1 and 6 using func_801EB408.
 */
void func_801EB850(void) {
    u8 *s0 = (u8 *)getChocoboWorldPtr();
    func_801EB6B4();
    s0[3] = func_801EB408(s0[1], s0[6]);
}

/**
 * @brief Compute and store save data timing values.
 *
 * Gets save data pointer, computes values from func_801EB408 and
 * func_801EB0B8, transforms with multiply-shift (val * 9 >> 7),
 * and stores at offsets 0x03, 0x10, 0x12, 0x32 in the save data.
 * Finally calls func_801EB850 to update checksum.
 */
static void func_801EB890(void) {
    ChocoboWorldData *chocobo = getChocoboWorldPtr();

    chocobo->maxHp = func_801EB408(chocobo->level, chocobo->rank);
    // The split assignments are needed for the match: the fields are stored and reloaded around the calls.
    chocobo->unk10 = (func_801EB0B8() & 0xFF) * FUNC_801EB890_MUL >> FUNC_801EB890_SHIFT;
    chocobo->unk12 = (func_801EB0B8() & 0xFF) * FUNC_801EB890_MUL >> FUNC_801EB890_SHIFT;
    chocobo->unk10 <<= FUNC_801EB890_SCALE;
    chocobo->unk12 <<= FUNC_801EB890_SCALE;
    chocobo->unk32 = 0;
    chocobo->unk10 += FUNC_801EB890_BIAS;
    chocobo->unk12 += FUNC_801EB890_BIAS;
    func_801EB850();
}

/**
 * @brief Initialize save data structure with default values.
 *
 * Gets save data pointer, computes initial color and timing values
 * via func_801EB2E4, func_801EB334, func_801EB408, func_801EB458.
 * Sets various flag bytes and clears timing fields.
 */
void func_801EB928(void) {
    s32 s0 = 1;
    u8 *s1 = (u8 *)getChocoboWorldPtr();
    s32 v0;
    s32 a0;

    v0 = func_801EB2E4();
    v0 |= 0x8000;
    *(u16 *)(s1 + 0xC) = v0;
    a0 = *(u16 *)(s1 + 0xC);
    s1[1] = s0;
    v0 = func_801EB334(a0);
    s1[6] = v0;
    v0 = func_801EB408(s1[1], s1[6]);
    s1[3] = v0;
    s1[2] = v0;
    v0 = func_801EB458(s1[3]);
    *(u16 *)(s1 + 4) = v0;
    s1[7] = 4;
    s1[0xF] = 2;
    s1[0] = s0;
    s1[0x2F] = 7;
    s1[0x2C] = 0;
    {
        s32 i = 3;
        u8 *p = s1 + 3;
        do {
            *(p + 0x14) = 0;
            i--;
            p--;
        } while (i >= 0);
    }
    s1[0x2E] = 0;
    *(s32 *)(s1 + 8) = 0;
    s1[0x2D] = 0;
}
