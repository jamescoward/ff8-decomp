#include "common.h"
#include "world.h"
#include "world/we_object6.h"
#include "world/we_object10.h"
#include "world/we_object9.h"
#include "world/we_object7.h"
#include "world/we_object5.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"
#include "world/we_object1.h"
#include "world/we_object4.h"
#include "world/we_object11.h"

extern SlotEntry D_800C5B5C[];
extern DVECTOR D_800DD6A0;
extern s32 D_800C9FD4;
s32 func_800BDA08(void);
s32 func_800B454C(s32 arg0, s32 arg1);
void func_800B6968(s32 arg0, SlotEntry *arg1);
s32 func_800BC218(s32 kind, VECTOR *trans, SVECTOR *angles);
void func_800C239C(s32 arg0, s32 arg1, void *arg2, s32 arg3);
void func_800B0EAC(s8 arg0, MATRIX *arg1, SVECTOR *arg2, SVECTOR *arg3, WorldPrimBank *arg4);

void func_800B04CC(SVECTOR *ang, MATRIX *m, u8 *flags, u8 *v) {
    SVECTOR rot;
    SVECTOR scr;
    VECTOR pos;
    s16 viewY;
    s16 viewX;
    s32 i;
    s32 j;
    s32 k;
    s32 idx;
    s32 code;
    s32 marker;
    s32 mode;
    s32 type;
    SlotEntry *slot;
    SlotEntry *slot2;
    TrackEntry *track;
    ActorRecord *actor;

    viewX = func_800A5DC8(D_800D23C0.x, D_800D23C0.y);
    SetRotMatrix(m);
    SetTransMatrix(m);
    viewY = func_800A5DC8(D_800C9868.vx, D_800C9868.vy);

    for (i = 0; i < D_800C5B50; i++) {
        slot = &D_800DBFB8[i];
        idx = slot->lookupIdx;
        code = func_800B00D8(slot->marker);
        marker = slot->marker;
        slot->unk13 = -1;
        slot->unk24 = -1;
        if ((code >= 0 && code < 10) || code == 0x80) {
            if (((D_800C4D38 >= 0 && D_800C4D38 < 10) || D_800C4D38 == 0x80) && D_800C4DC8 != 0) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            if (!(D_800C4D38 >= 0 && D_800C4D38 < 10) && D_800C4D38 != 0x80 && D_800C4D38 != 0x31) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
        }
        if (code == 0x31 && D_800C4D38 != code && D_800C5BFC == 0) {
            D_800DDB00[idx]->unk60 = 1;
            continue;
        }
        if (marker == 2) {
            type = D_800C4D68->type;
            if (type < 6) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            if (D_800D23D8[0] == 7 && (D_800C5BFC == 0 || D_800C5BFC == 5)) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
        }
        if (marker == 3) {
            mode = D_800C5BFC;
            if (mode == 4 && D_800DCABA == -1) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            if (mode == 5) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            if (D_800DC9B8[D_800DCAB9].unkE != 0) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
        }
        if (flags[0] == 1 && i == D_800C5C18) {
            continue;
        }
        if (slot->unk11 == 1) {
            slot->vec.vz = D_800D23D0 << 4;
        } else if (marker == 0x5D) {
            slot->vec.vy = D_800D23D0 << 3;
        } else if (marker == 0x60) {
            slot->vec.vy = -D_800D23D0 << 1;
        } else if (slot->unk11 == 2) {
            slot->vec.vy = D_800D23D0 << 3;
        } else if (slot->unk11 == 3) {
            slot->vec.vy += D_800D23D0 << 3;
        } else if (slot->unk11 == 4) {
            slot->vec.vx = 0x312;
            slot->vec.vz = D_800D23D0 << 3;
        }
        rot = slot->vec;
        rot.vy += func_800BC5E0(marker);
        if (D_800C5C28 == i) {
            rot.vz = func_800BC218(marker, &slot->position, &rot);
            if ((D_800C4D38 >= 0x20 && D_800C4D38 < 0x29) || D_800C4D38 == 0x84) {
                rot.vz += func_800BDA08();
            }
        }
        if (idx >= 0) {
            slot->unk24 = func_800B01A0(viewY, viewX, &slot->position, (SVECTOR *)&slot->unk1C, &slot->unk13, NULL);
            if (slot->unk24 == 0) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            D_800DDB00[idx]->unk60 = 0;
            if ((code >= 0 && code < 10) || code == 0x80) {
                type = D_800C4D64->type;
                if (type < 6) {
                    D_800DDB00[idx]->unk60 = 1;
                    continue;
                }
            }
            if ((code >= 0 && code < 10) || code == 0x80) {
                D_800C4D54 = func_800B454C(marker, idx);
            } else if (marker == 2) {
                D_800C5C38 = func_800B454C(2, idx);
            } else if (marker == 3) {
                D_800C5C3C = func_800B454C(3, idx);
            } else if (marker == 1) {
                D_800C5C40 = func_800B454C(1, idx);
            }
            if (code == 0x32) {
                scr = *(SVECTOR *)&slot->unk1C;
                scr.vy -= 0x92;
                func_800C0084(idx, &scr, 0);
            } else {
                func_800C0084(idx, (SVECTOR *)&slot->unk1C, 0);
            }
            func_800C0154(idx, &rot, 0);
            func_800C239C(idx, 0x10, &D_800DB0DC, 0);
            if (!((code >= 0 && code < 10) || code == 0x80 || (code >= 0x20 && code < 0x29) || code == 0x84 || marker == 1)) {
                if (code != 0x31 || D_800C5BFC != 4) {
                    if (marker != 3 && marker != 0x40) {
                        continue;
                    }
                }
            }
            func_800B6968(code, slot);
        } else {
            slot->unk24 = func_800B01A0(viewY, viewX, &slot->position, (SVECTOR *)&slot->unk1C, &slot->unk13, NULL);
            if (slot->unk24 == 0) {
                continue;
            }
            if (marker == 0x41 && slot->position.vy > 0x40) {
                continue;
            }
            if (marker == 0x5E) {
                if (D_800C4D98 == 0 || D_800C4D98 == 4 || D_800C4D98 == 1) {
                    continue;
                }
            }
            func_800B0EAC(marker - 0x40, m, (SVECTOR *)&slot->unk1C, &rot, D_800C9720);
            if (!((code >= 0 && code < 10) || code == 0x80 || (code >= 0x20 && code < 0x29) || code == 0x84 || marker == 1)) {
                if (marker != 3 && marker != 0x40) {
                    continue;
                }
            }
            func_800B6968(code, slot);
        }
    }

    for (i = 0; i < D_800C5B58; i++) {
        slot2 = &D_800C5B5C[i];
        slot2->unk13 = -1;
        slot2->unk24 = -1;
        slot2->unk24 = func_800B01A0(viewY, viewX, &slot2->position, (SVECTOR *)&slot2->unk1C, &slot2->unk13, NULL);
        if (slot2->unk24 != 0) {
            if (slot2->unk11 == 1) {
                slot2->vec.vz = D_800D23D0 << 4;
            } else if (slot2->unk11 == 2) {
                slot2->vec.vy = D_800D23D0 << 3;
            }
            func_800B0EAC(slot2->marker - 0x40, m, (SVECTOR *)&slot2->unk1C, &slot2->vec, D_800C9720);
        }
    }

    for (j = 0, actor = D_800DD6A8; flags[j + 2] != 0xFF && j < 2; j++, actor++) {
        track = actor->unk18;
        for (i = 0; i < actor->unk02; i++, track++) {
            if (track->targetIdx != 0 && track->status == 1) {
                if (flags[0] == 1) {
                    func_800B0EAC(func_800B0010(D_800C4D38) - 0x40, m, &track->screen, &track->unk18.sv, D_800C9720);
                } else {
                    k = 0;
                    if (i != 0) {
                        k = i != 4;
                    }
                    func_800B0EAC(D_800C5984[flags[j + 2]].unk0[k] - 0x40, m, &track->screen, &track->unk18.sv, D_800C9720);
                }
            }
        }
    }

    func_800BFCC0(D_800D244C->primList, m);
    pos.vx = D_800C9868.vx;
    pos.vy = D_800C97F4;
    pos.vz = -D_800C9868.vy;
    func_800B01A0(viewY, viewX, &pos, &scr, NULL, NULL);
    SetRotMatrix(m);
    SetTransMatrix(m);
    gte_ldv0(&scr);
    gte_rtps();
    gte_stsxy(&D_800DD6A0);
    gte_stsz(&D_800C9FD4);
    D_800C9FD4 = (D_800C9FD4 >> 2) - 0x80;
}
