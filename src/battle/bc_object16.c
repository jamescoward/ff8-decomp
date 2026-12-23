#include "common.h"
#include "battle.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object8.h"
#include "battle/bc_object9.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object17.h"
#include "effect.h"
#include "ui/display.h"
#include "ui/dialog.h"
#include "ui/icon.h"
#include "ui/text.h"
#include "ui/window.h"
#include "snd_sfx.h"
#include "battle_results/display.h"
#include "battle/bc_object18.h"

void func_800A5454(void);

extern u8 D_800FB428[];
extern DISPENV *D_800FB438;
extern u8 D_800FB444[];
extern u8 D_800FB448[];
extern u8 D_800F1B80[];
extern u8 D_800FB408[];


u32 func_8009A2E0(void);
void func_800D5E48(void);
void func_800CF0B0(s32 arg0, RECT *arg1, RECT *arg2);

#define FUNC_800CED0C_FLAG_10 0x10
#define FUNC_800CF1C0_UNK_1000 4096
#define FUNC_800CF33C_FLAG_20 0x20
#define FUNC_800CF33C_UNK_2 2
#define FUNC_800CF38C_FLAG_40 0x40

#define FUNC_800CC360_UNK_292 292
#define FUNC_800CC360_UNK_14 14
#define FUNC_800CC360_UNK_RET_2 2

#define FUNC_800CC4FC_UNK_CMD_3867 0x3867
#define FUNC_800CC4FC_UNK_5 5
#define FUNC_800CC4FC_UNK_409 409
#define FUNC_800CC4FC_UNK_15 15

#define FUNC_800CC6F0_UNK_5 5
#define FUNC_800CC6F0_UNK_6 6
#define FUNC_800CC6F0_UNK_30 30
#define FUNC_800CC6F0_UNK_9011 9011
#define FUNC_800CC6F0_UNK_10012 10012
#define FUNC_800CC6F0_UNK_900 900
#define FUNC_800CE158_UNK_4 4
#define FUNC_800CE158_UNK_20 20
#define FUNC_800CE158_UNK_30 30

#define FUNC_800CD594_UNK_100 100
#define FUNC_800CD594_UNK_20 20
#define FUNC_800CD594_UNK_30 30
#define FUNC_800CD594_UNK_5 5
#define FUNC_800CD594_UNK_7572 7572
#define FUNC_800CD594_UNK_9011 9011
#define FUNC_800CD594_UNK_1325 1325
#define FUNC_800CD594_UNK_500 500
#define FUNC_800CD594_UNK_38 38
#define FUNC_800CD594_UNK_819 819

#define FUNC_800CA078_FLAG_1 0x1
#define FUNC_800CA078_FLAG_2 0x2
#define FUNC_800CA078_FLAG_4 0x4
#define FUNC_800CA078_FLAG_8 0x8
#define FUNC_800CA078_FLAG_10 0x10
#define FUNC_800CA078_FLAG_20 0x20
#define FUNC_800CA078_FLAG_40 0x40
#define FUNC_800CA078_FLAG_80 0x80
#define FUNC_800CA078_GTE_FLAG_20000 0x20000
#define FUNC_800CA078_GTE_FLAG_40000 0x40000
#define FUNC_800CA078_FLAG_2000000 0x2000000
#define FUNC_800CA078_SCREEN_WIDTH 320
#define FUNC_800CA078_SCREEN_HEIGHT 216

static s32 func_800CBFA8(ParticleEntry *arg0);
static s32 func_800CC360(ParticleEntry *p);
static s32 func_800CC4FC(ParticleEntry *p);
static s32 func_800CCB54(ParticleEntry *arg0);
static s32 func_800CCCB8(ParticleEntry *arg0);
static s32 func_800CD1C0(ParticleEntry *p);
static s32 func_800CDD30(ParticleEntry *p);
static s32 func_800CDB94(ParticleEntry *p);
static DR_TWIN *func_800CF418(u32 *arg0, DR_TWIN *arg1, s32 arg2, s32 arg3);

/**
 * A task from D_800FB408 is 0x24 bytes. These callbacks read the word at 0x20 as a
 * battle slot pointer, while ParticleEntry reads the same bytes as sizeY and sizeYVel.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 frame;
    /** 0x0E */ s16 delay;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[4];
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u8 pad1E[2];
    /** 0x20 */ BattleEffectSlot *unk20;
} func_800CE918_arg0;

static s32 func_800CE158(func_800CE918_arg0 *arg0);

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 padA;
} func_800CA078_face;

// The packet has the shape of a POLY_F3, but its colour and code are read and written as one
// word, which the SDK's separate bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_800CA078_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
} func_800CA344_rec;

// The packet has the shape of a POLY_F4, but its colour and code are read and written as one
// word, which the SDK's separate bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_800CA344_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_800CA9F0_rec;

typedef union {
    u32 word;
    u16 half[2];
} func_800CA9F0_uv;

// The packet has the shape of a POLY_FT4, but its colour and code and each texture word are
// read and written as one word, which the SDK's separate bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ func_800CA9F0_uv unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ func_800CA9F0_uv unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_800CA9F0_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ func_800CA9F0_uv unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_800CA668_rec;

// The packet has the shape of a POLY_FT3, but its colour and code and each texture word are
// read and written as one word, which the SDK's separate bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ func_800CA9F0_uv unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ func_800CA9F0_uv unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
} func_800CA668_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_800CADD4_rec;

// The packet has the shape of a POLY_G3, but its colour words are read and written whole,
// which the SDK's separate colour bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ s16 x1;
    /** 0x12 */ s16 y1;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 x2;
    /** 0x1A */ s16 y2;
} func_800CADD4_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_800CB0DC_rec;

// The packet has the shape of a POLY_G4, but its colour words are read and written whole,
// which the SDK's separate colour bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ s16 x1;
    /** 0x12 */ s16 y1;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 x2;
    /** 0x1A */ s16 y2;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ s16 x3;
    /** 0x22 */ s16 y3;
} func_800CB0DC_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
} func_800CB464_rec;

// The packet has the shape of a POLY_GT3, but its colour and code, its other colours and each
// texture word are read and written as one word, which the SDK's separate bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ func_800CA9F0_uv unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ func_800CA9F0_uv unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_800CB464_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_800CB820_rec;

// The packet has the shape of a POLY_GT4, but its colour and code, its other colours and each
// texture word are read and written as one word, which the SDK's separate bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ func_800CA9F0_uv unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ func_800CA9F0_uv unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u32 unk30;
} func_800CB820_packet;

typedef struct {
    /** 0x00 */ u8 pad0[0x1E];
    /** 0x1E */ u16 unk1E;
} func_800CED0C_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x22];
    /** 0x22 */ u8 unk22;
} func_800CED9C_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x1E];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20[2];
    /** 0x22 */ u8 unk22;
} func_800CEDD4_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[4];
    /** 0x04 */ s32 unk4;
} func_800CEFA0_scratch;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x1F];
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ RECT unk34;
    /** 0x3C */ RECT unk3C;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800CF1C0_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[8];
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
} func_800CF2D0_scratch;

typedef struct {
    /** 0x00 */ s32 unk0;
} func_800CF164_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
} func_800CF4D4_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
} func_800CEE34_scratch;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad04[0x40];
    /** 0x44 */ u16 unk44;
    /** 0x46 */ u16 unk46;
} func_800CEDF8_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u8 pad4[0x10];
} func_800CF33C_unk58;

typedef struct {
    /** 0x00 */ u8 pad0[0x1E];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20[0x38];
    /** 0x58 */ func_800CF33C_unk58 unk58[2];
} func_800CF33C_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u16 unk1E;
} func_800CF38C_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[4];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x1B];
    /** 0x21 */ u8 unk21;
} func_800CF4F4_scratch;

typedef union {
    u32 word;
    struct {
        /** 0x00 */ u8 unk0;
        /** 0x01 */ u8 unk1;
        /** 0x02 */ u8 unk2;
        /** 0x03 */ u8 unk3;
    } bytes;
} func_800CF630_unk10;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_800CF630_unk10 unk10;
} func_800CF630_unk48;

typedef struct {
    /** 0x00 */ u8 pad0[4];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u8 pad10[0xE];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 unk22;
    /** 0x23 */ u8 pad23[0xB];
    /** 0x2E */ u8 unk2E;
    /** 0x2F */ u8 pad2F[0x15];
    /** 0x44 */ u16 unk44;
    /** 0x46 */ u16 unk46;
    /** 0x48 */ func_800CF630_unk48 unk48[2];
} func_800CF630_scratch;

// The command byte of each of a packet's two words is written on its own, which the SDK's
// u32 code[] can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u8 pad4[3];
    /** 0x07 */ u8 unk7;
    /** 0x08 */ u8 pad8[3];
    /** 0x0B */ u8 unkB;
} func_800CF630_packet;

s32 func_800CA078(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    s32 *verts;
    func_800CA078_face *face;
    s32 i;
    func_800CA078_packet *packet;
    s32 count;
    s32 clip;

    count = *arg0->unk20;
    face = (func_800CA078_face *)++arg0->unk20;
    verts = arg0->unk04;
    // arg3 holds the packet's address as an integer, as the callers pass it.
    packet = (func_800CA078_packet *)arg3;
    for (i = 0; i < count; i++, face++) {
        /**
         * The match needs the load inside its own do-while block. gcc counts the uses of verts
         * there as if they were in a deeper loop, so verts gets its register before face.
         */
        do {
            gte_ldv3(&verts[face->unk4], &verts[face->unk6], &verts[face->unk8]);
        } while (0);
        gte_rtpt();
        setlen(packet, 4);
        packet->unk4 = face->unk0;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            packet->unk4 |= FUNC_800CA078_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            packet->unk4 &= ~FUNC_800CA078_FLAG_2000000;
        }
        gte_stflg(&arg0->unk30);
        if (arg0->unk30 & (FUNC_800CA078_GTE_FLAG_20000 | FUNC_800CA078_GTE_FLAG_40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->unk24);
        if (arg0->unk24 < 0 && !(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
            continue;
        }
        gte_stsxy3(&packet->unk8, &packet->unkC, &packet->unk10);
        gte_avsz3();
        if (packet->unk8 > FUNC_800CA078_SCREEN_WIDTH) {
            clip = FUNC_800CA078_FLAG_1;
        }
        if (packet->unkC > FUNC_800CA078_SCREEN_WIDTH) {
            clip |= FUNC_800CA078_FLAG_2;
        }
        if (packet->unk10 > FUNC_800CA078_SCREEN_WIDTH) {
            clip |= FUNC_800CA078_FLAG_4;
        }
        if (packet->unkA > FUNC_800CA078_SCREEN_HEIGHT) {
            clip |= FUNC_800CA078_FLAG_10;
        }
        if (packet->unkE > FUNC_800CA078_SCREEN_HEIGHT) {
            clip |= FUNC_800CA078_FLAG_20;
        }
        if (packet->unk12 > FUNC_800CA078_SCREEN_HEIGHT) {
            clip |= FUNC_800CA078_FLAG_40;
        }
        if ((clip & (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4)) ==
                (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4) ||
            (clip & (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40)) ==
                (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40)) {
            continue;
        }
        gte_stotz(&arg0->unk2C);
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
            gte_ldrgb(&packet->unk4);
            gte_lddp(arg0->depth);
            gte_dpcs();
            gte_strgb(&packet->unk4);
        }
        addPrim(&arg1[arg0->unk2C >> arg2], packet);
        packet++;
    }
    arg0->unk20 = (s32 *)face;
    return (s32)packet;
}

#ifdef NON_MATCHING
s32 func_800CA344(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_800CA344_rec *rec;
    func_800CA344_packet *packet;
    s32 *verts;
    s32 count;
    s32 i;
    s32 clip;

    count = *arg0->unk20;
    rec = (func_800CA344_rec *)++arg0->unk20;
    verts = arg0->unk04;
    // arg3 holds the packet's address as an integer, as the callers pass it.
    packet = (func_800CA344_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(packet, 5);
        packet->unk4 = rec->unk0;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            packet->unk4 |= FUNC_800CA078_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            packet->unk4 &= ~FUNC_800CA078_FLAG_2000000;
        }
        gte_stflg(&arg0->unk30);
        if (arg0->unk30 & (FUNC_800CA078_GTE_FLAG_20000 | FUNC_800CA078_GTE_FLAG_40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->unk24);
        if (arg0->unk24 < 0 && !(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
            continue;
        }
        gte_stsxy3(&packet->unk8, &packet->unkC, &packet->unk10);
        gte_ldv0(&verts[rec->unkA]);
        gte_rtps();
        if (packet->unk8 > FUNC_800CA078_SCREEN_WIDTH) {
            clip = FUNC_800CA078_FLAG_1;
        }
        if (packet->unkC > FUNC_800CA078_SCREEN_WIDTH) {
            clip |= FUNC_800CA078_FLAG_2;
        }
        if (packet->unk10 > FUNC_800CA078_SCREEN_WIDTH) {
            clip |= FUNC_800CA078_FLAG_4;
        }
        if (packet->unkA > FUNC_800CA078_SCREEN_HEIGHT) {
            clip |= FUNC_800CA078_FLAG_10;
        }
        if (packet->unkE > FUNC_800CA078_SCREEN_HEIGHT) {
            clip |= FUNC_800CA078_FLAG_20;
        }
        if (packet->unk12 > FUNC_800CA078_SCREEN_HEIGHT) {
            clip |= FUNC_800CA078_FLAG_40;
        }
        gte_stsxy(&packet->unk14);
        gte_avsz4();
        if (packet->unk14 > FUNC_800CA078_SCREEN_WIDTH) {
            clip |= FUNC_800CA078_FLAG_8;
        }
        if (packet->unk16 > FUNC_800CA078_SCREEN_HEIGHT) {
            clip |= FUNC_800CA078_FLAG_80;
        }
        if ((clip & (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4 | FUNC_800CA078_FLAG_8)) ==
                (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4 | FUNC_800CA078_FLAG_8) ||
            (clip & (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40 | FUNC_800CA078_FLAG_80)) ==
                (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40 | FUNC_800CA078_FLAG_80)) {
            continue;
        }
        gte_stotz(&arg0->unk2C);
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
            gte_ldrgb(&packet->unk4);
            gte_lddp(arg0->depth);
            gte_dpcs();
            gte_strgb(&packet->unk4);
        }
        addPrim(&arg1[arg0->unk2C >> arg2], packet);
        packet++;
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)packet;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CA344);
#endif

s32 func_800CA668(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_800CA668_rec *rec;
    func_800CA668_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_800CA668_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_800CA668_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        /**
         * The match needs the load inside its own do-while block. gcc counts the uses of verts
         * there as if they were in a deeper loop, so verts gets its register before i.
         */
        do {
            gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8.half[0]]);
        } while (0);
        gte_rtpt();
        setlen(p, 7);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            p->unk4 = color | FUNC_800CA078_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            p->unk4 &= ~FUNC_800CA078_FLAG_2000000;
        }
        p->unkC.word = rec->unkC + arg0->unk18;
        p->unk14.word = rec->unk10 + arg0->unk18;
        p->unk1C = (rec->unk8.word >> 16) + arg0->unk18;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_800CA078_GTE_FLAG_20000 | FUNC_800CA078_GTE_FLAG_40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                p->unk14.half[1] += arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                p->unk14.half[1] = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                p->unkC.half[1] += arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                p->unkC.half[1] = arg0->cmd;
            }
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
                gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
                gte_avsz3();
                if (p->unk8 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip = FUNC_800CA078_FLAG_1;
                }
                if (p->unk10 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_2;
                }
                if (p->unk18 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_4;
                }
                if (p->unkA > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_10;
                }
                if (p->unk12 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_20;
                }
                if (p->unk1A > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_40;
                }
                if ((clip & (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4)) !=
                        (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4) &&
                    (clip & (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40)) !=
                        (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
                        gte_ldrgb(&p->unk4);
                        gte_lddp(arg0->depth);
                        gte_dpcs();
                        gte_strgb(&p->unk4);
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

s32 func_800CA9F0(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_800CA9F0_rec *rec;
    func_800CA9F0_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_800CA9F0_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_800CA9F0_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 9);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            p->unk4 = color | FUNC_800CA078_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            p->unk4 &= ~FUNC_800CA078_FLAG_2000000;
        }
        p->unkC.word = rec->unkC + arg0->unk18;
        p->unk14.word = rec->unk10 + arg0->unk18;
        uv = rec->unk14 + (arg0->unk18 + (arg0->unk18 << 16));
        p->unk1C = uv;
        p->unk24 = uv >> 16;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_800CA078_GTE_FLAG_20000 | FUNC_800CA078_GTE_FLAG_40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                p->unk14.half[1] += arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                p->unk14.half[1] = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                p->unkC.half[1] += arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                p->unkC.half[1] = arg0->cmd;
            }
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
                gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
                gte_ldv0(&verts[rec->unkA]);
                gte_rtps();
                if (p->unk8 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip = FUNC_800CA078_FLAG_1;
                }
                if (p->unk10 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_2;
                }
                if (p->unk18 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_4;
                }
                if (p->unkA > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_10;
                }
                if (p->unk12 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_20;
                }
                if (p->unk1A > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_40;
                }
                gte_stsxy(&p->unk20);
                gte_avsz4();
                if (p->unk20 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_8;
                }
                if (p->unk22 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_80;
                }
                if ((clip & (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4 | FUNC_800CA078_FLAG_8)) !=
                        (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4 | FUNC_800CA078_FLAG_8) &&
                    (clip & (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40 | FUNC_800CA078_FLAG_80)) !=
                        (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40 | FUNC_800CA078_FLAG_80)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
                        gte_ldrgb(&p->unk4);
                        gte_lddp(arg0->depth);
                        gte_dpcs();
                        gte_strgb(&p->unk4);
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

s32 func_800CADD4(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_800CADD4_rec *rec;
    func_800CADD4_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_800CADD4_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_800CADD4_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // The do/while wrapper weighs verts higher in register allocation, which the match needs.
        do {
            gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        } while (0);
        gte_rtpt();
        setlen(p, 6);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            p->unk4 = color | FUNC_800CA078_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            p->unk4 &= ~FUNC_800CA078_FLAG_2000000;
        }
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_800CA078_GTE_FLAG_20000 | FUNC_800CA078_GTE_FLAG_40000))) {
            gte_nclip();
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
                gte_stsxy3(&p->x0, &p->x1, &p->x2);
                gte_avsz3();
                if ((u16)p->x0 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip = FUNC_800CA078_FLAG_1;
                }
                if ((u16)p->x1 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_2;
                }
                if ((u16)p->x2 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_4;
                }
                if ((u16)p->y0 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_10;
                }
                if ((u16)p->y1 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_20;
                }
                if ((u16)p->y2 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_40;
                }
                if ((clip & (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4)) !=
                        (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4) &&
                    (clip & (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40)) !=
                        (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&rec->unkC, &rec->unk10, &p->unk4);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&p->unkC, &p->unk14, &p->unk4);
                    } else {
                        p->unkC = rec->unkC;
                        p->unk14 = rec->unk10;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

s32 func_800CB0DC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_800CB0DC_rec *rec;
    func_800CB0DC_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_800CB0DC_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_800CB0DC_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 8);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            p->unk4 = color | FUNC_800CA078_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            p->unk4 &= ~FUNC_800CA078_FLAG_2000000;
        }
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_800CA078_GTE_FLAG_20000 | FUNC_800CA078_GTE_FLAG_40000))) {
            gte_nclip();
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
                gte_stsxy3(&p->x0, &p->x1, &p->x2);
                gte_ldv0(&verts[rec->unkA]);
                gte_rtps();
                if ((u16)p->x0 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip = FUNC_800CA078_FLAG_1;
                }
                if ((u16)p->x1 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_2;
                }
                if ((u16)p->x2 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_4;
                }
                if ((u16)p->y0 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_10;
                }
                if ((u16)p->y1 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_20;
                }
                if ((u16)p->y2 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_40;
                }
                gte_stsxy(&p->x3);
                gte_avsz4();
                if ((u16)p->x3 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_8;
                }
                if ((u16)p->y3 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_80;
                }
                if ((clip & (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4 | FUNC_800CA078_FLAG_8)) !=
                        (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4 | FUNC_800CA078_FLAG_8) &&
                    (clip & (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40 | FUNC_800CA078_FLAG_80)) !=
                        (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40 | FUNC_800CA078_FLAG_80)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&rec->unkC, &rec->unk10, &rec->unk14);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&p->unkC, &p->unk14, &p->unk1C);
                        gte_ldrgb(&p->unk4);
                        gte_dpcs();
                        gte_strgb(&p->unk4);
                    } else {
                        p->unkC = rec->unkC;
                        p->unk14 = rec->unk10;
                        p->unk1C = rec->unk14;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

s32 func_800CB464(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_800CB464_rec *rec;
    func_800CB464_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_800CB464_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_800CB464_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        /**
         * The match needs the load inside its own do-while block. gcc counts the uses of verts
         * there as if they were in a deeper loop, so verts gets its register before i.
         */
        do {
            gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        } while (0);
        gte_rtpt();
        setlen(p, 9);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            p->unk4 = color | FUNC_800CA078_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            p->unk4 &= ~FUNC_800CA078_FLAG_2000000;
        }
        p->unkC.word = rec->unkC + arg0->unk18;
        p->unk18.word = rec->unk10 + arg0->unk18;
        p->unk24 = rec->unkA + arg0->unk18;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_800CA078_GTE_FLAG_20000 | FUNC_800CA078_GTE_FLAG_40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                p->unk18.half[1] += arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                p->unk18.half[1] = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                p->unkC.half[1] += arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                p->unkC.half[1] = arg0->cmd;
            }
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
                gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
                gte_avsz3();
                if (p->unk8 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip = FUNC_800CA078_FLAG_1;
                }
                if (p->unk14 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_2;
                }
                if (p->unk20 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_4;
                }
                if (p->unkA > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_10;
                }
                if (p->unk16 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_20;
                }
                if (p->unk22 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_40;
                }
                if ((clip & (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4)) !=
                        (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4) &&
                    (clip & (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40)) !=
                        (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&rec->unk14, &rec->unk18, &p->unk4);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&p->unk10, &p->unk1C, &p->unk4);
                    } else {
                        p->unk10 = rec->unk14;
                        p->unk1C = rec->unk18;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

s32 func_800CB820(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_800CB820_rec *rec;
    func_800CB820_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_800CB820_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_800CB820_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 12);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            p->unk4 = color | FUNC_800CA078_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            p->unk4 &= ~FUNC_800CA078_FLAG_2000000;
        }
        p->unkC.word = rec->unkC + arg0->unk18;
        p->unk18.word = rec->unk10 + arg0->unk18;
        uv = rec->unk14 + (arg0->unk18 + (arg0->unk18 << 16));
        p->unk24 = uv;
        p->unk30 = uv >> 16;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_800CA078_GTE_FLAG_20000 | FUNC_800CA078_GTE_FLAG_40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                p->unk18.half[1] += arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                p->unk18.half[1] = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                p->unkC.half[1] += arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                p->unkC.half[1] = arg0->cmd;
            }
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
                gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
                gte_ldv0(&verts[rec->unkA]);
                gte_rtps();
                if (p->unk8 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip = FUNC_800CA078_FLAG_1;
                }
                if (p->unk14 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_2;
                }
                if (p->unk20 > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_4;
                }
                if (p->unkA > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_10;
                }
                if (p->unk16 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_20;
                }
                if (p->unk22 > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_40;
                }
                gte_stsxy(&p->unk2C);
                gte_avsz4();
                if (p->unk2C > FUNC_800CA078_SCREEN_WIDTH) {
                    clip |= FUNC_800CA078_FLAG_8;
                }
                if (p->unk2E > FUNC_800CA078_SCREEN_HEIGHT) {
                    clip |= FUNC_800CA078_FLAG_80;
                }
                if ((clip & (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4 | FUNC_800CA078_FLAG_8)) !=
                        (FUNC_800CA078_FLAG_1 | FUNC_800CA078_FLAG_2 | FUNC_800CA078_FLAG_4 | FUNC_800CA078_FLAG_8) &&
                    (clip & (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40 | FUNC_800CA078_FLAG_80)) !=
                        (FUNC_800CA078_FLAG_10 | FUNC_800CA078_FLAG_20 | FUNC_800CA078_FLAG_40 | FUNC_800CA078_FLAG_80)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&rec->unk18, &rec->unk1C, &rec->unk20);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&p->unk10, &p->unk1C, &p->unk28);
                        gte_ldrgb(&p->unk4);
                        gte_dpcs();
                        gte_strgb(&p->unk4);
                    } else {
                        p->unk10 = rec->unk18;
                        p->unk1C = rec->unk1C;
                        p->unk28 = rec->unk20;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

s32 func_800CBC68(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    if (!(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK2000)) {
        arg0->unk04 = arg0->dispatch + 2;
    }
    arg0->unk20 = (s32 *)((u8 *)arg0->dispatch + *arg0->dispatch);
    if (!(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK1000)) {
        arg0->unk18 = 0;
    }
    gte_ldfcb(arg0->unk08.bytes.bgR, arg0->unk08.bytes.bgG, arg0->unk08.bytes.bgB);
    if (*arg0->unk20 != 0) {
        arg3 = func_800CA078(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_800CA344(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_800CA668(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_800CA9F0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_800CADD4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_800CB0DC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_800CB464(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_800CB820(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    return arg3;
}

s32 func_800CBEAC(ParticleEntry *arg0) {
    BattleSpritePrim *prim;
    void *head;
    u16 frame;
    s32 ret;

    func_800C96E4(&arg0->unk10.sv, arg0->unk18.s.sizeX, -(arg0->unk18.s.sizeX >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = func_800C94B8(5);
    prim->frame = 9 - arg0->frame;
    prim->flags = 0;
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    head = func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    D_800FA5F0 = (s32)head;
    func_800B36B8(sizeof(BattleSpritePrim));

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    frame = arg0->frame - 1;
    // 2 when the frame counter wrapped below zero. A plain test of the top bit doesn't match.
    ret = (frame >> 14) & 2;
    arg0->unk10.s.posY += arg0->unk10.s.cmdWord;
    // cmdWord is unsigned but steps as a signed value.
    arg0->unk10.s.cmdWord += (s16)arg0->unk10.s.cmdWord >> 4;
    arg0->frame = frame;
    arg0->unk18.s.sizeX -= 64;
    return ret;
}

static s32 func_800CBFA8(ParticleEntry *arg0) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX m;
    BattleSpritePrim *prim;
    ParticleEntry *entry;
    void *head;
    s32 i;

    if (arg0->delay > 0) {
        if (D_800EEC5C & BATTLE_STATE_UNK001) {
            return 0;
        }
        arg0->delay--;
        return 0;
    }

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = -arg0->sizeY;
    rot.vx = 0;
    rot.vy = arg0->unk18.s.angle;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    ApplyMatrixSV(&m, &pos, &pos);
    pos.vx += arg0->unk10.s.posX;
    pos.vy += arg0->unk10.s.posY;
    pos.vz += arg0->unk10.s.posZ;
    func_800C96E4(&pos, arg0->unk18.s.sizeX, -(arg0->unk18.s.sizeX >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = func_800C94B8(5);
    prim->frame = arg0->sizeYVel;
    prim->flags = 0;
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    head = func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    D_800FA5F0 = (s32)head;
    func_800B36B8(sizeof(BattleSpritePrim));

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    if (arg0->frame > 0 && arg0->frame < 13) {
        for (i = 0; i < 3; i++) {
            entry = func_800B2A84(D_800FB408, func_800CBEAC);
            if (entry != NULL) {
                entry->frame = rand() % 3 + 4;
                entry->unk10.sv = pos;
                entry->unk10.s.posX += 30 - rand() % 60;
                entry->unk10.s.posY += 30 - rand() % 60;
                entry->unk10.s.posZ += 30 - rand() % 60;
                // cmdWord is unsigned but is shifted as a signed value.
                entry->unk10.s.cmdWord = (s16)arg0->unk10.s.cmdWord >> 2;
                entry->unk18.s.sizeX = rand() % 800 + 2112;
            }
        }
    }

    arg0->unk10.s.posY += arg0->unk10.s.cmdWord;
    arg0->unk10.s.cmdWord += (s16)arg0->unk10.s.cmdWord >> 5;
    arg0->unk18.s.angle += arg0->unk18.s.angVel;
    arg0->sizeY += arg0->sizeY >> 6;
    // frame is unsigned but is compared as a signed value.
    if ((s16)arg0->frame >= 12) {
        arg0->sizeYVel++;
    }
    if (arg0->sizeYVel >= 10) {
        arg0->sizeYVel = 0;
    }
    arg0->frame++;
    if ((s16)arg0->frame > 18) {
        return 2;
    }
    return 0;
}

static s32 func_800CC360(ParticleEntry *p) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);

    m.t[0] = p->unk10.s.posX;
    m.t[1] = p->unk10.s.posY;
    m.t[2] = p->unk10.s.posZ;
    scale.vx = p->unk18.s.sizeX;
    scale.vy = ONE;
    scale.vz = p->unk18.s.sizeX;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = func_800C6B1C(7);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;

    /**
     * frame stays u16 because the increment below is an unsigned load, but
     * the comparisons read it signed, so the s16 casts are needed for the match.
     */
    if ((s16)p->frame >= 0) {
        prim->unk08.bytes.bgB = 0;
        prim->unk08.bytes.bgG = 0;
        prim->unk08.bytes.bgR = 0;
        prim->depth = (s16)p->frame * FUNC_800CC360_UNK_292;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }

    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    p->unk18.s.sizeX = p->unk18.s.sizeX + p->unk18.s.sizeXVel;
    p->unk18.s.sizeXVel = p->unk18.s.sizeXVel - p->unk18.s.sizeXVel / 8;
    p->frame++;
    if ((s16)p->frame > FUNC_800CC360_UNK_14) {
        return FUNC_800CC360_UNK_RET_2;
    }
    return 0;
}

static s32 func_800CC4FC(ParticleEntry *p) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s16 newFrame;

    if (p->delay > 0) {
        if (D_800EEC5C & BATTLE_STATE_UNK001) {
            return 0;
        }
        p->delay = p->delay - 1;
        return 0;
    }

    rot.vx = 0;
    rot.vy = p->unk18.s.angle;
    rot.vz = 0;
    RotMatrix(&rot, &m);

    m.t[0] = p->unk10.s.posX;
    m.t[1] = p->unk10.s.posY;
    m.t[2] = p->unk10.s.posZ;
    scale.vx = p->unk18.s.sizeX;
    scale.vy = p->sizeY;
    scale.vz = p->unk18.s.sizeX;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = func_800C6B1C(1);
    prim->cmd = FUNC_800CC4FC_UNK_CMD_3867;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK200;

    // frame is unsigned but is read as a signed value here, so the casts are needed for the match.
    if ((s16)p->frame >= FUNC_800CC4FC_UNK_5) {
        prim->unk08.bytes.bgB = 0;
        prim->unk08.bytes.bgG = 0;
        prim->unk08.bytes.bgR = 0;
        prim->depth = ((s16)p->frame - FUNC_800CC4FC_UNK_5) * FUNC_800CC4FC_UNK_409;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }

    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));

    if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
        newFrame = p->frame + 1;
        p->sizeY = p->sizeY + p->sizeYVel;
        p->sizeYVel = p->sizeYVel + (p->sizeYVel >> 5);
        p->frame = newFrame;
        return newFrame > FUNC_800CC4FC_UNK_15 ? FUNC_800CC360_UNK_RET_2 : 0;
    }
    return 0;
}

s32 func_800CC6F0(func_800CE918_arg0 *arg0) {
    BattleEffectSlot *slot;
    ParticleEntry *entry;
    s32 scale;
    s32 i;
    s16 newFrame;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    slot = arg0->unk20;
    if (arg0->frame == 0) {
        func_800C6DEC(slot, &arg0->unk10);
        func_800C4920(5, 0, &arg0->unk10);
        func_800C4920(6, 0, &arg0->unk10);
        if (arg0->frame == 0) {
            // Putting the factor in scale before the multiply makes gcc use mult instead of shifts,
            // which the match needs.
            scale = FUNC_800CC6F0_UNK_9011;
            scale = slot->unk026 * scale >> 12;
            if (scale > 0x7FFF) {
                scale = 0x7FFF;
            }
            for (i = 0; i < FUNC_800CC6F0_UNK_5; i++) {
                entry = func_800B2A84(D_800FB408, func_800CC4FC);
                entry->frame = 0;
                entry->delay = i * 3;
                entry->unk10.sv = arg0->unk10;
                entry->unk10.s.posY = slot->unk024;
                entry->unk18.s.angle = rand() % 2048;
                entry->unk18.s.sizeX = scale + scale / 5 * i;
                entry->sizeY = 0;
                entry->sizeYVel = scale / (i * 2 + 8) - i * 8;
            }
            if (arg0->frame == 0) {
                // As above, the factor goes in scale first so that gcc uses mult.
                scale = FUNC_800CC6F0_UNK_9011;
                scale = slot->unk026 * scale >> 12;
                if (scale > 0x7FFF) {
                    scale = 0x7FFF;
                }
                entry = func_800B2A84(D_800FB408, func_800CC360);
                entry->frame = 0;
                entry->unk10.sv = arg0->unk10;
                entry->unk10.s.posY = slot->unk024;
                entry->unk18.s.sizeX = scale * 2;
                entry->unk18.s.sizeXVel = entry->unk18.s.sizeX / 4;
                if (arg0->frame == 0) {
                    // As above, the factor goes in scale first so that gcc uses mult.
                    scale = FUNC_800CC6F0_UNK_10012;
                    scale = slot->unk026 * scale >> 12;
                    if (scale > 0x7FFF) {
                        scale = 0x7FFF;
                    }
                    scale = scale * FUNC_800CC6F0_UNK_900 >> 12;
                    for (i = 0; i < FUNC_800CC6F0_UNK_6; i++) {
                        entry = func_800B2A84(D_800FB408, func_800CBFA8);
                        entry->frame = 0;
                        entry->delay = i + rand() % 6;
                        entry->unk10.sv = arg0->unk10;
                        entry->unk10.s.posY = slot->unk024;
                        // The s16 casts on this line and the next keep gcc from regrouping the sums, which the match needs.
                        entry->unk10.s.posY = (s16)(entry->unk10.s.posY - 400) - rand() % 150;
                        entry->unk10.sv.pad = -(i * 4 + (s16)(rand() % 40 + 40));
                        entry->unk18.s.angle = i * (rand() % 400 + 400);
                        entry->unk18.s.angVel = rand() % 200 + 80;
                        entry->unk18.s.sizeX = ONE;
                        entry->sizeY = scale;
                        entry->sizeYVel = 0;
                    }
                }
            }
        }
    }
    newFrame = arg0->frame + 1;
    arg0->frame = newFrame;
    return (newFrame > FUNC_800CC6F0_UNK_30) * 2;
}

static s32 func_800CCB54(ParticleEntry *arg0) {
    ParticleEntry *src;
    BattleSpritePrim *prim;
    s16 frame;
    s8 color;

    src = &D_800FA5F8[arg0->sizeY];
    if (src->unk18.s.sizeXVel < 0) {
        return 0;
    }
    arg0->unk18.sv = arg0->unk10.sv;
    arg0->unk10.sv = src->unk18.sv;
    func_800C96E4(&arg0->unk10.sv, 1376, -172);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = func_800C94B8(4);
    prim->frame = arg0->unk10.s.cmdWord;
    color = (3 - arg0->delay) * 24;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    prim->colour.b = color;
    prim->colour.g = color;
    prim->colour.r = color;
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    frame = arg0->frame + 1;
    arg0->frame = frame;
    return (frame > (30 - arg0->delay)) * FUNC_800CC360_UNK_RET_2;
}

static s32 func_800CCCB8(ParticleEntry *arg0) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX m;
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 speed;
    s16 frame;
    void *head;

    frame = arg0->frame;
    if (frame < 22) {
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = -arg0->sizeYVel;
        rot.vx = 0;
        rot.vy = arg0->sizeY;
        rot.vz = 0;
        RotMatrix(&rot, &m);
        ApplyMatrixSV(&m, &pos, &pos);
        pos.vx += arg0->unk10.sv.vx;
        pos.vy += arg0->unk10.sv.vy;
        pos.vz += arg0->unk10.sv.vz;
        arg0->unk18.sv = pos;
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = -arg0->sizeYVel;
        rot.vx = 0;
        rot.vy = arg0->sizeY + 120;
        rot.vz = 0;
        RotMatrix(&rot, &m);
        ApplyMatrixSV(&m, &pos, &pos);
        pos.vx += arg0->unk10.sv.vx;
        pos.vy += arg0->unk10.sv.vy + arg0->unk10.sv.pad;
        pos.vz += arg0->unk10.sv.vz;
        if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
            arg0->unk10.sv.vy += arg0->unk10.sv.pad;
            if (arg0->unk10.sv.pad < 0) {
                arg0->unk10.sv.pad++;
            }
            arg0->sizeY += 120;
        }
    } else {
        if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
            if (frame == 22) {
                dir.vx = arg0->unk18.sv.vx - arg0->unk10.sv.vx;
                dir.vy = -(rand() % 300 + 100);
                dir.vz = arg0->unk18.sv.vz - arg0->unk10.sv.vz;
                VectorNormal(&dir, &dir);
                speed = rand() % 350 + 350;
                arg0->unk10.sv.vx = (speed * dir.vx) >> 12;
                arg0->unk10.sv.vy = (speed * dir.vy) >> 12;
                arg0->unk10.sv.vz = (speed * dir.vz) >> 12;
            }
            arg0->unk18.sv.vx += arg0->unk10.sv.vx;
            arg0->unk18.sv.vy += arg0->unk10.sv.vy;
            arg0->unk18.sv.vz += arg0->unk10.sv.vz;
        }
        pos = arg0->unk18.sv;
        pos.vx += arg0->unk10.sv.vx;
        pos.vy += arg0->unk10.sv.vy;
        pos.vz += arg0->unk10.sv.vz;
        if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
            arg0->unk10.sv.vx += arg0->unk10.sv.vx >> 3;
            arg0->unk10.sv.vy += arg0->unk10.sv.vy >> 3;
            arg0->unk10.sv.vz += arg0->unk10.sv.vz >> 3;
        }
    }
    func_800C96E4(&pos, 1376, -172);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = func_800C94B8(4);
    prim->frame = 7 - arg0->delay % 7;
    prim->flags = 0;
    frame = arg0->frame;
    if (frame < 8) {
        prim->colour.r = prim->colour.g = prim->colour.b = frame * 16;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    } else if (frame >= 22) {
        prim->colour.r = prim->colour.g = prim->colour.b = -128 - (frame - 22) * 16;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    head = func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    D_800FA5F0 = (s32)head;
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk18.sv.pad = prim->frame - 1;
    if (arg0->unk18.sv.pad < 0) {
        arg0->unk18.sv.pad = 7;
    }
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    frame = arg0->frame + 1;
    arg0->frame = frame;
    arg0->delay++;
    return (frame > 30) * FUNC_800CC360_UNK_RET_2;
}

static s32 func_800CD1C0(ParticleEntry *p) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);

    m.t[0] = p->unk10.s.posX;
    m.t[1] = p->unk10.s.posY;
    m.t[2] = p->unk10.s.posZ;
    scale.vx = p->unk18.s.sizeX;
    scale.vy = ONE;
    scale.vz = p->unk18.s.sizeX;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = func_800C6B1C(7);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;

    /**
     * frame stays u16 because the increment below is an unsigned load, but
     * the comparisons read it signed, so the s16 casts are needed for the match.
     */
    if ((s16)p->frame >= 0) {
        prim->unk08.bytes.bgB = 0;
        prim->unk08.bytes.bgG = 0;
        prim->unk08.bytes.bgR = 0;
        prim->depth = (s16)p->frame * FUNC_800CC360_UNK_292;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }

    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    p->unk18.s.sizeX = p->unk18.s.sizeX + p->unk18.s.sizeXVel;
    p->unk18.s.sizeXVel = p->unk18.s.sizeXVel - p->unk18.s.sizeXVel / 8;
    p->frame++;
    if ((s16)p->frame > FUNC_800CC360_UNK_14) {
        return FUNC_800CC360_UNK_RET_2;
    }
    return 0;
}

/**
 * @brief Draw one particle and step it, unless the battle is held.
 *
 * The draw happens either way. @ref BATTLE_STATE_UNK001 gates only the step,
 * so a held battle keeps redrawing the particle where it stands.
 *
 * @param p Particle entry to draw and step.
 * @return @c 2 once the particle has expired, @c 0 otherwise.
 */
s32 func_800CD35C(ParticleEntry *p) {
    SVECTOR     rot;
    MATRIX      m;
    VECTOR      scale;
    BattleEffectPrim *prim;
    s32         newFrame;

    rot.vx = 0;
    rot.vy = p->unk18.s.angle;
    rot.vz = 0;
    RotMatrix(&rot, &m);

    m.t[0]   = p->unk10.s.posX;
    m.t[1]   = p->unk10.s.posY;
    m.t[2]   = p->unk10.s.posZ;
    scale.vx = p->unk18.s.sizeX;
    scale.vy = p->sizeY;
    scale.vz = p->unk18.s.sizeX;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    prim = (BattleEffectPrim *)func_800B3698(0x58);
    prim->dispatch = (s32 *)func_800C6B1C(4);
    prim->cmd      = 0x3867;
    prim->flags    = 0x230;

    if ((s16)p->frame >= 8) {
        prim->unk08.bytes.bgB = 0;
        prim->unk08.bytes.bgG = 0;
        prim->unk08.bytes.bgR = 0;
        prim->depth = ((s16)p->frame - 8) * 341;
        prim->flags |= 0xC0;
    }

    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(0x58);

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    p->unk18.s.angle  += p->unk18.s.angVel;
    p->unk18.s.angVel -= (s16)p->unk18.s.angVel >> 4;
    p->unk18.s.sizeX  += p->unk18.s.sizeXVel;
    if ((s16)p->frame < 5) {
        p->sizeY    += p->sizeYVel;
        p->sizeYVel -= (s16)p->sizeYVel >> 3;
    } else {
        p->sizeY    -= (s16)p->sizeYVel / 2;
        p->sizeYVel -= (s16)p->sizeYVel >> 3;
    }
    newFrame = p->frame + 1;
    p->frame = newFrame;
    return ((s16)newFrame > 20) * 2;
}

s32 func_800CD594(func_800CE918_arg0 *arg0) {
    BattleEffectSlot *slot;
    ParticleEntry *entry;
    ParticleEntry *ring;
    s32 scale;
    s32 angle;
    s32 i;
    s32 j;
    s32 k;
    s16 newFrame;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    slot = arg0->unk20;
    if (arg0->frame == 0) {
        func_800C6DEC(slot, &arg0->unk10);
        func_800C4920(7, 0, &arg0->unk10);
        func_800C4920(8, 0, &arg0->unk10);
    }
    if (arg0->frame >= 1 && arg0->frame <= FUNC_800CD594_UNK_20 && (arg0->frame & 3) == 1) {
        // Putting the factor in scale before the multiply makes gcc use mult instead of shifts,
        // which the match needs.
        scale = FUNC_800CD594_UNK_7572;
        scale = slot->unk026 * scale >> 12;
        if (scale > 0x7FFF) {
            scale = 0x7FFF;
        }
        entry = func_800B2A84(D_800FB408, func_800CD35C);
        entry->frame = 0;
        entry->unk10.sv = arg0->unk10;
        entry->unk10.s.posY = slot->unk024;
        entry->unk18.s.angle = rand() % 2048;
        entry->unk18.s.angVel = rand() % 10 + 80;
        if (arg0->delay & 1) {
            entry->unk18.s.angVel = -entry->unk18.s.angVel;
        }
        entry->unk18.s.sizeX = scale;
        entry->sizeY = 0;
        entry->sizeYVel = scale / 2;
        entry->unk18.s.sizeXVel = scale / 5;
        arg0->delay++;
    }
    if (arg0->frame == 1) {
        // As above, the factor goes in scale first so that gcc uses mult.
        scale = FUNC_800CD594_UNK_9011;
        scale = slot->unk026 * scale >> 12;
        if (scale > 0x7FFF) {
            scale = 0x7FFF;
        }
        entry = func_800B2A84(D_800FB408, func_800CD1C0);
        entry->frame = 0;
        entry->unk10.sv = arg0->unk10;
        entry->unk10.s.posY = slot->unk024;
        entry->unk18.s.sizeX = scale * 2;
        entry->unk18.s.sizeXVel = entry->unk18.s.sizeX / 4;
    }
    if (arg0->frame == 1) {
        scale = slot->unk026 * FUNC_800CD594_UNK_1325 >> 11;
        angle = rand() % 2048;
        for (i = 0; i < FUNC_800CD594_UNK_5; i++) {
            ring = func_800B2A84(D_800FB408, func_800CCCB8);
            ring->frame = 0;
            ring->delay = rand() % 6;
            ring->unk10.sv = arg0->unk10;
            ring->unk10.s.posY = slot->unk024 - FUNC_800CD594_UNK_500;
            // The match needs the s16 SVECTOR field here. The u16 cmdWord at the same offset
            // stops gcc sharing the -1 constant below.
            ring->unk10.sv.pad = -FUNC_800CD594_UNK_38;
            ring->sizeY = angle + i * FUNC_800CD594_UNK_819;
            ring->sizeYVel = scale;
            for (j = 0; j < 3; j++) {
                for (k = 0; k < FUNC_800CD594_UNK_100; k++) {
                    if (ring == &D_800FA5F8[k]) {
                        break;
                    }
                }
                ring = func_800B2A84(D_800FB408, func_800CCB54);
                ring->delay = j;
                ring->unk10.sv.pad = -1;
                ring->unk18.s.sizeXVel = -1;
                ring->frame = 0;
                ring->sizeY = k;
            }
        }
    }
    newFrame = arg0->frame + 1;
    arg0->frame = newFrame;
    return (newFrame > FUNC_800CD594_UNK_30) * 2;
}

s32 func_800CD98C(ParticleEntry *p) {
    MATRIX m;
    VECTOR scale;
    VECTOR fixed;
    VECTOR dir;
    VECTOR cross;
    BattleSpritePrim *prim;
    void *head;
    s32 angle;
    s16 newCmd;
    s16 newFrame;

    if (p->delay > 0) {
        if (D_800EEC5C & BATTLE_STATE_UNK001) {
            return 0;
        }
        p->delay = p->delay - 1;
        return 0;
    }

    fixed.vx = 0;
    fixed.vy = -ONE;
    fixed.vz = 0;
    dir.vx = p->unk18.sv.vx;
    dir.vy = p->unk18.sv.vy;
    dir.vz = p->unk18.sv.vz;
    VectorNormal(&dir, &dir);
    angle = func_800C6EAC(&fixed, &dir, &cross);
    func_800C6F88(angle, &m, &cross);

    m.t[0] = p->unk10.s.posX;
    m.t[1] = p->unk10.s.posY;
    m.t[2] = p->unk10.s.posZ;
    scale.vx = p->sizeYVel;
    scale.vy = p->sizeY;
    scale.vz = ONE;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = func_800C94B8(6);
    prim->frame = p->unk10.s.cmdWord;
    prim->clutRow[0] = 4;
    prim->flags = BATTLE_SPRITE_FLAG_KEEP_CLUT0 | BATTLE_SPRITE_FLAG_NO_ROLL;
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    // Storing the new head straight into it without the local breaks the match.
    head = func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    D_800FA5F0 = (s32)head;
    func_800B36B8(sizeof(BattleSpritePrim));

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    p->unk10.s.posX = p->unk10.s.posX + p->unk18.s.angle;
    p->unk10.s.posY = p->unk10.s.posY + p->unk18.s.angVel;
    p->unk10.s.posZ = p->unk10.s.posZ + p->unk18.s.sizeX;
    newCmd = p->unk10.s.cmdWord + 1;
    p->unk10.s.cmdWord = newCmd;
    if (p->unk18.s.sizeXVel < newCmd) {
        p->unk10.s.cmdWord = 0;
    }
    newFrame = p->frame - 1;
    p->frame = newFrame;
    if (newFrame < 1) {
        return FUNC_800CC360_UNK_RET_2;
    }
    return 0;
}

static s32 func_800CDB94(ParticleEntry *p) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);

    m.t[0] = p->unk10.s.posX;
    m.t[1] = p->unk10.s.posY;
    m.t[2] = p->unk10.s.posZ;
    scale.vx = p->unk18.s.sizeX;
    scale.vy = ONE;
    scale.vz = p->unk18.s.sizeX;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = func_800C6B1C(7);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;

    /**
     * frame stays u16 because the increment below is an unsigned load, but
     * the comparisons read it signed, so the s16 casts are needed for the match.
     */
    if ((s16)p->frame >= 0) {
        prim->unk08.bytes.bgB = 0;
        prim->unk08.bytes.bgG = 0;
        prim->unk08.bytes.bgR = 0;
        prim->depth = (s16)p->frame * FUNC_800CC360_UNK_292;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }

    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    p->unk18.s.sizeX = p->unk18.s.sizeX + p->unk18.s.sizeXVel;
    p->unk18.s.sizeXVel = p->unk18.s.sizeXVel - p->unk18.s.sizeXVel / 8;
    p->frame++;
    if ((s16)p->frame > FUNC_800CC360_UNK_14) {
        return FUNC_800CC360_UNK_RET_2;
    }
    return 0;
}

static s32 func_800CDD30(ParticleEntry *p) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    u16 newFrame;

    rot.vx = 0;
    rot.vy = p->unk18.s.angle;
    rot.vz = 0;
    RotMatrix(&rot, &m);

    m.t[0] = p->unk10.s.posX;
    m.t[1] = p->unk10.s.posY;
    m.t[2] = p->unk10.s.posZ;
    scale.vx = p->unk18.s.sizeX;
    scale.vy = p->sizeY;
    scale.vz = p->unk18.s.sizeX;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = func_800C6B1C(2);
    prim->cmd = 0x3AE7;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK200;

    if ((s16)p->frame >= 10) {
        prim->unk08.bytes.bgB = 0;
        prim->unk08.bytes.bgG = 0;
        prim->unk08.bytes.bgR = 0;
        prim->depth = ((s16)p->frame - 10) * 256;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }

    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    p->unk18.s.angle = p->unk18.s.angle + p->unk18.s.angVel;
    p->unk18.s.angVel = p->unk18.s.angVel - 5;
    if ((s16)p->unk18.s.angVel <= 0) {
        p->unk18.s.angVel = 1;
    }

    p->unk18.s.sizeX = p->unk18.s.sizeX + p->unk18.s.sizeXVel;
    p->sizeY = p->sizeY + p->sizeYVel;
    p->sizeYVel = p->sizeYVel - ((s16)p->sizeYVel >> 6);
    p->unk18.s.sizeXVel = p->unk18.s.sizeXVel - p->unk18.s.sizeXVel / 5;
    newFrame = p->frame + 1;
    p->frame = newFrame;
    return ((s16)newFrame > 26) * 2;
}

/**
 * @brief As @ref func_800CD35C, for a particle that waits before it appears.
 *
 * A positive @c delay counts down in place of the draw. @ref
 * BATTLE_STATE_UNK001 freezes the whole thing: neither the countdown nor the
 * size step runs while it is set. Past the delay it draws with the entry's own
 * command word, and differs from its sibling in its dispatch index, in
 * switching behaviour at frame 4 rather than 8, and in decaying @c sizeYVel
 * with a signed divide rather than a shift.
 *
 * @param p Particle entry to draw and step.
 * @return @c 2 once the particle has expired, @c 0 otherwise.
 */
s32 func_800CDF3C(ParticleEntry *p) {
    SVECTOR     rot;
    MATRIX      m;
    VECTOR      scale;
    BattleEffectPrim *prim;

    if (p->delay > 0) {
        if (D_800EEC5C & BATTLE_STATE_UNK001) {
            return 0;
        }
        p->delay = p->delay - 1;
        return 0;
    }

    rot.vx = 0;
    rot.vy = p->unk18.s.angle;
    rot.vz = 0;
    RotMatrix(&rot, &m);

    m.t[0]   = p->unk10.s.posX;
    m.t[1]   = p->unk10.s.posY;
    m.t[2]   = p->unk10.s.posZ;
    scale.vx = p->unk18.s.sizeX;
    scale.vy = p->sizeY;
    scale.vz = p->unk18.s.sizeX;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    prim = (BattleEffectPrim *)func_800B3698(0x58);
    prim->dispatch = (s32 *)func_800C6B1C(3);
    prim->cmd      = p->unk10.s.cmdWord;
    prim->flags    = 0x233;

    if ((s16)p->frame >= 4) {
        prim->unk08.bytes.bgB = 0;
        prim->unk08.bytes.bgG = 0;
        prim->unk08.bytes.bgR = 0;
        prim->depth = ((s16)p->frame - 4) * 409;
        prim->flags |= 0xC0;
    }

    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(0x58);

    if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
        p->unk18.s.sizeX    = p->unk18.s.sizeX + p->unk18.s.sizeXVel;
        p->sizeY    = p->sizeY + p->sizeYVel;
        p->sizeYVel = p->sizeYVel - p->sizeYVel / 3;
        {
            u32 newFrame = p->frame + 1;
            p->frame = newFrame;
            return ((s16)newFrame > 14) << 1;
        }
    }
    return 0;
}

static s32 func_800CE158(func_800CE918_arg0 *arg0) {
    VECTOR dir;
    BattleEffectSlot *slot;
    ParticleEntry *entry;
    s32 scale;
    s32 value;
    s32 i;
    s16 newFrame;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    slot = arg0->unk20;
    if (arg0->frame == 0) {
        func_800C6DEC(slot, &arg0->unk10);
        func_800C4920(22, 0, &arg0->unk10);
        func_800C4920(23, 0, &arg0->unk10);
    }
    if (arg0->frame == 1) {
        // Putting the factor in scale before the multiply makes gcc use mult instead of shifts,
        // which the match needs.
        scale = FUNC_800CC6F0_UNK_9011;
        scale = slot->unk026 * scale >> 12;
        if (scale > 0x7FFF) {
            scale = 0x7FFF;
        }
        entry = func_800B2A84(D_800FB408, func_800CDD30);
        entry->frame = 0;
        // No instruction sets the register of i before this, so giving i a value loses the match.
        // func_800CDD30 never reads delay.
        entry->delay = i * 4; // The original reads i here without setting it.
        entry->unk10.sv = arg0->unk10;
        entry->unk10.s.posY = slot->unk024;
        entry->unk18.s.angle = rand() % 2048;
        entry->unk18.s.angVel = rand() % 20 + 120;
        entry->unk18.s.sizeX = 0;
        entry->unk18.s.sizeXVel = scale;
        entry->sizeY = 0;
        entry->sizeYVel = scale / 9;
    }
    if (arg0->frame == 1) {
        // As above, the factor goes in scale first so that gcc uses mult.
        scale = FUNC_800CC6F0_UNK_9011;
        scale = slot->unk026 * scale >> 12;
        if (scale > 0x7FFF) {
            scale = 0x7FFF;
        }
        for (i = 0; i < FUNC_800CE158_UNK_4; i++) {
            entry = func_800B2A84(D_800FB408, func_800CDF3C);
            entry->frame = 0;
            entry->delay = i * 4;
            entry->unk10.sv = arg0->unk10;
            entry->unk10.s.posY = slot->unk024;
            entry->unk10.s.cmdWord = arg0->unk1C;
            entry->unk18.s.angle = i * 300 + rand() % 300;
            entry->unk18.s.sizeX = 0;
            entry->unk18.s.sizeXVel = scale / 6;
            entry->sizeY = 0;
            entry->sizeYVel = scale / 2;
            entry->sizeYVel += rand() % (entry->sizeYVel / 3);
        }
    }
    if (arg0->frame == 1) {
        // As above, the factor goes in scale first so that gcc uses mult.
        scale = FUNC_800CC6F0_UNK_9011;
        scale = slot->unk026 * scale >> 12;
        if (scale > 0x7FFF) {
            scale = 0x7FFF;
        }
        entry = func_800B2A84(D_800FB408, func_800CDB94);
        entry->frame = 0;
        entry->unk10.sv = arg0->unk10;
        entry->unk10.s.posY = slot->unk024;
        entry->unk18.s.sizeX = scale * 2;
        entry->unk18.s.sizeXVel = entry->unk18.s.sizeX / 4;
    }
    if (arg0->frame >= 0 && arg0->frame < 3) {
        for (i = 0; i < FUNC_800CE158_UNK_20; i++) {
            entry = func_800B2A84(D_800FB408, func_800CD98C);
            entry->delay = i;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            value = rand() % 1000 + 1500;
            entry->unk10.s.posX = dir.vx * value >> 12;
            entry->unk10.s.posY = dir.vy * value >> 12;
            entry->unk10.s.posZ = dir.vz * value >> 12;
            // value held a distance above and holds a frame count from here on. Two locals lose the match.
            value = rand() % 5 + 6;
            entry->unk18.sv.vx = -entry->unk10.s.posX / value / 2;
            entry->unk18.sv.vy = -entry->unk10.s.posY / value / 2;
            entry->unk18.sv.vz = -entry->unk10.s.posZ / value / 2;
            entry->unk10.s.posX += arg0->unk10.vx;
            entry->unk10.s.posY += slot->unk024 - 800;
            entry->unk10.s.posZ += arg0->unk10.vz;
            entry->frame = value;
            entry->unk10.s.cmdWord = 5;
            entry->unk18.s.sizeXVel = value;
            entry->sizeY = rand() % 4096 + 6400;
            entry->sizeYVel = entry->sizeY / 10;
        }
    }
    newFrame = arg0->frame + 1;
    arg0->frame = newFrame;
    if (newFrame > FUNC_800CE158_UNK_30) {
        return 2;
    }
    return 0;
}

/**
 * @brief Register a particle effect with callback func_800CE158.
 *
 * Allocates an entry from D_800FB408, sets initial fields, copies
 * the source entity's word at offset 0x20, and returns 2.
 *
 * @param a0 Source entity pointer.
 * @return Always 2.
 */
s32 func_800CE77C(u8 *a0) {
    u8 *entry = func_800B2A84(D_800FB408, func_800CE158);
    *(u16 *)(entry + 0xC) = 0;
    *(u16 *)(entry + 0xE) = 0;
    *(u16 *)(entry + 0x1C) = 0x3B27;
    *(s32 *)(entry + 0x20) = *(s32 *)(a0 + 0x20);
    return 2;
}

/**
 * @brief Register a particle effect with callback func_800CE158 (variant).
 *
 * Same as func_800CE77C but with constant 0x3C67 at offset 0x1C.
 *
 * @param a0 Source entity pointer.
 * @return Always 2.
 */
s32 func_800CE7D4(u8 *a0) {
    u8 *entry = func_800B2A84(D_800FB408, func_800CE158);
    *(u16 *)(entry + 0xC) = 0;
    *(u16 *)(entry + 0xE) = 0;
    *(u16 *)(entry + 0x1C) = 0x3C67;
    *(s32 *)(entry + 0x20) = *(s32 *)(a0 + 0x20);
    return 2;
}

s32 func_800CE82C(ParticleEntry *arg0) {
    BattleSpritePrim *prim;
    void *head;

    func_800C96E4(&arg0->unk10.sv, arg0->unk18.s.sizeX, -(arg0->unk18.s.sizeX >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = func_800C94B8(5);
    prim->frame = arg0->frame;
    prim->clutRow[0] = 0x11;
    prim->flags = BATTLE_SPRITE_FLAG_KEEP_CLUT0;
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    head = func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    D_800FA5F0 = (s32)head;
    func_800B36B8(sizeof(BattleSpritePrim));

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    arg0->frame++;
    // Masking after the shift is needed for the match.
    return (prim->nextOffset >> 14) & (BATTLE_SPRITE_NEXT_UNK8000 >> 14);
}

s32 func_800CE918(func_800CE918_arg0 *arg0) {
    BattleEffectSlot *slot;
    ParticleEntry *entry;
    s16 newFrame;
    s32 count;
    s32 id;
    s32 offset;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    slot = arg0->unk20;
    if (arg0->frame == 0) {
        func_800C6DEC(slot, &arg0->unk10);
        func_800C4920(19, 0, &arg0->unk10);
        func_800C4920(20, 0, &arg0->unk10);
    }
    if ((u16)(arg0->frame - 1) < 25) {
        count = slot->unk060.mesh->skeleton->count;
        entry = func_800B2A84(D_800FB408, func_800CE82C);
        entry->frame = 0;
        id = rand() % count;
        offset = rand() % 4096;
        func_800B3960(slot, id, offset, &entry->unk10.sv);
        entry->unk18.s.sizeX = rand() % 1152 + 2560;
    }
    newFrame = arg0->frame + 1;
    arg0->frame = newFrame;
    return (newFrame > 26) << 1;
}

s32 func_800CEA7C(func_800CE918_arg0 *arg0) {
    BattleEffectSlot *slot;
    ParticleEntry *entry;
    s16 newFrame;
    s32 count;
    s32 id;
    s32 offset;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    slot = arg0->unk20;
    if (arg0->frame == 0) {
        func_800C6DEC(slot, &arg0->unk10);
        func_800C4920(19, 0, &arg0->unk10);
        func_800C4920(20, 0, &arg0->unk10);
    }
    if ((u16)(arg0->frame - 1) < 25) {
        count = slot->unk060.mesh->skeleton->count;
        entry = func_800B2A84(D_800FB408, func_800CE82C);
        entry->frame = 0;
        id = rand() % count;
        offset = rand() % 4096;
        func_800B3960(slot, id, offset, &entry->unk10.sv);
        entry->unk18.s.sizeX = (rand() % 1152 + 2560) * 2;
    }
    newFrame = arg0->frame + 1;
    arg0->frame = newFrame;
    return (newFrame > 26) << 1;
}

/**
 * @brief Empty routine — present in the original build and still called by the
 *        battle code path; the compiler emits a bare @c "jr ra" for it.
 * @note Purpose uncertain: likely a stub left where a debug or platform hook
 *       was compiled out.
 */
void func_800CEBE4(void) {
}

/**
 * @brief Store a byte value to D_800FB42C.
 *
 * @param a0 Value to store (low byte).
 */
void func_800CEBEC(s32 a0) {
    D_800FB42C = (u8)a0;
}

/**
 * @brief Update D_800FB428 using modular arithmetic.
 *
 * Computes val * 125 + 14, then stores the result modulo 32768
 * back to D_800FB428. Used as a linear congruential random number step.
 */
s32 func_800CEBF8(void) {
    s32 val = *(s32 *)D_800FB428;
    val = val * 125 + 14;
    return *(s32 *)D_800FB428 = val % 32768;
}

/**
 * @brief Wrapper for func_800CEBF8.
 */
int func_800CEC38(void) {
    return func_800CEBF8();
}

/**
 * @brief Store a word value to D_800FB428.
 *
 * @param a0 Value to store.
 */
void func_800CEC58(s32 a0) {
    *(s32 *)D_800FB428 = a0;
}

/**
 * @brief Set bit 31 of D_800F1B80 and call enableSoundReverb.
 *
 * @param a0 Argument passed through to enableSoundReverb.
 */
void func_800CEC64(s32 a0) {
    *(s32 *)D_800F1B80 |= 0x80000000;
    enableSoundReverb(a0);
}

/**
 * @brief Call func_800B34B0, then clear bit 31 of D_800F1B80.
 */
void func_800CEC94(void) {
    func_800B34B0();
    *(s32 *)D_800F1B80 &= 0x7FFFFFFF;
}

/**
 * @brief Check scratchpad status bytes and return incremented value.
 *
 * If byte at 0x1F8003BD (offset 0x2D from 0x1F800390) is not 2, returns 0.
 * If it is 2, checks byte at 0x1F8003BB (offset 0x2B): if its signed value
 * is non-negative, returns that value + 1; otherwise returns 0.
 *
 * @return Incremented scratchpad byte value, or 0.
 */
s32 func_800CECC8(void) {
    u8 *spad = (u8 *)0x1F800390;
    if ((s8)spad[0x2D] != 2) {
        return 0;
    }
    if ((s8)spad[0x2B] >= 0) {
        return (s8)spad[0x2B] + 1;
    }
    return 0;
}

/**
 * @brief Set or clear bit 4 of scratchpad control halfword at 0x1F8003AE.
 *
 * If a0 is nonzero, sets bit 4 (OR 0x10). If zero, clears bit 4 (AND ~0x10).
 *
 * @param a0 Nonzero to set, zero to clear.
 */
void func_800CED0C(s32 arg0) {
    func_800CED0C_scratch *spad;

    if (arg0 != 0) {
        spad = (func_800CED0C_scratch *)getScratchAddr(0xE4);
        spad->unk1E |= FUNC_800CED0C_FLAG_10;
    } else {
        spad = (func_800CED0C_scratch *)getScratchAddr(0xE4);
        spad->unk1E &= ~FUNC_800CED0C_FLAG_10;
    }
}

/**
 * @brief Return the word value at D_800FB448.
 *
 * @return Current value of D_800FB448.
 */
s32 func_800CED3C(void) {
    return *(s32 *)D_800FB448;
}

/**
 * @brief Return the byte value at D_800FB444.
 *
 * @return Current value of D_800FB444 (unsigned byte).
 */
s32 func_800CED4C(void) {
    return *(u8 *)D_800FB444;
}

/**
 * @brief Increment D_800FB448 counter and set D_800FB444 flag to 1.
 */
void func_800CED5C(void) {
    s32 val = *(s32 *)D_800FB448;
    val += 1;
    *(volatile s32 *)D_800FB448 = val;
    *(volatile u8 *)D_800FB444 = 1;
}

/**
 * @brief Clear D_800FB448 word and D_800FB444 byte.
 */
void func_800CED84(void) {
    *(s32 *)D_800FB448 = 0;
    *(volatile u8 *)D_800FB444 = 0;
}

#ifdef NON_MATCHING
void func_800CED9C(void) {
    func_800CED9C_scratch *spad;

    spad = (func_800CED9C_scratch *)getScratchAddr(0xE4);
    spad->unk22 = 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CED9C);
#endif

/**
 * @brief Read bit 1 from scratchpad control register at 0x1F8003AE.
 *
 * @return 1 if bit 1 is set, 0 otherwise.
 */
s32 func_800CEDA4(void) {
    return (*(u16 *)0x1F8003AE >> 1) & 1;
}

/**
 * @brief Read bit 2 from scratchpad control register at 0x1F8003AE.
 *
 * @return 1 if bit 2 is set, 0 otherwise.
 */
s32 func_800CEDBC(void) {
    return (*(u16 *)0x1F8003AE >> 2) & 1;
}

#ifdef NON_MATCHING
void func_800CEDD4(void) {
    func_800CEDD4_scratch *spad;

    spad = (func_800CEDD4_scratch *)getScratchAddr(0xE4);
    spad->unk1E = (spad->unk1E ^ BATTLE_SCRATCH_UNK1E_FLAG_UNK2) & ~BATTLE_SCRATCH_UNK1E_FLAG_UNK4;
    spad->unk22 = 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CEDD4);
#endif

#ifdef NON_MATCHING
TSPRT *func_800CEDF8(void *arg0, TSPRT *arg1, s32 arg2, s32 arg3) {
    func_800CEDF8_scratch *spad;

    spad = (func_800CEDF8_scratch *)getScratchAddr(0xE4);
    return drawIconClut(arg0, arg1, spad->unk44, arg2, arg3, spad->unk0, spad->unk46);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CEDF8);
#endif

static inline u32 func_800CEE34_unk(u32 arg0, TSPRT *arg1, s32 arg2, u32 arg3, s32 arg4) {
    u32 tag;

    setlen(arg1, 5);
    addOtTagFast(arg1, arg0, tag);
    arg0 = tag;
    arg1->clut = (arg4 << 6) + getClut(TEXT_CLUT_X, TEXT_CLUT_Y);
    arg1->drawMode = TEXT_TPAGE_PAGE1;
    setIconRGBC(arg1, ((func_800CEE34_scratch *)getScratchAddr(0xE4))->unk0);
    setIconWH(arg1, (TEXT_GLYPH_SIZE << 16) | TEXT_GLYPH_SIZE);
    *(u32 *)&arg1->x0 = arg3;
    *(u16 *)&arg1->u0 = (arg2 % TEXT_GLYPHS_PER_ROW | (arg2 / TEXT_GLYPHS_PER_ROW) << 8) * TEXT_GLYPH_SIZE;
    return arg0;
}

TSPRT *func_800CEE34(u32 *arg0, TSPRT *arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5) {
    u32 head;
    u8 *widths;
    s32 startX;
    s32 c;
    s32 val;

    if (arg4 == NULL) {
        return arg1;
    }
    widths = D_800834D8;
    getAddrNewFast(arg0, head);
    startX = arg2;
    while (1) {
        c = *arg4++;
        if (c == MSG_NEWLINE) {
            arg2 = startX;
            arg3 += DIALOG_LINE_HEIGHT;
            continue;
        }
        if (c < 0x19) {
            break;
        }
        if (c >= 0x20) {
            c -= 0x20;
        } else if (c < 0x1C) {
            c *= 0xE0;
            c += *arg4++;
            c -= 0x1520;
        }
        head = func_800CEE34_unk(head, arg1, c, (arg3 << 16) | (arg2 & 0xFFFF), arg5);
        arg1++;
        val = widths[c >> 1];
        if (c & 1) {
            val >>= 4;
        }
        val &= 0xF;
        arg2 += val;
    }
    setAddrFast(arg0, head);
    return arg1;
}

#ifdef NON_MATCHING
DR_AREA *func_800CEFA0(u32 *arg0, DR_AREA *arg1, RECT *arg2) {
    func_800CEFA0_scratch *spad;
    s32 xy;
    s32 wh;
    s32 w;
    s32 h;

    w = arg2->w;
    h = arg2->h;
    if ((u32)w < 2) {
        w = 2;
    }
    if ((u32)h < 2) {
        h = 2;
    }
    spad = (func_800CEFA0_scratch *)getScratchAddr(0xE4);
    xy = *(s32 *)&arg2->x;
    wh = *(s32 *)&arg2->w;
    *(s32 *)&arg2->w = w | (h << 16);
    *(s32 *)&arg2->x = xy + spad->unk4;
    SetDrawArea(arg1, arg2);
    addPrimFast(arg0, arg1);
    *(s32 *)&arg2->x = xy;
    *(s32 *)&arg2->w = wh;

    return arg1 + 1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CEFA0);
#endif

DR_AREA *func_800CF060(u32 *arg0, DR_AREA *arg1, RECT *arg2) {
    DR_AREA *result;
    s32 saved = *(s32 *)&arg2->w;
    *(u16 *)&arg2->w = *(u16 *)&arg2->w - 2;
    *(u16 *)&arg2->h = *(u16 *)&arg2->h - 2;
    result = func_800CEFA0(arg0, arg1, arg2);
    *(s32 *)&arg2->w = saved;
    return result;
}

void func_800CF0B0(s32 arg0, RECT *arg1, RECT *arg2) {
    s32 a;
    s32 xy;
    u32 w;
    u32 h;
    s32 scale;

    a = abs(arg0);
    if (a == 0x1000) {
        xy = *(s32 *)&arg1->x;
        w = *(u32 *)&arg1->w;
        *(s32 *)&arg2->x = xy;
        *(u32 *)&arg2->w = w;
        return;
    }
    xy = *(s32 *)&arg1->x;
    w = arg1->w;
    h = arg1->h;
    if (arg0 > 0) {
        scale = g_animCurveFadeIn[arg0 >> 6];
        scale = 64 - scale;
    } else {
        scale = g_animCurveFadeOut[a / 64];
    }
    *(s32 *)&arg2->x = xy;
    w = (scale * w) >> 6;
    h = (scale * h) >> 6;
    arg2->w = w;
    arg2->h = h;
}

#ifdef NON_MATCHING
TSPRT *func_800CF164(u32 *arg0, TSPRT *arg1, RECT *arg2, s32 arg3) {
    func_800CF164_scratch *spad;
    DR_AREA *prim;

    spad = (func_800CF164_scratch *)getScratchAddr(0xE4);
    // The window helpers take the same packet buffer through a DR_AREA pointer.
    prim = func_8002B898(arg0, (DR_AREA *)arg1, arg2, spad->unk0);
    return (TSPRT *)func_8002B8BC(arg0, prim, arg2, spad->unk0, arg3);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CF164);
#endif

#ifdef NON_MATCHING
TSPRT *func_800CF1C0(u32 *arg0, TSPRT *arg1, s32 arg2, s32 arg3) {
    func_800CF1C0_scratch *spad;
    void *prim;
    u8 bgOffset;
    s32 small;

    spad = (func_800CF1C0_scratch *)getScratchAddr(0xE4);
    prim = arg1;
    bgOffset = spad->unk23;
    func_800CF0B0(arg2, &spad->unk34, &spad->unk3C);
    small = arg2 < FUNC_800CF1C0_UNK_1000;
    if (small) {
        prim = func_800CF060(arg0, prim, &spad->unk3C);
    }
    if (arg3 != 0) {
        spad->unk46 = 0;
        spad->unk44 = arg3;
        prim = func_800CEDF8(arg0, prim, spad->unk34.x, spad->unk34.y);
    }
    prim = func_8002B898(arg0, prim, &spad->unk3C, spad->unk0);
    prim = func_8002B8BC(arg0, prim, &spad->unk34, spad->unk0, bgOffset);
    if (small) {
        prim = func_800CEFA0(arg0, prim, &spad->unk3C);
    }
    func_800D2ED4(&spad->unk3C);
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CF1C0);
#endif

#ifdef NON_MATCHING
TSPRT *func_800CF2D0(u32 *arg0, TSPRT *arg1) {
    func_800CF2D0_scratch *spad;
    DR_AREA *area;

    spad = (func_800CF2D0_scratch *)getScratchAddr(0xE4);
    area = (DR_AREA *)arg1;
    setlen(area, 2);
    area->code[0] = spad->unk8;
    area->code[1] = spad->unkC;
    addPrimFast(arg0, area);
    return (TSPRT *)(area + 1);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CF2D0);
#endif

#ifdef NON_MATCHING
TSPRT *func_800CF300(u32 *arg0, TSPRT *arg1) {
    func_800CF2D0_scratch *spad;
    DR_AREA *area;

    spad = (func_800CF2D0_scratch *)getScratchAddr(0xE4);
    area = (DR_AREA *)arg1;
    setlen(area, 2);
    area->code[0] = spad->unk8;
    // y starts at bit 10 of the word, so this moves the bottom edge up by 45 lines
    area->code[1] = spad->unkC - (45 << 10);
    addPrimFast(arg0, area);
    return (TSPRT *)(area + 1);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CF300);
#endif

#ifdef NON_MATCHING
void func_800CF33C(void) {
    func_800CF33C_scratch *spad;
    u32 value;
    s32 i;

    spad = (func_800CF33C_scratch *)getScratchAddr(0xE4);
    if (spad->unk1E & FUNC_800CF33C_FLAG_20) {
        for (i = 0; i < FUNC_800CF33C_UNK_2; i++) {
            value = spad->unk58[i].unk0;
            if ((value & 0xF) == 0) {
                spad->unk58[i].unk0 = value & ~0xF0;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CF33C);
#endif

/**
 * @brief Process frame update with optional visual effect.
 *
 * Returns early if func_8009A2E0 indicates processing is blocked.
 * Otherwise calls func_800D13CC, clears scratchpad halfword at
 * gp+0x1C, and conditionally calls func_800D5E48 if bit 6 of the
 * scratchpad status halfword at gp+0x1E is set. Always calls
 * func_800A5454.
 */
#ifdef NON_MATCHING
void func_800CF38C(void) {
    func_800CF38C_scratch *spad;

    if (func_8009A2E0() != 0) {
        return;
    }
    func_800D13CC();
    spad = (func_800CF38C_scratch *)getScratchAddr(0xE4);
    spad->unk1C = 0;
    if (spad->unk1E & FUNC_800CF38C_FLAG_40) {
        func_800D5E48();
    }
    func_800A5454();
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CF38C);
#endif

/**
 * @brief Return the word value at D_800FB434.
 *
 * @return Current value of D_800FB434.
 */
s32 func_800CF3E0(void) {
    return D_800FB434;
}

/**
 * @brief Store a word value to D_800FB438.
 *
 * @param a0 Value to store.
 */
void func_800CF3F0(DISPENV *a0) {
    D_800FB438 = a0;
}

/**
 * @brief Return the word value at D_800FB438.
 *
 * @return Current value of D_800FB438.
 */
DISPENV *func_800CF3FC(void) {
    return D_800FB438;
}

/**
 * @brief Store a word value to D_800FB43C.
 *
 * @param a0 Value to store.
 */
void func_800CF40C(DRAWENV *a0) {
    D_800FB43C = a0;
}

static DR_TWIN *func_800CF418(u32 *arg0, DR_TWIN *arg1, s32 arg2, s32 arg3) {
    DR_TWIN *twin;
    DR_OFFSET *offset;
    DR_AREA *area;

    twin = arg1;
    setlen(twin, 2);
    twin->code[0] = TEXWINDOW_OFF;
    twin->code[1] = 0;
    addPrimFast(arg0, twin);
    arg1++;

    // The three packets are the same size, so arg1 steps over each of them.
    offset = (DR_OFFSET *)arg1;
    setlen(offset, 2);
    offset->code[0] = get_ofs(arg2, arg3);
    offset->code[1] = 0;
    addPrimFast(arg0, offset);
    arg1++;

    area = (DR_AREA *)arg1;
    setlen(area, 2);
    area->code[0] = get_cs(arg2, arg3);
    area->code[1] = get_ce(arg2 + 319, arg3 + 215);
    addPrimFast(arg0, area);

    return arg1 + 1;
}

#ifdef NON_MATCHING
void func_800CF4D4(s32 arg0) {
    func_800CF4D4_scratch *spad;

    spad = (func_800CF4D4_scratch *)getScratchAddr(0xE4);
    spad->unk0 = (arg0 << 16) | (arg0 << 8) | arg0 | 0x64000000;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CF4D4);
#endif

#ifdef NON_MATCHING
DR_MOVE *func_800CF4F4(u32 *arg0, DR_MOVE *arg1, s32 arg2, s32 arg3) {
    func_800CF4F4_scratch *spad;
    s32 i;
    s32 dstX;
    s32 srcX;
    s32 dstY;

    spad = (func_800CF4F4_scratch *)getScratchAddr(0xE4);
    if (spad->unk21 != 0) {
        return arg1;
    }
    dstX = (spad->unk4 + arg2 + 0xDA) & 0xFFFF;
    srcX = arg2;
    dstY = 0xAB;
    for (i = 0; i < 3; i++) {
        setlen(arg1, arg3 > 0 ? 5 : 0);
        arg1->code[0] = 0x01000000;
        arg1->code[1] = 0x80000000;
        arg1->code[2] = (srcX & 0xFFFF) | (0xD8 << 16);
        arg1->code[3] = dstX | (dstY << 16);
        arg1->code[4] = (arg3 & 0xFFFF) | (8 << 16);
        addPrimFast(arg0 - 1, arg1);
        arg1++;
        srcX += 0x60;
        dstY += 8;
        setlen(arg1, arg3 > 0 ? 5 : 0);
        arg1->code[0] = 0x01000000;
        arg1->code[1] = 0x80000000;
        arg1->code[2] = (srcX & 0xFFFF) | (0xD8 << 16);
        arg1->code[3] = dstX | (dstY << 16);
        arg1->code[4] = (arg3 & 0xFFFF) | (7 << 16);
        addPrimFast(arg0 - 1, arg1);
        arg1++;
        srcX += 0x60;
        dstY += 7;
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CF4F4);
#endif

#ifdef NON_MATCHING
void func_800CF630(void) {
    func_800CF630_scratch *spad;
    func_800CF630_unk48 *rec;
    func_800CF630_packet *packet;
    u32 *ot;
    u32 *otEntry;
    u32 *cont;
    TSPRT *prim;
    TSPRT *clipped;
    DR_MOVE *move;
    DR_AREA *area;
    DR_TWIN *twin;
    DR_MODE *mode;
    DR_OFFSET *offset;
    s32 baseX;
    s32 baseY;
    s32 flags;
    s32 size;
    s32 pos;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 right;
    s32 bottom;
    s32 clipLeft;
    s32 clipTop;
    s32 clipRight;
    s32 clipBottom;
    s32 clipWidth;
    s32 clipHeight;
    u32 limit;
    u32 areaStart;
    u32 areaEnd;
    s32 srcX;
    s32 dstX;
    s32 dstY;
    s32 i;

    spad = (func_800CF630_scratch *)getScratchAddr(0xE4);
    baseY = spad->unk6;
    baseX = spad->unk4;
    spad->unk8 = get_cs(baseX, baseY);
    spad->unkC = get_ce(baseX + 319, baseY + 215);
    D_80102C58 = &D_800FB458[0xF00];
    D_80102C5C = D_800FB458;
    ClearOTag(D_80102C58, 11);
    ot = D_80102C58;
    move = (DR_MOVE *)&ot[11];

    if (spad->unk22 == 0 || spad->unk21 != 0) {
        for (i = 0; i < 2; i++) {
            spad->unk48[i].unk10.word &= ~0xF0;
        }
    } else {
        for (i = 0; i < 2; i++) {
            rec = &spad->unk48[i];
            if (rec->unk10.word & 0xF0) {
                setlen(move, 5);
                move->code[0] = 0x01000000;
                move->code[1] = 0x80000000;
                move->code[2] = rec->unk8;
                move->code[3] = rec->unk4;
                move->code[4] = rec->unk0;
                addPrimFast(ot, move);
                move++;
            }
        }
    }

    // Counts down because the packets are linked and laid out in this order.
    for (i = 1; i >= 0; i--) {
        rec = &spad->unk48[i];
        if (rec->unk10.bytes.unk2 != 0) {
            if (rec->unk10.word & 0xF) {
                otEntry = &ot[7];
            } else {
                otEntry = &ot[1];
            }
            size = rec->unk0;
            x = rec->unkC;
            y = rec->unkE;
            if (x < 0) {
                x = 0;
            }
            if (y < 0) {
                y = 0;
            }
            limit = 0x140 - (size & 0xFFFF);
            if (limit < (u32)x) {
                x = limit;
            }
            limit = 0xD8 - ((size >> 16) & 0xFFFF);
            if (limit < (u32)y) {
                y = limit;
            }
            pos = ((x + baseX) & 0xFFFF) | ((y + baseY) << 16);
            setlen(move, 5);
            move->code[0] = 0x01000000;
            move->code[1] = 0x80000000;
            move->code[2] = pos;
            move->code[3] = rec->unk8;
            move->code[4] = rec->unk0;
            addPrimFast(otEntry, move);
            move++;
            rec->unk4 = pos;
            rec->unk10.word = (rec->unk10.word & ~0xF0) | 0x10;
        } else {
            rec->unk10.word &= ~0xF0;
        }
    }
    prim = (TSPRT *)move;

    if (!(spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK40)) {
        func_800D0760(0, 0, 0, -1);
    }

    if (func_8009A2E0() == 0 && ((spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK1000) || !(spad->unk1E & (BATTLE_SCRATCH_UNK1E_FLAG_UNK800 | BATTLE_SCRATCH_UNK1E_FLAG_UNK1)))) {
        for (i = 0; i < 2; i++) {
            rec = &spad->unk48[i];
            if (rec->unk10.bytes.unk2 != 0) {
                flags = rec->unk10.word;
                areaStart = spad->unk8;
                areaEnd = spad->unkC;
                if (flags & 0xF) {
                    otEntry = &ot[8];
                } else {
                    otEntry = &ot[2];
                    if (spad->unk2E != 0 && (flags & 0xF0)) {
                        pos = rec->unk4;
                        size = rec->unk0;
                        clipLeft = spad->unk4;
                        clipTop = spad->unk6;
                        y = pos >> 16;
                        x = (s16)pos;
                        height = size >> 16;
                        width = (s16)size;
                        right = width - 1 + x;
                        bottom = height - 1 + y;
                        clipLeft += D_800FB420.x;
                        clipRight = clipLeft + D_800FB420.w - 1;
                        clipTop += D_800FB420.y;
                        clipBottom = clipTop + D_800FB420.h - 1;
                        clipped = prim;
                        if (x < clipRight && clipLeft < right && y < clipBottom && clipTop < bottom) {
                            if (x >= clipLeft) {
                                clipLeft = x;
                            }
                            if (y >= clipTop) {
                                clipTop = y;
                            }
                            if (clipRight >= right) {
                                clipRight = right;
                            }
                            if (clipBottom >= bottom) {
                                clipBottom = bottom;
                            }
                            clipWidth = clipRight - clipLeft + 1;
                            clipHeight = clipBottom - clipTop + 1;
                            if (clipWidth > 0 && clipHeight > 0) {
                                if (width == clipWidth && height == clipHeight) {
                                    clipped = NULL;
                                } else {
                                    pos = rec->unk4;
                                    move = (DR_MOVE *)prim;
                                    setlen(move, 5);
                                    move->code[0] = 0x01000000;
                                    move->code[1] = 0x80000000;
                                    move->code[3] = (clipLeft & 0xFFFF) | (clipTop << 16);
                                    move->code[4] = (clipWidth & 0xFFFF) | (clipHeight << 16);
                                    move->code[2] = (((clipLeft - (s16)pos) & 0xFFFF) | ((clipTop - (pos >> 16)) << 16)) + rec->unk8;
                                    addPrimFast(otEntry, move);
                                    clipped = (TSPRT *)(move + 1);
                                }
                            }
                        }
                        if (clipped == NULL) {
                            continue;
                        }
                        prim = clipped;
                    }
                }
                x = rec->unkC;
                y = rec->unkE;
                if (rec->unk10.bytes.unk3 != 0) {
                    if (rec->unk10.bytes.unk1 != 0) {
                        dstX = x;
                    } else {
                        dstX = x + 0x10;
                    }
                    spad->unk46 = 0;
                    spad->unk44 = rec->unk10.bytes.unk3 + 0x18;
                    prim = func_800CEDF8(otEntry, prim, dstX, y + 7);
                }
                spad->unk46 = 0;
                spad->unk44 = rec->unk10.bytes.unk1;
                prim = func_800CEDF8(otEntry, prim, x, y);
                spad->unk44 = rec->unk10.bytes.unk1;
                prim = func_800CEDF8(otEntry, prim, x, y);

                area = (DR_AREA *)prim;
                area->code[0] = areaStart;
                area->code[1] = areaEnd;
                setlen(area, 2);
                addPrimFast(otEntry, area);
                area++;

                twin = (DR_TWIN *)area;
                setlen(twin, 2);
                twin->code[0] = TEXWINDOW_OFF;
                twin->code[1] = 0;
                addPrimFast(otEntry, twin);
                prim = (TSPRT *)(twin + 1);
            }
            rec->unk10.bytes.unk3 = 0;
        }
    }

    if (spad->unk21 != 0) {
        move = (DR_MOVE *)prim;
        srcX = 0;
        dstX = (spad->unk4 + 0xDA) & 0xFFFF;
        for (i = 0; i < 3; i++) {
            dstY = i * 0xF + 0xAB;
            move->code[2] = dstX | (dstY << 16);
            setlen(move, 5);
            move->code[0] = 0x01000000;
            move->code[1] = 0x80000000;
            move->code[3] = (srcX & 0xFFFF) | (0xD8 << 16);
            move->code[4] = 0x60 | (8 << 16);
            addPrimFast(ot, move);
            move++;
            srcX += 0x60;
            setlen(move, 5);
            move->code[0] = 0x01000000;
            move->code[1] = 0x80000000;
            move->code[2] = dstX | ((dstY + 8) << 16);
            move->code[3] = (srcX & 0xFFFF) | (0xD8 << 16);
            move->code[4] = 0x60 | (7 << 16);
            addPrimFast(ot, move);
            move++;
            srcX += 0x60;
        }
        prim = (TSPRT *)move;
    }

    prim = func_800D60F4(&ot[3], prim);
    twin = func_800CF418(&ot[3], (DR_TWIN *)prim, baseX, baseY);
    twin = func_800CF418(ot, twin, baseX, baseY);
    spad->unk22 = 1;

    for (i = 0; i < 500; i++) {
        cont = BreakDraw();
        // BreakDraw returns -1 in place of an address when it can't stop the drawing.
        if (cont != (u32 *)-1) {
            break;
        }
    }
    if (cont == (u32 *)-1) {
        return;
    }
    if (D_800FB43C == NULL) {
        return;
    }

    waitGpuIdle();
    mode = (DR_MODE *)(twin + 1);
    offset = (DR_OFFSET *)(mode + 1);
    area = (DR_AREA *)(offset + 1);
    func_8004D440(twin);
    func_8004D3E4(mode);
    func_8004D4BC(offset);
    func_8004D474(area);
    otEntry = &ot[9];

    setlen(twin, 2);
    addPrimFast(otEntry, twin);
    packet = (func_800CF630_packet *)twin;
    packet->unk7 = 0xE1;
    twin->code[1] = 0;

    setlen(mode, 2);
    addPrimFast(otEntry, mode);
    packet = (func_800CF630_packet *)mode;
    packet->unk7 = 0xE1;
    packet->unkB = 0xE2;

    setlen(offset, 2);
    addPrimFast(otEntry, offset);
    packet = (func_800CF630_packet *)offset;
    packet->unk7 = 0xE5;
    offset->code[1] = 0;

    setlen(area, 2);
    addPrimFast(otEntry, area);
    packet = (func_800CF630_packet *)area;
    packet->unk7 = 0xE3;
    packet->unkB = 0xE4;

    ContinueDraw(ot, cont);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object16", func_800CF630);
#endif
