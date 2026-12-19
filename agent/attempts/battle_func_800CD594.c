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

extern u8 D_800FB408[];
extern u8 D_800FA5F8[];

s32 func_800CCB54(ParticleEntry *p);
s32 func_800CCCB8(ParticleEntry *p);
s32 func_800CD1C0(ParticleEntry *p);
s32 func_800CD35C(ParticleEntry *p);

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[8];
    /** 0x20 */ BattleEffectSlot *unk20;
} func_800CD594_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_800CD594_entry;

s32 func_800CD594(func_800CD594_arg0 *arg0) {
    BattleEffectSlot *slot;
    ParticleEntry *entry;
    func_800CD594_entry *child;
    s16 size2;
    s32 size;
    s32 angle;
    s32 newFrame;
    s32 i;
    s32 j;
    s32 k;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    slot = arg0->unk20;
    if ((s16)arg0->unkC == 0) {
        func_800C6DEC(slot, &arg0->unk10);
        func_800C4920(7, 0, &arg0->unk10);
        func_800C4920(8, 0, &arg0->unk10);
    }

    if (arg0->unkC > 0 && arg0->unkC < 21 && (arg0->unkC & 3) == 1) {
        size = 0x1D94;
        size = (slot->unk026 * size) >> 12;
        if (size > 0x7FFF) {
            size = 0x7FFF;
        }
        entry = func_800B2A84(D_800FB408, func_800CD35C);
        entry->frame = 0;
        *(SVECTOR *)&entry->posX = arg0->unk10;
        entry->posY = slot->unk024;
        entry->angle = rand() % 2048;
        entry->angVel = rand() % 10 + 80;
        if (arg0->unkE & 1) {
            entry->angVel = -entry->angVel;
        }
        entry->sizeX = size;
        entry->sizeY = 0;
        entry->sizeYVel = size / 2;
        entry->sizeXVel = size / 5;
        arg0->unkE++;
    }

    if ((s16)arg0->unkC == 1) {
        size = 0x2333;
        size = (slot->unk026 * size) >> 12;
        if (size > 0x7FFF) {
            size = 0x7FFF;
        }
        entry = func_800B2A84(D_800FB408, func_800CD1C0);
        entry->frame = 0;
        *(SVECTOR *)&entry->posX = arg0->unk10;
        entry->posY = slot->unk024;
        entry->sizeX = size * 2;
        entry->sizeXVel = entry->sizeX / 4;
    }

    if ((s16)arg0->unkC == 1) {
        size = (slot->unk026 * 0x52D) >> 11;
        angle = rand() % 2048;
        for (i = 0; i < 5; i++) {
            child = func_800B2A84(D_800FB408, func_800CCCB8);
            child->unkC = 0;
            child->unkE = rand() % 6;
            child->unk10 = arg0->unk10;
            child->unk10.vy = slot->unk024 - 500;
            child->unk10.pad = -38;
            child->unk20 = angle + i * 0x333;
            child->unk22 = size;
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 100; k++) {
                    if ((u8 *)child == &D_800FA5F8[k * sizeof(ParticleEntry)]) {
                        break;
                    }
                }
                child = func_800B2A84(D_800FB408, func_800CCB54);
                child->unkE = j;
                child->unk10.pad = -1;
                child->unk18.pad = -1;
                child->unkC = 0;
                child->unk20 = k;
            }
        }
    }

    newFrame = arg0->unkC + 1;
    arg0->unkC = newFrame;
    return ((s16)newFrame > 30) * 2;
}
