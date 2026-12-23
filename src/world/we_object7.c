#include "common.h"
#include "game.h"
#include "psxsdk/libgte.h"
#include "world.h"
#include "world/script_op.h"
#include "world/we_object0.h"
#include "world/we_object1.h"
#include "world/we_object3.h"
#include "world/we_object5.h"
#include "world/we_object6.h"
#include "world/we_object7.h"
#include "world/we_object9.h"
#include "world/we_object10.h"

/* ActorRecord now lives in world.h (shared across world TUs). */

#define D_800C5C44_FIRST_INDEX 64 // D_800C5C44[0] is the entry for index 64

#define D_800C4D38_RANGE_10_COUNT 7
#define D_800C4D38_RANGE_40_COUNT 3

#define FUNC_800B3AB8_DIST_MAX 0x3FFFFF

// A code no vehicle has.
#define FUNC_800B4AA0_CODE_NONE -1

// Value of WorldObjList.actorMode
#define WORLD_FLAGS_ACTOR_MODE_FF 0xFF

static inline void func_800B3FD4_1(VECTOR *out, VECTOR *in) {
    out->vx = in->vx;
    out->vy = -in->vz;
    out->vz = in->vy;
}

static inline void func_800B893C_1(D_800DC9B8_Struct *out, VECTOR *in) {
    out->unk0 = in->vx;
    out->unk4 = in->vz;
    out->unk8 = -in->vy;
}

static inline s32 func_800B83B4_1(s32 marker) {
    s32 j;

    for (j = 0; j < D_800C5B50; j++) {
        if (marker == D_800DBFB8[j].marker) {
            return j;
        }
    }
    return -1;
}

static inline s32 func_800B674C_1(ActorRecord *arg0) {
    s32 dir;
    s32 mode;

    dir = -1;
    mode = D_800D23D8.unk2[arg0 - D_800DD6A8];
    if (mode == WORLD_FLAGS_ACTOR_MODE_FF) {
        return dir;
    }
    if (mode == 0) {
        if (arg0->unk03 == 1 || arg0->unk03 == 2) {
            if (arg0->unk1F == 1) {
                dir = 0;
            } else if (arg0->flag1E == -1) {
                if (arg0->unk1F == 0) {
                    dir = 1;
                }
            }
        }
    } else if (mode == 1) {
        if (arg0->unk03 == 1 || arg0->unk03 == 2) {
            if (arg0->unk1F == 1) {
                dir = 2;
            }
        }
    }
    return dir;
}

#define D_800C4D38_IS_RANGE_20_OR_84(x) \
    (((x) >= VEHICLE_CAR && \
      (x) <= VEHICLE_UNK28) || \
     (x) == VEHICLE_UNK84)

#define D_800C4D38_IS_ANY_STATE(x) \
    (((x) >= 0 && (x) < 10) || (x) == VEHICLE_UNK80 || \
     ((x) >= VEHICLE_TRAIN && \
      (x) < VEHICLE_TRAIN + D_800C4D38_RANGE_10_COUNT) || \
     ((x) >= VEHICLE_BOAT && \
      (x) < VEHICLE_BOAT + D_800C4D38_RANGE_40_COUNT) || \
     (x) == VEHICLE_CHOCOBO || D_800C4D38_IS_RANGE_20_OR_84(x) || \
     (x) == VEHICLE_RAGNAROK || (x) == VEHICLE_BALAMB_GARDEN)

#define D_800C4D38_IS_RANGE_0_OR_80(x) (((x) >= 0 && (x) < 10) || (x) == VEHICLE_UNK80)
#include "psxsdk/inline_c.h"
#include "world/we_object2.h"
#include "world/we_object4.h"
#include "snd_init.h"
#include "world/we_object11.h"


s32 func_800B310C(SVECTOR *arg0, s16 arg1, SlotEntry *arg2, SVECTOR *arg3) {
    SVECTOR diff;
    VECTOR sq;
    MATRIX mat;
    SVECTOR out[4];
    SVECTOR angles;
    SVECTOR vec;
    s32 rangeSq;
    s32 i;
    s32 x;
    s32 z;

    rangeSq = arg1 * arg1;
    memset(&vec, 0, 8);
    vec.vy = arg2->vec.vy;
    angles = vec;
    angles.vy += func_800BC5E0(arg2->marker);
    RotMatrix(&angles, &mat);
    gte_SetRotMatrix(&mat);
    x = arg2->unk1C.vx;
    z = arg2->unk1C.vz;
    gte_ldtr(x, 0, z);
    for (i = 0; i < 4; i++) {
        gte_ldv0(&arg3[i]);
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stsv(&out[i]);
        // The match needs these reads as (out + i)->, not out[i].
        diff.vx = (out + i)->vx - arg0->vx;
        diff.vy = (out + i)->vy - arg0->vy;
        diff.vz = (out + i)->vz - arg0->vz;
        diff.vy = 0;
        gte_ldsv(&diff);
        gte_SQR(0);
        gte_stlvnl(&sq);
        if (!(rangeSq < sq.vx + sq.vz)) {
            return 1;
        }
    }
    vec.vx = arg2->unk1C.vx - arg0->vx;
    vec.vy = arg2->unk1C.vy - arg0->vy;
    vec.vz = arg2->unk1C.vz - arg0->vz;
    func_800BE578(&vec, &angles);
    RotMatrix(&angles, &mat);
    gte_SetRotMatrix(&mat);
    x = arg0->vx;
    z = arg0->vz;
    gte_ldtr(x, 0, z);
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = arg1;
    gte_ldv0(&vec);
    gte_mvmva(1, 0, 0, 0, 0);
    gte_stsv(&vec);
    return func_800B3ED0(out, &vec) != 0;
}

s32 func_800B33D8(SVECTOR *arg0, s16 arg1, TrackEntry *arg2, SVECTOR *arg3) {
    SVECTOR diff;
    VECTOR sq;
    MATRIX mat;
    SVECTOR out[4];
    SVECTOR angles;
    SVECTOR vec;
    s32 rangeSq;
    s32 i;
    s32 x;
    s32 z;

    rangeSq = arg1 * arg1;
    memset(&vec, 0, 8);
    vec.vy = arg2->unk18.vy;
    angles = vec;
    RotMatrix(&angles, &mat);
    gte_SetRotMatrix(&mat);
    x = arg2->screen.vx;
    z = arg2->screen.vz;
    gte_ldtr(x, 0, z);
    for (i = 0; i < 4; i++) {
        gte_ldv0(&arg3[i]);
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stsv(&out[i]);
        // The match needs these reads as (out + i)->, not out[i].
        diff.vx = (out + i)->vx - arg0->vx;
        diff.vy = (out + i)->vy - arg0->vy;
        diff.vz = (out + i)->vz - arg0->vz;
        diff.vy = 0;
        gte_ldsv(&diff);
        gte_SQR(0);
        gte_stlvnl(&sq);
        if (!(rangeSq < sq.vx + sq.vz)) {
            return 1;
        }
    }
    vec.vx = arg2->screen.vx - arg0->vx;
    vec.vy = arg2->screen.vy - arg0->vy;
    vec.vz = arg2->screen.vz - arg0->vz;
    func_800BE578(&vec, &angles);
    RotMatrix(&angles, &mat);
    gte_SetRotMatrix(&mat);
    x = arg0->vx;
    z = arg0->vz;
    gte_ldtr(x, 0, z);
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = arg1;
    gte_ldv0(&vec);
    gte_mvmva(1, 0, 0, 0, 0);
    gte_stsv(&vec);
    return func_800B3ED0(out, &vec) != 0;
}

s32 func_800B368C(SVECTOR *arg0, SlotEntry *arg1, s16 arg2) {
    SVECTOR diff;
    VECTOR sq;
    SVECTOR angles;
    SVECTOR vec;
    MATRIX mat;
    s32 rangeSq;
    s32 i;
    s32 x;
    s32 z;

    rangeSq = arg2 * arg2;
    for (i = 0; i < 5; i++) {
        diff.vx = arg0[i].vx - arg1->unk1C.vx;
        diff.vy = arg0[i].vy - arg1->unk1C.vy;
        diff.vz = arg0[i].vz - arg1->unk1C.vz;
        diff.vy = 0;
        gte_ldsv(&diff);
        gte_SQR(0);
        gte_stlvnl(&sq);
        if (!(rangeSq < sq.vx + sq.vz)) {
            return 1;
        }
    }
    vec.vx = arg0[0].vx - arg1->unk1C.vx;
    vec.vy = arg0[0].vy - arg1->unk1C.vy;
    vec.vz = arg0[0].vz - arg1->unk1C.vz;
    vec.vy = 0;
    func_800BE578(&vec, &angles);
    RotMatrix(&angles, &mat);
    gte_SetRotMatrix(&mat);
    x = arg1->unk1C.vx;
    z = arg1->unk1C.vz;
    gte_ldtr(x, 0, z);
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = arg2;
    gte_ldv0(&vec);
    gte_mvmva(1, 0, 0, 0, 0);
    gte_stsv(&vec);
    return func_800B3ED0(&arg0[1], &vec) != 0;
}

/**
 * @brief Update screen-space projection and chained-target pitch/yaw for
 * each entry in @p obj.
 *
 * Two-pass: the first loop marks all entries as uninitialized (status and
 * @c unk30 set to -1). The second loop, for each entry, lazily resolves its
 * screen-space position via @c func_800B01A0; then if the entry chains to
 * a relative neighbour (@c targetIdx != 0) and is currently visible, it
 * also resolves the target's projection, computes the screen-space delta,
 * and stores pitch (atan2 of -dy / horizDist) and yaw (atan2 of -dz / dx
 * plus a 0x800 bias) back into the entry. View-space angles are computed
 * once at function entry from the global camera position vectors.
 *
 * @param obj Tracking object array header.
 */
void func_800B3868(ActorRecord *obj) {
    TrackEntry *current;
    TrackEntry *target;
    s32 viewX;
    s32 viewY;
    SVECTOR diff;
    s32 horizDist;
    s32 i;

    viewX = func_800A5DC8(D_800D23C0.x, D_800D23C0.y);
    viewY = func_800A5DC8(D_800C9868.vx, D_800C9868.vy);

    SetRotMatrix(&D_800C9838);
    SetTransMatrix(&D_800C9838);

    for (i = 0, current = obj->entries; i < obj->count; i++, current++) {
        current->status = -1;
        current->unk30 = -1;
    }

    for (i = 0, current = obj->entries; i < obj->count; i++, current++) {
        if (current->status == -1) {
            current->status = func_800B01A0(viewY, viewX, &current->pos, &current->screen, &current->unk30, &current->unk2C);
        }
        if (current->targetIdx != 0 && current->status == 1) {
            target = current + current->targetIdx;
            if (target->status == -1) {
                target->status = func_800B01A0(viewY, viewX, &target->pos, &target->screen, &target->unk30, &target->unk2C);
            }
            diff.vx = target->screen.vx - current->screen.vx;
            diff.vy = target->screen.vy - current->screen.vy;
            diff.vz = target->screen.vz - current->screen.vz;
            current->unk18.vx = 0;
            horizDist = SquareRoot0(diff.vz * diff.vz + diff.vx * diff.vx);
            current->unk18.vz = ratan2(-diff.vy, horizDist);
            current->unk18.vy = ratan2(-diff.vz, diff.vx) + 0x800;
        }
    }
}

s32 func_800B3AB8(ActorRecord *arg0, s32 arg1) {
    s32 ret = 0;
    WorldSpriteRec *recp;
    SVECTOR points[WORLD_FAN_SPRITES - 1];
    WorldSpriteRec rec;
    SVECTOR pos[WORLD_FAN_SPRITES];
    SVECTOR zero0;
    SVECTOR zero1;
    VECTOR cam;
    SVECTOR ref;
    SVECTOR ang;
    SVECTOR diff;
    SVECTOR delta;
    VECTOR sq;
    s16 unused;
    s16 height;
    TrackEntry *entry;
    s32 angle;
    s32 i;
    s32 second;
    SVECTOR *cell;
    s16 y;

    memset(&zero0, 0, sizeof(zero0));
    memset(&zero1, 0, sizeof(zero1));
    recp = &rec; // reading rec through this pointer keeps the original register allocation
    if (D_800D23D8.header[0] == 1 || D_800D23D8.header[0] == 2 || D_800D23D8.header[0] == D_800D23D8_STATE_13 || D_800C4D20 == 0 ||
        (D_800C4D38 >= VEHICLE_TRAIN && D_800C4D38 < VEHICLE_TRAIN + D_800C4D38_RANGE_10_COUNT)) {
        return 0;
    }
    cam.vx = D_800C9868.vx;
    cam.vy = D_800C9868.vz;
    cam.vz = -D_800C9868.vy;
    memset(&ref, 0, sizeof(ref));
    memset(&ang, 0, sizeof(ang));
    // The size has to be picked inside the call: with a local the argument setup moves after the branches.
    func_800A4420(&rec, &ref, &ang,
                  D_800C4D38 != VEHICLE_RAGNAROK
                      ? (!(D_800C4D38 == VEHICLE_BALAMB_GARDEN || D_800C4D38_IS_RANGE_20_OR_84(D_800C4D38)) ? 32 : 64)
                      : 256);
    func_800B5974(ConvertVehicleIdToModelId(D_800C4D38), NULL, &unused, arg1);
    angle = func_800A5DC8(D_800C9868.vx, D_800C9868.vy);
    for (i = 0; i < WORLD_FAN_SPRITES; i++) {
        func_800AC9F4(&delta, angle, recp->sprite[i].cellId);
        // The cell pointer and the (pos + i) form give the address arithmetic the match needs. pos[i] does not.
        cell = &recp->sprite[i].cell;
        (pos + i)->vx = cell->vx + delta.vx;
        (pos + i)->vy = cell->vy + delta.vy;
        (pos + i)->vz = cell->vz + delta.vz;
    }
    entry = arg0->entries;
    for (i = 0; i < arg0->count; i++, entry++) {
        if (entry->targetIdx == 0 || entry->unk30 == 0) {
            continue;
        }
        second = i != 0 && i != 4;
        if (func_800B5ADC(D_800C5984[D_800D23D8.unk2[arg0 - D_800DD6A8]][second], points,
                          &height, arg1) == 0) {
            continue;
        }
        y = entry[entry->targetIdx].screen.vy;
        if (entry[entry->targetIdx].screen.vy > entry->screen.vy) {
            y = entry->screen.vy;
        }
        if (recp->sprite[0].pos.vy < y - height - arg1) {
            continue;
        }
        diff.vx = pos[0].vx - entry->screen.vx;
        diff.vy = pos[0].vy - entry->screen.vy;
        diff.vz = pos[0].vz - entry->screen.vz;
        gte_ldsv(&diff);
        gte_SQR(0);
        gte_stlvnl(&sq);
        if (sq.vx + sq.vz > FUNC_800B3AB8_DIST_MAX) {
            continue;
        }
        if (func_800B2F5C(pos, entry, points) != 0) {
            ret = D_800C5B50;
            break;
        }
    }
    return ret;
}

s32 func_800B3ED0(SVECTOR *arg0, SVECTOR *arg1) {
    VECTOR b;
    VECTOR a;
    VECTOR mac;
    s32 i;

    a.vy = 0;
    b.vy = 0;
    for (i = 0; i < 4; i++) {
        b.vx = arg0[(i + 1) % 4].vx - arg0[i].vx;
        b.vz = arg0[(i + 1) % 4].vz - arg0[i].vz;
        a.vx = arg1->vx - arg0[i].vx;
        a.vz = arg1->vz - arg0[i].vz;
        gte_ldopv1(&a);
        gte_ldopv2(&b);
        gte_op0();
        gte_stlvnl(&mac);
        if (mac.vy > 0) {
            return 0;
        }
    }
    return 1;
}

void func_800B3FD4(Slot *slot, u8 mode) {
    s32 i;
    s32 index;
    s32 marker;
    SlotEntry *entry;
    VECTOR pos;

    for (i = 0; i < D_800C5B50; i++) {
        entry = &D_800DBFB8[i];
        marker = ConvertModelIdToVehicleId(entry->marker);
        index = -1;
        if ((marker >= 0 && marker < 10) || marker == VEHICLE_UNK80) {
            index = D_800C971C != 0;
        } else if (marker == VEHICLE_RAGNAROK) {
            index = 2;
        } else if (marker == VEHICLE_CHOCOBO) {
            index = D_800C971C != 0;
        } else if (marker == VEHICLE_BALAMB_GARDEN) {
            index = 3;
        } else if (i == D_800C5C28) {
            index = D_800C971C != 0 ? 5 : 4;
        }
        if (index >= 0) {
            func_800B3FD4_1(&pos, &entry->position);
            slot->tracks[index].trans_x = pos.vx;
            slot->tracks[index].trans_z = pos.vy;
            slot->tracks[index].trans_y = pos.vz;
            slot->tracks[index].rot_y = entry->vec.vy;
        }
    }

    index = -1;
    if ((D_800C4D38 >= 0 && D_800C4D38 < 10) || D_800C4D38 == VEHICLE_UNK80) {
        index = D_800C971C != 0;
    } else if (D_800C4D38 == VEHICLE_RAGNAROK) {
        index = 2;
    } else if (D_800C4D38 == VEHICLE_CHOCOBO) {
        index = D_800C971C != 0;
    } else if (D_800C4D38 == VEHICLE_BALAMB_GARDEN) {
        index = 3;
    } else if (D_800C4D38_IS_RANGE_20_OR_84(D_800C4D38)) {
        index = D_800C971C != 0 ? 5 : 4;
    }
    if (index >= 0) {
        slot->tracks[index].trans_x = D_800C9868.vx;
        slot->tracks[index].trans_z = D_800C9868.vy;
        slot->tracks[index].trans_y = D_800C9868.vz;
        slot->tracks[index].rot_y = D_800C9770[1].vy;
    }

    slot->unk60 = D_800D2390.tail.vy;
    if (D_800C4D38_IS_ANY_STATE(D_800C4D38)) {
        slot->unk6C.bytes.unk6C = D_800C4D3C;
    }
    slot->unk6C.bytes.unk6E = D_800C4D28 == 3 ? 0 : (u8)D_800C4D28;
    slot->scene.vehicle = D_800C4D38;
    slot->scene.param.battle.sceneLow = 0xFF;
    slot->scene.param.battle.sceneHigh = 0xFF;
    // The range test is repeated inside each branch because the match needs it.
    if (mode == 1 && D_800C4D38_IS_RANGE_20_OR_84(D_800C4D38)) {
        if (D_800C971C != 0) {
            if (D_800C4D38_IS_RANGE_20_OR_84(D_800C4D38)) {
                slot->unk63 = -1;
            }
        } else {
            if (D_800C4D38_IS_RANGE_20_OR_84(D_800C4D38)) {
                slot->unk62 = -1;
            }
        }
    }
    g_gameState.locationId = D_800D228C[func_800A5E40(D_800C9868.vx, D_800C9868.vy)];
}

static inline s32 func_800B438C_1(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg0 >= 0 && arg0 < 10) || arg0 == VEHICLE_UNK80) {
        return arg1;
    }
    if (arg0 == VEHICLE_RAGNAROK) {
        return 2;
    }
    if (arg0 == VEHICLE_BALAMB_GARDEN) {
        return 3;
    }
    if (D_800C4D38_IS_RANGE_20_OR_84(arg0)) {
        return arg2;
    }
    if (arg0 == VEHICLE_CHOCOBO) {
        return arg1;
    }
    return -1;
}

static inline void func_800B438C_2(Slot *arg0, s32 arg1) {
    if (D_800C4D38_IS_ANY_STATE(arg1)) {
        D_800C4D3C = arg0->unk6C.bytes.unk6C;
    } else {
        D_800C4D3C = 0;
    }
}

void func_800B438C(Slot *arg0, u8 arg1) {
    s32 index;
    Track *track;

    index = -1;
    if (D_800C971C != 0) {
        index = func_800B438C_1(D_800C4D38, 1, 5);
    } else {
        index = func_800B438C_1(D_800C4D38, 0, 4);
    }

    if (index >= 0) {
        track = &arg0->tracks[index];
        D_800C9868.vx = track->trans_x;
        D_800C9868.vy = track->trans_z;
        D_800C9868.vz = track->trans_y;
        D_800C9770[1].vz = 0;
        D_800C9770[1].vx = 0;
        D_800C9770[1].vy = track->rot_y;
        D_800D2390.tail.vy = arg0->unk60;
    }

    func_800B438C_2(arg0, D_800C4D38);
    D_800C4D28 = arg0->unk6C.bytes.unk6E;
}

s32 func_800B454C(s32 arg0, s32 arg1) {
    s32 moving;
    u32 marker;
    s32 vehicle;
    s32 onChocobo;
    s32 frame;
    s32 len;
    s32 state;
    LookupTarget *target;

    marker = ConvertModelIdToVehicleId(arg0);
    moving = 0;
    if (D_800CA038.vx != 0 || D_800CA038.vy != 0 || D_800CA038.vz != 0) {
        moving = 1;
    }
    vehicle = D_800C4D38;
    target = D_800DDB00[arg1];
    onChocobo = vehicle == VEHICLE_CHOCOBO;
    frame = target->field52;
    len = target->unk0C;
    state = 0;
    if (marker < 10 || marker == FUNC_800B00D8_RET_128) {
        if (!onChocobo) {
            if (moving) {
                state = D_800C4D54_STATE_1;
            } else if (D_800C4D54 != D_800C4D54_STATE_1) {
                if (D_800C5C04 >= 0) {
                    state = D_800C5C04;
                } else if (D_800C4D54 == 0 && !(func_8009CC3C() & 0xFE)) {
                    state = D_800C4D54_STATE_128;
                } else {
                    state = D_800C4D54;
                }
            }
            if (state == D_800C4D54_STATE_128 && D_800C4D54 == 0) {
                if (marker < 2) {
                    state = D_800C4D54_STATE_2;
                } else if (marker == 2) {
                    state = D_800C4D54_STATE_3;
                } else if (marker == 6) {
                    state = D_800C4D54_STATE_4;
                    if (func_8009CC3C() >= 201) {
                        state = D_800C4D54_STATE_2;
                    }
                }
            }
            if (D_800C4D54 != 0 || state != 0) {
                frame += 16;
                if (state != D_800C4D54) {
                    frame = 0;
                }
            }
            if (frame >= len) {
                if (state == D_800C4D54_STATE_1) {
                    frame %= len;
                } else if (marker < 2) {
                    if (D_800C4D54 != D_800C4D54_STATE_3) {
                        if (!(func_8009CC3C() & 0xFC)) {
                            state = D_800C4D54_STATE_3;
                            frame = 0;
                        } else {
                            frame = len - 1;
                        }
                    } else {
                        state = 0;
                        frame = 0;
                    }
                } else if (marker == 2) {
                    if (state != marker || func_8009CC3C() < 65) {
                        state = state == D_800C4D54_STATE_3
                                    ? D_800C4D54_STATE_2
                                    : (state == D_800C4D54_STATE_2 ? D_800C4D54_STATE_4 : 0);
                    }
                    frame = 0;
                } else if (marker == 6) {
                    if (state == D_800C4D54_STATE_3 || state == D_800C4D54_STATE_4) {
                        state = 0;
                        frame = 0;
                    } else if (!(func_8009CC3C() & 0xFC)) {
                        state = D_800C4D54_STATE_3;
                        frame = 0;
                    } else {
                        frame = len - 1;
                    }
                }
            }
        } else {
            state = D_800C5C04;
            if (state < 0) {
                state = D_800C4D54_STATE_6;
                if (!moving) {
                    state = D_800C4D54_STATE_5; // overwritten below, but the match needs this store
                    if (D_800C4D54 == D_800C4D54_STATE_5 && !(func_8009CC3C() & 0xFC)) {
                        state = D_800C4D54_STATE_7;
                    } else {
                        state = D_800C4D54;
                    }
                    if (state == D_800C4D54_STATE_6) {
                        state = D_800C4D54_STATE_5;
                    }
                }
            }
            if (D_800D23D8.header[0] == D_800D23D8_STATE_7) {
                frame = D_800C4D58;
            } else {
                frame += 16;
                if (state != D_800C4D54) {
                    frame = 0;
                } else if (frame >= len) {
                    if (state == D_800C4D54_STATE_7) {
                        state = D_800C4D54_STATE_5;
                        frame = 0;
                    } else if (state == D_800C4D54_STATE_4) {
                        state = 0;
                        frame = 0;
                    } else {
                        frame %= len;
                    }
                }
            }
        }
        D_800C4D58 = frame;
    } else if (arg0 == 2) {
        if (D_800D23D8.header[0] == D_800D23D8_STATE_7) {
            if (D_800C4D54 == D_800C4D54_STATE_4) {
                state = D_800C5C38_STATE_3;
                if (D_800C4D58 < len) {
                    frame = D_800C4D58;
                } else {
                    state = D_800C5C38_STATE_1;
                    frame += 16;
                    frame %= len;
                }
            }
            if (D_800C5C38 != state) {
                frame = 0;
            }
        } else if (D_800C5BFC != 0) {
            state = D_800C5C38_STATE_1;
            frame += 16;
            frame %= len;
            if (D_800C5C38 != state) {
                frame = 0;
            }
        } else {
            if (D_800C4D54 == D_800C4D54_STATE_4) {
                state = D_800C5C38_STATE_3;
            } else if (D_800C4D54 != D_800C4D54_STATE_5) {
                if (D_800C4D54 == D_800C4D54_STATE_6) {
                    state = D_800C5C38_STATE_1;
                } else if (D_800C4D54 == D_800C4D54_STATE_7) {
                    state = D_800C5C38_STATE_2;
                }
            }
            frame = D_800C4D58;
        }
    } else if (arg0 == 3) {
        state = D_800C5C3C_STATE_1;
        if (D_800DCAD8 == 0) {
            if (D_800C5C3C == 0 && !(func_8009CC3C() & 0xFE)) {
                state = D_800C5C3C_STATE_2;
            } else {
                state = D_800C5C3C;
            }
            if (state == D_800C5C3C_STATE_1) {
                state = 0;
            }
        }
        frame += 48;
        if (state != D_800C5C3C) {
            frame = 0;
        } else if (frame >= len) {
            if (state == D_800C5C3C_STATE_2) {
                state = 0;
                frame = 0;
            } else {
                frame %= len;
            }
        }
    } else if (arg0 == 1) {
        if (D_800D23D8.header[0] == D_800D23D8_STATE_5 || D_800D23D8.header[0] == D_800D23D8_STATE_6) {
            frame = D_800C4D58;
        } else {
            frame = 0;
            if (vehicle != VEHICLE_RAGNAROK) {
                frame = len - 1;
            }
        }
    }
    D_800DDB00[arg1]->field52 = frame;
    func_800C2B04(arg1, FUNC_800C2B04_ARG1_D, state, 0);
    return state;
}

#ifdef NON_MATCHING
void func_800B4AA0(void) {
    VECTOR hitPos;
    s32 hitSlot;
    s32 hitSlot2;
    s32 kind;
    s8 marker;

    D_800C5C04 = -1;
    D_800C4DC8 = 0;
    if (D_800D23D8.header[0] == 0 && (D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & WORLD_PAD_FLAG_2)) {
        if (D_800C4D38_IS_ANY_STATE(D_800C4D38) && D_800C9878 == NULL) {
            D_800C4D3C = D_800C4D3C == 0;
            if (D_800C4D38_IS_RANGE_0_OR_80(D_800C4D38) || D_800C4D38 == VEHICLE_CHOCOBO) {
                D_800C4D2C = D_800C4D2C_FLAG_40000000;
            }
            func_800B3FD4(D_800D226C, g_worldTransfer.mode);
            D_800C9762 = 1;
        }
    }
    if (((D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & WORLD_PAD_FLAG_40) &&
            D_800D23D8.header[0] == 0 && D_800C4D2C == 0 && D_800C4DBC == 0 && D_800C4D88 == -1) ||
        ((D_800C4D38 == VEHICLE_RAGNAROK || D_800C4D38 == VEHICLE_BALAMB_GARDEN) &&
            (D_800D23D8.unk66 & WORLD_OBJ_LIST_UNK66_FLAG_40))) {
        func_8009D814();
        if (D_800C4D38_IS_RANGE_0_OR_80(D_800C4D38) && D_800C4D7C >= 0 && D_800C5C24 == D_800C4D7C &&
            func_800BD09C(&D_800DBFB8[D_800C5C24], VEHICLE_RAGNAROK, D_800C4D64, D_800C97F4)) {
            func_800BD22C(&D_800DBFB8[D_800C5C24].position, &D_800DBFB8[D_800C5C24].vec, VEHICLE_RAGNAROK, 0);
            func_800A40C0();
            D_800D23D8.header[0] = D_800D23D8_STATE_6;
            D_800C4D2C = D_800C4D2C_FLAG_80000000;
            D_800C4D88 = pickAudioTransition(VEHICLE_RAGNAROK, D_800D23D8.unk6A);
            if (D_800C4D88 >= 0) {
                sndCmdC1(0, 30, 0);
            }
            D_800C4DBC = 1;
        } else if (D_800C4D38_IS_RANGE_0_OR_80(D_800C4D38) &&
                   ((D_800C4D7C >= 0 && D_800C5C28 == D_800C4D7C) ||
                       func_800B2B6C(&D_800DBFB8[D_800C5C18], &D_800DBFB8[D_800C5C28], 200) >= 0) &&
                   func_800BD09C(&D_800DBFB8[D_800C5C28], ConvertModelIdToVehicleId(D_800DBFB8[D_800C5C28].marker), D_800C4D64,
                       D_800C97F4)) {
            func_800BD22C(&D_800DBFB8[D_800C5C28].position, &D_800DBFB8[D_800C5C28].vec,
                ConvertModelIdToVehicleId(D_800DBFB8[D_800C5C28].marker), 0);
            func_800A40C0();
            D_800C4D2C = D_800C4D2C_FLAG_80000000;
            marker = D_800DBFB8[D_800C4D7C].marker;
            if ((marker >= 0x51 && marker < 0x58) || marker == 0x4A) {
                func_800BED90(NULL, NULL);
            }
            D_800C4DBC = 1;
        } else if (D_800C4D38_IS_RANGE_0_OR_80(D_800C4D38) && D_800C4D7C >= 0 &&
                   (D_800C5C30 == D_800C4D7C || D_800C5C2C == D_800C4D7C) &&
                   func_800BD09C(&D_800DBFB8[D_800C5C2C], VEHICLE_BALAMB_GARDEN, D_800C4D64, D_800C97F4)) {
            func_800BD22C(&D_800DBFB8[D_800C5C2C].position, &D_800DBFB8[D_800C5C2C].vec, VEHICLE_BALAMB_GARDEN,
                0);
            func_800A40C0();
            D_800C4D2C = D_800C4D2C_FLAG_80000000;
            D_800C4DBC = 1;
        } else if (D_800C4D38_IS_RANGE_20_OR_84(D_800C4D38) && D_800C5C18 >= 0 &&
                   !(D_800D23D8.unk67 & WORLD_OBJ_LIST_UNK67_FLAG_80)) {
            hitSlot = -1;
            kind = ConvertModelIdToVehicleId(D_800DBFB8[D_800C5C18].marker);
            if (func_800A2D50(ConvertModelIdToVehicleId(D_800DBFB8[D_800C5C28].marker), 0, &D_800C9770[1], NULL, 0, NULL)) {
                if (func_800A2D50(kind, (s16)func_800BEC1C(D_800C4D38), &D_800C9770[1], &hitPos, 0, &hitSlot)) {
                    func_800BD22C(&hitPos, &D_800C9770[1], kind, 0);
                    func_800A40C0();
                    D_800C4D2C = D_800C4D2C_FLAG_80000000;
                    func_8009D8A8(1);
                    D_800C4DBC = 1;
                } else if (func_800BEAF4(hitSlot) &&
                           func_800BD09C(&D_800DBFB8[hitSlot], ConvertModelIdToVehicleId(D_800DBFB8[hitSlot].marker), D_800C4D64,
                               D_800C97F4)) {
                    func_800BD22C(&D_800DBFB8[hitSlot].position, &D_800DBFB8[hitSlot].vec,
                        ConvertModelIdToVehicleId(D_800DBFB8[hitSlot].marker), 0);
                    func_800A40C0();
                    D_800C4D2C = D_800C4D2C_FLAG_80000000;
                    func_8009D8A8(1);
                    if (D_800C5C24 == hitSlot) {
                        D_800C4D88 = pickAudioTransition(VEHICLE_RAGNAROK, D_800D23D8.unk6A);
                        if (D_800C4D88 >= 0) {
                            sndCmdC1(0, 30, 0);
                        }
                    }
                    D_800C4DBC = 1;
                }
            }
        } else if (D_800C4D38 == VEHICLE_RAGNAROK && D_800C5C18 >= 0) {
            D_800DCAF8 = ConvertModelIdToVehicleId(D_800DBFB8[D_800C5C18].marker);
            if (func_800A2D50(D_800DCAF8, (s16)func_800BEC1C(D_800C4D38), &D_800C9770[1], &D_800DCAE8, 0, NULL) &&
                func_800A2D50(D_800C4D38, 0, &D_800C9770[1], NULL, 0, NULL)) {
                D_800C4D2C = D_800C4D2C_FLAG_80000000;
                D_800C4D88 = pickAudioTransition(VEHICLE_UNK80, D_800D23D8.unk6A);
                if (D_800C4D88 >= 0) {
                    sndCmdC1(0, 30, 0);
                }
                D_800D23D8.header[0] = D_800D23D8_STATE_5;
                D_800C4DBC = 1;
            }
        } else if (D_800C4D38 == VEHICLE_BALAMB_GARDEN && D_800C5C18 >= 0) {
            hitSlot2 = -1;
            D_800DCAF8 = ConvertModelIdToVehicleId(D_800DBFB8[D_800C5C18].marker);
            if (func_800A2D50(VEHICLE_BALAMB_GARDEN, 0, &D_800C9770[1], NULL, 0, NULL)) {
                // The original passes $s5, which it never sets (docs/port-requests.md R34). No vehicle has
                // this code, and none has the address its only caller leaves there.
                if (func_800A2D50(FUNC_800B4AA0_CODE_NONE, (s16)func_800BEC1C(D_800C4D38), &D_800C9770[1], &D_800DCAE8, 0,
                        &hitSlot2)) {
                    D_800C4D2C = D_800C4D2C_FLAG_80000000;
                    D_800D23D8.header[0] = D_800D23D8_STATE_8;
                    D_800C4DBC = 1;
                } else if (func_800BEAF4(hitSlot2) &&
                           func_800BD09C(&D_800DBFB8[hitSlot2], ConvertModelIdToVehicleId(D_800DBFB8[hitSlot2].marker),
                               D_800C4D64, D_800C97F4)) {
                    D_800DCAF8 = ConvertModelIdToVehicleId(D_800DBFB8[hitSlot2].marker);
                    D_800C4D2C = D_800C4D2C_FLAG_80000000;
                    D_800C4DBC = 1;
                    D_800DCAE8 = D_800DBFB8[hitSlot2].position;
                    D_800D23D8.header[0] = D_800D23D8_STATE_8;
                }
            }
        } else if (D_800C4D38 == VEHICLE_CHOCOBO && D_800C5C18 >= 0) {
            D_800DCAF8 = ConvertModelIdToVehicleId(D_800DBFB8[D_800C5C18].marker);
            if (func_800A2D50(D_800DCAF8, (s16)func_800BEC1C(D_800C4D38), &D_800C9770[1], &D_800DCAE8, 0, NULL) &&
                func_800A3EE4(&D_800DCAE8, D_800C9770[1].vy, 200)) {
                D_800C4D2C = D_800C4D2C_FLAG_80000000;
                D_800D23D8.header[0] = D_800D23D8_STATE_7;
                D_800C4D88 = pickAudioTransition(VEHICLE_UNK80, D_800D23D8.unk6A);
                if (D_800C4D88 >= 0) {
                    sndCmdC1(0, 30, 0);
                }
                D_800C5BFC = D_800C5BFC_STATE_1;
                D_800C4DBC = 1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object7", func_800B4AA0);
#endif

void func_800B56A0(void) {
    func_800BD180();

    if (D_800D23D8.header[0] == 5) {
        if (func_800B7C70() == 0) {
            return;
        }
        D_800C4D38 = D_800DCAF8;
        func_800A40C0();
        D_800C4D3C = D_800D226C->unk6C.bytes.unk6C;
        D_800C9868.vx = D_800DCAE8.vx;
        D_800C9868.vy = -D_800DCAE8.vz;
        D_800C9868.vz = D_800DCAE8.vy;
        worldPosToCell(&D_800DCAE8, D_800C9770);
        func_800B18B8(&D_800D23D8, &D_800C9868, D_800C9770);
    } else if (D_800D23D8.header[0] == 6) {
        func_800B76F8();
    } else if (D_800D23D8.header[0] == 7) {
        if (func_800B816C() == 0) {
            return;
        }
        D_800C4D38 = D_800DCAF8;
        func_800A40C0();
        D_800C9868.vx = D_800DCAE8.vx;
        D_800C9868.vy = -D_800DCAE8.vz;
        D_800C9868.vz = D_800DCAE8.vy;
        worldPosToCell(&D_800DCAE8, D_800C9770);
        func_800B18B8(&D_800D23D8, &D_800C9868, D_800C9770);
    } else if (D_800D23D8.header[0] == 8) {
        if (func_800B8230() == 0) {
            return;
        }
        D_800C4D38 = D_800DCAF8;
        if (D_800C4D38 == VEHICLE_RAGNAROK) {
            D_800C4D2C = D_800C4D2C_FLAG_80000000;
            D_800C9770[1] = D_800DBFB8[D_800C5C24].vec;
            D_800D23D8.header[0] = 6;
            D_800C4D88 = pickAudioTransition(VEHICLE_RAGNAROK, D_800D23D8.unk6A);
            if (D_800C4D88 >= 0) {
                sndCmdC1(0, 30, 0);
            }
        } else if (D_800C4D38_IS_RANGE_20_OR_84(D_800C4D38)) {
            D_800C4D44 = 32;
            D_800C9770[1] = D_800DBFB8[D_800C5C28].vec;
        }
        D_800C4D3C = 0;
        func_800A40C0();
        D_800C9868.vx = D_800DCAE8.vx;
        D_800C9868.vy = -D_800DCAE8.vz;
        D_800C9868.vz = D_800DCAE8.vy;
        worldPosToCell(&D_800DCAE8, D_800C9770);
        func_800B18B8(&D_800D23D8, &D_800C9868, D_800C9770);
    } else {
        func_8009F6EC();
    }
}

s32 func_800B5974(s32 arg0, s16 *arg1, s16 *arg2, s32 arg3) {
    D_800C5C44_Struct *e;
    s32 result;
    s16 x;
    s16 z;

    if (arg0 >= D_800C5C44_FIRST_INDEX) {
        e = &D_800C5C44[arg0 - D_800C5C44_FIRST_INDEX];
    } else if (arg0 == 1) {
        e = &D_800C5D44;
    } else {
        e = &D_800C5D4C;
    }

    // The fields are unsigned, but the original halves them as signed values (lhu, then sll and sra).
    if (e->unk6 == 1) {
        x = (s16)e->unk0 >> 1;
        z = (s16)e->unk2 >> 1;
        if (x < z) {
            x = z;
        }
        x = x + arg3;
        result = 1;
    } else if (e->unk6 == 2) {
        x = e->unk0;
        z = (s16)e->unk2 >> 1;
        if (x < z) {
            x = z;
        }
        x = x + arg3;
        result = 2;
    } else if (e->unk6 == 3) {
        x = (s16)e->unk0 >> 1;
        z = (s16)e->unk2 >> 1;
        if (x < z) {
            x = z;
        }
        x = x + arg3;
        result = 3;
    } else if (e->unk6 == 4) {
        x = (s16)e->unk0 >> 1;
        z = (s16)e->unk2 >> 1;
        if (x < z) {
            x = z;
        }
        x = x + arg3;
        result = 4;
    } else {
        return 0;
    }

    if (arg2 != NULL) {
        *arg2 = e->unk4;
    }
    if (arg1 != NULL) {
        *arg1 = x;
    }
    return result;
}

s32 func_800B5ADC(s32 arg0, SVECTOR *arg1, s16 *arg2, s32 arg3) {
    D_800C5C44_Struct *e;
    s32 result;
    s16 z;
    s16 x;
    s16 half_x;

    if (arg0 >= D_800C5C44_FIRST_INDEX) {
        e = &D_800C5C44[arg0 - D_800C5C44_FIRST_INDEX];
    } else if (arg0 == 1) {
        e = &D_800C5D44;
    } else {
        e = &D_800C5D4C;
    }

    /**
     * The fields are unsigned in memory but the original halves them as signed
     * values (lhu, then sll and sra), so the halving casts them to s16.
     */
    if (e->unk6 == 1) {
        result = 1;
        x = ((s16)e->unk0 >> 1) + arg3;
        z = ((s16)e->unk2 >> 1) + arg3;
        arg1[3].vx = -x;
        arg1[0].vx = -x;
        arg1[2].vx = x;
        arg1[1].vx = x;
        arg1[1].vz = z;
        arg1[0].vz = z;
        arg1[3].vz = -z;
        arg1[2].vz = -z;
    } else if (e->unk6 == 2) {
        result = 2;
        x = -(e->unk0 + arg3);
        z = ((s16)e->unk2 >> 1) + arg3;
        arg1[2].vx = -arg3;
        arg1[1].vx = -arg3;
        arg1[3].vx = x;
        arg1[0].vx = x;
        arg1[1].vz = z;
        arg1[0].vz = z;
        arg1[3].vz = -z;
        arg1[2].vz = -z;
    } else if (e->unk6 == 3) {
        result = 3;
        half_x = (s16)e->unk0 >> 1;
        x = arg3 + (half_x >> 1);
        z = ((s16)e->unk2 >> 1) + arg3;
        arg1[0].vx = -x;
        arg1[3].vx = x;
        x = half_x + arg3;
        arg1[1].vx = -x;
        arg1[2].vx = x;
        arg1[3].vz = -z;
        arg1[0].vz = -z;
        arg1[2].vz = z;
        arg1[1].vz = z;
    } else if (e->unk6 == 4) {
        result = 4;
        x = ((s16)e->unk0 >> 1) + arg3;
        z = ((s16)e->unk2 >> 1) + arg3;
        arg1[3].vx = -x;
        arg1[0].vx = -x;
        arg1[2].vx = x;
        arg1[1].vx = x;
        arg1[1].vz = z;
        arg1[0].vz = z;
        arg1[3].vz = -z;
        arg1[2].vz = -z;
    } else {
        return 0;
    }

    arg1[3].vy = 0;
    arg1[2].vy = 0;
    arg1[1].vy = 0;
    arg1[0].vy = 0;
    if (arg2 != NULL) {
        *arg2 = e->unk4;
    }
    return result;
}

void func_800B5C60(KeyframeNode *arg0, s16 arg1, MATRIX *arg2, SVECTOR *arg3,
                   SVECTOR *arg4, SVECTOR *arg5, ActorRecord *arg6) {
    KeyframeNode *node;
    KeyframeNode *next;
    s32 mode;
    s16 t;
    s16 angle;
    VECTOR va;
    MATRIX mat;
    SVECTOR angles;
    SVECTOR offset;
    SVECTOR rot;
    VECTOR vb;

    node = func_800B674C(arg0, arg1, &t, arg6);
    if (arg1 == 0 || D_800C5D58 != node) {
        func_800ACA70(&D_800DCB28, arg2);
        func_800ACBD0(&D_800DCB38, arg4);
        if (arg1 == 0) {
            D_800DCB08 = D_800DCB28;
            D_800DCB18 = D_800DCB38;
        }
    }

    angle = func_800A5DC8(D_800C9868.vx, D_800C9868.vy);

    func_800B6034(&va, node, arg6);
    mode = node->unk4;
    if (mode == KEYFRAME_NODE_UNK4_1) {
        next = node + 1;
        func_800B6034(&vb, next, arg6);
        func_800BE4D8(&vb, &va, t, &D_800DD670);
    } else if (mode == KEYFRAME_NODE_UNK4_2) {
        D_800DD670 = va;
    } else if (mode == KEYFRAME_NODE_UNK4_3) {
        func_800BE4D8(&va, &D_800DCB28, t, &D_800DD670);
    }

    func_800B63C0(&va, node, arg6);
    mode = node->unk4;
    if (mode == KEYFRAME_NODE_UNK4_1) {
        next = node + 1;
        func_800B63C0(&vb, next, arg6);
        func_800BE4D8(&vb, &va, t, &D_800DD658);
    } else if (mode == KEYFRAME_NODE_UNK4_2) {
        D_800DD658 = va;
    } else if (mode == KEYFRAME_NODE_UNK4_3) {
        func_800BE4D8(&va, &D_800DCB38, t, &D_800DD658);
    }

    func_800AC778(&D_800DD670, &D_800DD658, angle, &mat, &angles, &offset, &rot);

    if (arg2 != NULL) {
        *arg2 = mat;
    }
    if (arg3 != NULL) {
        *arg3 = angles;
    }
    if (arg5 != NULL) {
        *arg5 = offset;
    }
    if (arg4 != NULL) {
        *arg4 = rot;
    }

    D_800C5D58 = node;
    D_800DCB08 = D_800DD670;
    D_800DCB18 = D_800DD658;
}

void func_800B6034(VECTOR *arg0, KeyframeNode *arg1, ActorRecord *arg2) {
    SVECTOR angles;
    SVECTOR pos;
    SVECTOR diff;
    VECTOR vec;
    VECTOR offset;
    MATRIX mat;
    TrackEntry *dirEnd;
    TrackEntry *dirStart;
    TrackEntry *out;
    s32 index;

    index = arg1->unk2;
    if (index == KEYFRAME_NODE_UNK2_5) {
        arg0->vx = arg1->unk8;
        arg0->vy = arg1->unkC;
        arg0->vz = arg1->unk10;
        return;
    }
    if (index == KEYFRAME_NODE_UNK2_6) {
        pos.vx = D_800DCB08.vx - D_800DCB18.vx;
        pos.vy = D_800DCB08.vy - D_800DCB18.vy;
        pos.vz = D_800DCB08.vz - D_800DCB18.vz;
        angles.vx = arg1->unk8;
        angles.vy = arg1->unkC;
        angles.vz = arg1->unk10;
        RotMatrix(&angles, &mat);
        SetRotMatrix(&mat);
        // Clearing t from the last element down is needed for the match.
        mat.t[2] = 0;
        mat.t[1] = 0;
        mat.t[0] = 0;
        SetTransMatrix(&mat);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stlvnl(&vec);
        func_800B63C0(&offset, arg1, arg2);
        arg0->vx = offset.vx + vec.vx;
        arg0->vy = offset.vy + vec.vy;
        arg0->vz = offset.vz + vec.vz;
        return;
    }
    if (arg1->unk2 < KEYFRAME_NODE_UNK2_0 || arg1->unk2 > KEYFRAME_NODE_UNK2_4) {
        if (arg1->unk2 >= KEYFRAME_NODE_UNK2_12 && arg1->unk2 <= KEYFRAME_NODE_UNK2_16) {
            index -= KEYFRAME_NODE_UNK2_12;
        } else {
            index -= KEYFRAME_NODE_UNK2_7;
        }
    }
    pos.vx = arg1->unk8;
    pos.vy = arg1->unkC;
    pos.vz = arg1->unk10;
    if (arg2->flag1E == 1) {
        dirStart = arg2->entries;
        dirEnd = dirStart + arg2->count - 1;
        out = dirStart + index;
    } else {
        dirStart = arg2->entries + arg2->count - 1;
        dirEnd = arg2->entries;
        out = arg2->entries + arg2->count - index - 1;
    }
    if (arg1->unk2 >= KEYFRAME_NODE_UNK2_0 && arg1->unk2 <= KEYFRAME_NODE_UNK2_4) {
        diff.vx = dirEnd->pos.vx - dirStart->pos.vx;
        diff.vy = dirEnd->pos.vy - dirStart->pos.vy; // overwritten below, but the store is needed for the match
        diff.vz = dirEnd->pos.vz - dirStart->pos.vz;
        diff.vy = 0;
        func_800BE578(&diff, &angles);
        RotMatrix(&angles, &mat);
        SetRotMatrix(&mat);
        // Clearing t from the last element down is needed for the match.
        mat.t[2] = 0;
        mat.t[1] = 0;
        mat.t[0] = 0;
        SetTransMatrix(&mat);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stlvnl(&vec);
    } else {
        vec.vx = pos.vx;
        vec.vy = pos.vy;
        vec.vz = pos.vz;
    }
    arg0->vx = out->pos.vx + vec.vx;
    arg0->vy = out->pos.vy + vec.vy;
    arg0->vz = out->pos.vz + vec.vz;
    if (arg1->unk2 >= KEYFRAME_NODE_UNK2_12 && arg1->unk2 <= KEYFRAME_NODE_UNK2_16) {
        arg0->vy = pos.vy;
    }
}

void func_800B63C0(VECTOR *arg0, KeyframeNode *arg1, ActorRecord *arg2) {
    SVECTOR angles;
    SVECTOR pos;
    SVECTOR diff;
    MATRIX mat;
    VECTOR vec;
    VECTOR offset;
    TrackEntry *dirEnd;
    TrackEntry *dirStart;
    TrackEntry *out;
    s32 index;

    index = arg1->unk3;
    if (index == KEYFRAME_NODE_UNK3_5) {
        arg0->vx = arg1->unk14;
        arg0->vy = arg1->unk18;
        arg0->vz = arg1->unk1C;
        return;
    }
    if (index == KEYFRAME_NODE_UNK3_6) {
        pos.vx = D_800DCB18.vx - D_800DCB08.vx;
        pos.vy = D_800DCB18.vy - D_800DCB08.vy;
        pos.vz = D_800DCB18.vz - D_800DCB08.vz;
        angles.vx = arg1->unk14;
        angles.vy = arg1->unk18;
        angles.vz = arg1->unk1C;
        RotMatrix(&angles, &mat);
        SetRotMatrix(&mat);
        // Clearing t from the last element down is needed for the match.
        mat.t[2] = 0;
        mat.t[1] = 0;
        mat.t[0] = 0;
        SetTransMatrix(&mat);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stlvnl(&vec);
        func_800B6034(&offset, arg1, arg2);
        arg0->vx = offset.vx + vec.vx;
        arg0->vy = offset.vy + vec.vy;
        arg0->vz = offset.vz + vec.vz;
        return;
    }
    if (arg1->unk3 < KEYFRAME_NODE_UNK3_0 || arg1->unk3 > KEYFRAME_NODE_UNK3_4) {
        if (arg1->unk3 >= KEYFRAME_NODE_UNK3_12 && arg1->unk3 <= KEYFRAME_NODE_UNK3_16) {
            index -= KEYFRAME_NODE_UNK3_12;
        } else {
            index -= KEYFRAME_NODE_UNK3_7;
        }
    }
    pos.vx = arg1->unk14;
    pos.vy = arg1->unk18;
    pos.vz = arg1->unk1C;
    if (arg2->flag1E == 1) {
        dirStart = arg2->entries;
        dirEnd = dirStart + arg2->count - 1;
        out = dirStart + index;
    } else {
        dirStart = arg2->entries + arg2->count - 1;
        dirEnd = arg2->entries;
        out = arg2->entries + arg2->count - index - 1;
    }
    if (arg1->unk3 >= KEYFRAME_NODE_UNK3_0 && arg1->unk3 <= KEYFRAME_NODE_UNK3_4) {
        diff.vx = dirEnd->pos.vx - dirStart->pos.vx;
        diff.vy = dirEnd->pos.vy - dirStart->pos.vy; // overwritten below, but the store is needed for the match
        diff.vz = dirEnd->pos.vz - dirStart->pos.vz;
        diff.vy = 0;
        func_800BE578(&diff, &angles);
        RotMatrix(&angles, &mat);
        SetRotMatrix(&mat);
        // Clearing t from the last element down is needed for the match.
        mat.t[2] = 0;
        mat.t[1] = 0;
        mat.t[0] = 0;
        SetTransMatrix(&mat);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stlvnl(&vec);
    } else {
        vec.vx = pos.vx;
        vec.vy = pos.vy;
        vec.vz = pos.vz;
    }
    arg0->vx = out->pos.vx + vec.vx;
    arg0->vy = out->pos.vy + vec.vy;
    arg0->vz = out->pos.vz + vec.vz;
    if (arg1->unk3 >= KEYFRAME_NODE_UNK3_12 && arg1->unk3 <= KEYFRAME_NODE_UNK3_16) {
        arg0->vy = pos.vy;
    }
}

/**
 * @brief Walk a sorted @c KeyframeNode list to find the entry matching
 * an actor's current phase, optionally writing an interpolation factor.
 *
 * Reads the actor's mode byte from @c D_800D23D8 and, combined with
 * @c unk03 / @c unk1F / @c flag1E, decides whether to:
 * - skip past leading @c -2 / @c -1 sentinels (modes 0 / 2);
 * - search forward for the first keyframe with @c time @>= @p cached
 *   and write a 0x1000-scaled interpolation factor to @p out (modes -1 / 1).
 *
 * When the matching entry is a @c -2 sentinel, decrements the next
 * entry's u16 time into @c D_800C987C.
 *
 * @param list   Keyframe list head (stride 0x20).
 * @param cached Current time / progress value to interpolate against.
 * @param out    Optional output for the 0..0x1000 interpolation factor.
 * @param actor  Actor record (used to look up the mode byte).
 * @return The list pointer advanced past the matched/inserted-at node.
 */
KeyframeNode *func_800B674C(KeyframeNode *arg0, s16 arg1, s16 *arg2, ActorRecord *arg3) {
    s32 dir;
    s16 prev;
    s16 factor;

    dir = func_800B674C_1(arg3);
    if (dir >= 0 && dir != 1) {
        while (arg0->time != KEYFRAME_NODE_TIME_NEG1 && arg0->time != KEYFRAME_NODE_TIME_NEG2) {
            arg0++;
        }
        if (arg2 != NULL) {
            *arg2 = ONE;
        }
        if (arg0->time == KEYFRAME_NODE_TIME_NEG2) {
            D_800C987C = arg0[1].time - 1;
        }
    } else {
        prev = 0;
        while (arg0->time != KEYFRAME_NODE_TIME_NEG1) {
            // The match needs the subtraction: comparing the two values directly compiles to slt.
            if (arg0->time != KEYFRAME_NODE_TIME_NEG2 && arg1 - arg0->time <= 0) {
                break;
            }
            prev = arg0->time;
            arg0++;
        }
        if (arg2 != NULL) {
            if (arg0->time == KEYFRAME_NODE_TIME_NEG1) {
                *arg2 = ONE;
            } else {
                factor = ((arg1 - prev) << 12) / (arg0->time - prev);
                *arg2 = factor; // the original stores the unclamped value first
                factor = (factor < 0) ? 0 : ((factor > ONE) ? ONE : factor);
                *arg2 = factor;
            }
        }
    }
    return arg0;
}

void func_800B6968(s32 arg0, SlotEntry *arg1) {
    SVECTOR points[4];
    SVECTOR view[6];
    s32 sxy[6];
    s32 sz[6];
    MATRIX mat;
    SVECTOR rot;
    SVECTOR pos;
    POLY_FT4 *prim;
    s32 idx;
    s16 uOffset;
    s16 clutOffset;
    s32 marker;
    s32 kind;
    s32 yaw;
    s32 i;
    s32 j;
    s32 z;

    uOffset = 0;
    clutOffset = 0;
    prim = D_800C9720->ft4.base;
    idx = arg1 - D_800DBFB8;
    if (prim < D_800C9720->ft4.end - 3) {
        if (D_800C4D38_IS_RANGE_20_OR_84(arg0)) {
            uOffset = 4;
            clutOffset = 16;
        }
        if (func_800B5ADC(arg1->marker, points, NULL, 0) != 0) {
            rot = arg1->vec;
            pos = arg1->unk1C;
            marker = arg1->marker;
            kind = ConvertModelIdToVehicleId(marker);
            if ((kind >= 0 && kind < 10) || kind == VEHICLE_UNK80 || marker == SLOT_MARKER_UNK2 || marker == SLOT_MARKER_UNK3) {
                yaw = -0x800;
            } else if (D_800C4D38_IS_RANGE_20_OR_84(kind)) {
                yaw = -0x400;
            } else if (kind == VEHICLE_RAGNAROK) {
                // A jump into the shared store below, because the match needs one store of 0x800.
                goto yaw800;
            } else if (kind == VEHICLE_BALAMB_GARDEN || marker == SLOT_MARKER_UNK4F) {
                yaw = 0x400;
            } else {
                yaw = 0;
                if (marker == SLOT_MARKER_UNK50) {
                yaw800:
                    yaw = 0x800;
                }
            }
            rot.vz = 0;
            rot.vx = 0;
            rot.vy += yaw;
            RotMatrix(&rot, &mat);
            if (arg1->marker == SLOT_MARKER_UNK40 && arg1->position.vy > 64) {
                VECTOR scale = { 0xC00, 0xC00, 0xC00 };

                ScaleMatrix(&mat, &scale);
            }
            gte_SetRotMatrix(&mat);
            mat.t[0] = pos.vx;
            if ((D_800C4D38 == VEHICLE_RAGNAROK && D_800C5C24 == idx) ||
                (D_800C4D38 == VEHICLE_BALAMB_GARDEN && D_800C5C2C == idx) ||
                (D_800C4D38 == VEHICLE_CHOCOBO && D_800C5C18 == idx) ||
                (((D_800C4D38 >= 0 && D_800C4D38 < 10) || D_800C4D38 == VEHICLE_UNK80) && D_800C5C18 == idx) ||
                (D_800C4D38_IS_RANGE_20_OR_84(D_800C4D38) && D_800C5C28 == idx)) {
                mat.t[1] = D_800C97F4;
            } else {
                mat.t[1] = pos.vy;
            }
            mat.t[2] = pos.vz;
            gte_SetTransMatrix(&mat);
            for (i = 0; i < 4; i++) {
                gte_ldv0(&points[i]);
                gte_mvmva(1, 0, 0, 0, 0);
                gte_stsv(&view[i]);
            }
            view[4].vx = (view[1].vx + view[0].vx) >> 1;
            view[4].vy = (view[1].vy + view[0].vy) >> 1;
            view[4].vz = (view[1].vz + view[0].vz) >> 1;
            view[5].vx = (view[2].vx + view[3].vx) >> 1;
            view[5].vy = (view[2].vy + view[3].vy) >> 1;
            view[5].vz = (view[2].vz + view[3].vz) >> 1;
            gte_SetRotMatrix(&D_800C9838);
            gte_SetTransMatrix(&D_800C9838);
            gte_ldv3c(&view[0]);
            gte_rtpt();
            gte_stsxy3c(&sxy[0]);
            gte_stsz3c(&sz[0]);
            gte_ldv3c(&view[3]);
            gte_rtpt();
            gte_stsxy3c(&sxy[3]);
            gte_stsz3c(&sz[3]);
            for (j = 0; j < 2; j++) {
                setPolyFT4(prim);
                setSemiTrans(prim, 1);
                setRGB0(prim, 0x80, 0x80, 0x80);
                prim->u0 = prim->u2 = (uOffset + 0x370) % 64 * 4;
                prim->u1 = prim->u3 = (uOffset + 0x370) % 64 * 4 + 15;
                prim->v0 = prim->v1 = j * 8 + 0x70;
                prim->v2 = prim->v3 = j * 8 + 0x77;
                prim->tpage = getTPage(0, 2, 0x340, 0);
                prim->clut = getClut(clutOffset + 0x370, 0xE0);
                if (j == 0) {
                    *(u32 *)&prim->x0 = sxy[1];
                    *(u32 *)&prim->x1 = sxy[2];
                    *(u32 *)&prim->x2 = sxy[4];
                    *(u32 *)&prim->x3 = sxy[5];
                    z = (sz[1] < sz[2] ? (sz[1] < sz[4] ? sz[1] : sz[4]) : (sz[2] < sz[4] ? sz[2] : sz[4]));
                } else {
                    *(u32 *)&prim->x0 = sxy[4];
                    *(u32 *)&prim->x1 = sxy[5];
                    *(u32 *)&prim->x2 = sxy[0];
                    *(u32 *)&prim->x3 = sxy[3];
                    z = (sz[4] < sz[5] ? (sz[4] < sz[0] ? sz[4] : sz[0]) : (sz[5] < sz[0] ? sz[5] : sz[0]));
                }
                z >>= 2;
                if (z < 0 || z >= 0x2000) {
                    break;
                }
                addPrim(&D_800D244C->primList[z >> 1], prim);
                prim++;
            }
        }
        D_800C9720->ft4.base = prim;
    }
}

/**
 * @brief Compute a layout offset for an actor based on a 1..4 step counter.
 *
 * Looks up the actor's pair-of-mode-keys from @c D_800C5984 (indexed by
 * @c D_800D23D8[idx+2] * 2). Each key indexes into @c D_800C5C44 (8-byte
 * entries) to retrieve a halfword that is biased by 0x80. The
 * resulting two values @p a and @p b are accumulated into a step-dependent
 * sum: +a@@1, +b@@2, +0x10+b@@3, +0x10+a@@4.
 *
 * @param idx Actor index into @c D_800DD6A8.
 * @param count Step counter (1..4); negative/zero returns 0.
 * @return Accumulated layout offset in pixels.
 */
s32 func_800B7080(s32 idx, s32 count) {
    s32 i = idx;
    ActorRecord *e;
    D_800C5C44_Struct *cmds;
    u8 *pairs;
    u8 *modes;
    u8 *pair;
    s32 a, b;
    s32 result;
    s32 one = 1;
    s32 first_index = D_800C5C44_FIRST_INDEX; // with the constant itself gcc folds the index math and the match breaks

    e = &D_800DD6A8[i];
    if (e->flag1E != -1) {
        count = e->count - (count + one);
    }

    cmds  = D_800C5C44;
    pairs = D_800C5984;
    modes = &D_800D23D8;

    pair = &pairs[modes[i + 2] * 2];
    a = cmds[pair[0] - first_index].unk0 - 0x80;
    b = cmds[pair[1] - first_index].unk0 - 0x80;

    result = 0;
    if (count > 0) {
        result = (s16)a + 0x10;
    }
    if (count >= 2) {
        result += (s16)b;
    }
    if (count >= 3) {
        result += 0x10 + (s16)b;
    }
    if (count >= 4) {
        result += 0x10 + (s16)a;
    }
    return result;
}

/** @brief Reset 23 global state variables for the field engine. */
void func_800B7178(void) {
    D_800C5B50 = 0;
    D_800C5B54 = 0;
    D_800C5B58 = 4;
    D_800C5C18 = -1;
    D_800C5C1C = -1;
    D_800C5C20 = -1;
    D_800C5C24 = -1;
    D_800C5C28 = -1;
    D_800C5C2C = -1;
    D_800C5C30 = -1;
    D_800C5C38 = 0;
    D_800C5C3C = 0;
    D_800C5C40 = 0;
    D_800C5D54 = 0;
    D_800C5924 = 0;
    D_800C5BFC = 0;
    D_800C4D98 = 0;
    D_800C4D70 = 0;
    D_800C4D9C = 0;
    D_800C97A4 = -1;
    D_800C4DC0 = 0;
    D_800C4DC4 = 1;
    D_800C4DC8 = 0;
}

void func_800B7240(s32 v) {
    u8 *base;
    s32 *list;
    s32 count;
    s32 idx;

    D_800C987C = 0;
    D_800C9878 = NULL;
    // Each branch repeats the lookup and count; a shared path does not generate the same code.
    if (D_800D23D8.header[0] == 1 || D_800D23D8.header[0] == 2) {
        base = D_800C976C;
        list = (s32 *)(base + ((s32 *)base)[v]);
        for (count = 0; list[count] != 0; count++);
        if (count != 0) {
            D_800C9878 = (KeyframeNode *)(base + list[func_8009CC3C() % count]); // the list holds byte offsets into the keyframe file
        }
    } else if (D_800D23D8.header[0] == 3 || D_800D23D8.header[0] == 4) {
        base = D_800C976C;
        idx = v;
        if (idx == 64) {
            idx = 0;
        } else if (idx == 65) {
            idx = 14;
        } else if (idx == 66) {
            idx = 1;
        } else if (idx == 67) {
            idx = 15;
        }
        list = (s32 *)(base + ((s32 *)base)[idx]);
        for (count = 0; list[count] != 0; count++);
        if (count != 0) {
            D_800C9878 = (KeyframeNode *)(base + list[func_8009CC3C() % count]); // the list holds byte offsets into the keyframe file
        }
    }
}

void func_800B73A4(ActorRecord *arg0) {
    SVECTOR diff;
    VECTOR sq;
    VECTOR *pts;
    TrackEntry *entry;
    s32 idx;
    s32 dist;
    s32 i;
    s8 mode;

    pts = arg0->unk0C;
    mode = arg0->flag1E;
    entry = arg0->entries;
    // Walking a pointer instead of indexing arg0->unk18 is needed for the match.
    for (i = 0; i < arg0->count; i++, entry++) {
        if (mode == 1) {
            idx = entry->prevHalf;
        } else {
            idx = (arg0->unk01 - 1) - entry->prevHalf;
        }
        diff.vx = pts[idx + mode].vx - pts[idx].vx;
        diff.vy = pts[idx + mode].vy - pts[idx].vy;
        diff.vz = pts[idx + mode].vz - pts[idx].vz;
        gte_ldsv(&diff);
        gte_SQR(0);
        gte_stlvnl(&sq);
        dist = SquareRoot0(sq.vx + sq.vy + sq.vz) - entry->prevWord;
        entry->currWord = dist;
        entry->prevWord = dist;
        entry->prevHalf = entry->currHalf = arg0->unk01 - entry->prevHalf - 2;
        arg0->unk1F = arg0->unk00 - arg0->unk1F;
    }
    arg0->flag1E = -arg0->flag1E;
}

void func_800B7530(ActorRecord *arg0) {
    TrackEntry *entry;
    s32 bestUnk20;
    TrackEntry *best;
    s32 bestUnk28;
    s32 winningUnk28;
    s32 i;
    s32 zero; // the store needs the zero in a register for the match

    // All four loops walk a pointer instead of indexing arg0->unk18, because no indexed form matches.
    bestUnk20 = 0;
    bestUnk28 = 0;
    best = arg0->entries;
    for (i = 0, entry = arg0->entries; i < arg0->count; i++, entry++) {
        if (bestUnk28 < entry->prevHalf) {
            bestUnk28 = entry->prevHalf;
            bestUnk20 = entry->prevWord;
            best = entry;
        } else if (bestUnk28 == entry->prevHalf && bestUnk20 < entry->prevWord) {
            bestUnk20 = entry->prevWord;
            best = entry;
        }
    }

    winningUnk28 = best->prevHalf;
    for (i = 0, zero = 0, entry = arg0->entries; i < arg0->count; i++, entry++) {
        entry->prevHalf = winningUnk28;
        entry->prevWord = zero;
    }

    for (i = 0, entry = arg0->entries; i < arg0->count; i++, entry++) {
        entry->prevWord += func_800B7080(arg0 - D_800DD6A8, i);
        func_800AEB58(entry, arg0);
    }

    for (i = 0, entry = arg0->entries; i < arg0->count; i++, entry++) {
        entry->currHalf = entry->prevHalf;
        entry->currWord = entry->prevWord;
    }
}

void func_800B76F8(void) {
    s16 view[4];
    s16 endView[4];
    s32 *timer;
    s32 value;
    s32 clamped;
    s32 delta;
    s32 target;
    s32 i;

    if (D_800C4D2C < 0) {
        target = D_800C97F4 + ((-0xE00 - D_800C97F4) >> 1);
        D_800C4D2C = 0x137;
        D_800DCB48 = 0;
        D_800DCB4C = (target - D_800C9870.word) / 60;
        D_800DCB50 = (func_8009FF0C(50, D_800C4D3C) - D_800C9730) / 60;
        D_800DCB52 = (func_800A009C(50, D_800C4D3C) - D_800C4D30) / 20;
        D_800DCB54 = getAngleDelta(func_800A0000(50, D_800C4D3C, target), D_800D2390.tail.vx) / 20;
        func_8009FF70(50, D_800C4D3C, view);
        D_800DCB56 = (view[2] - D_800D2390.head.vz) / 20;
        for (i = 0; i < 5; i++) {
            D_800DCB58[i] = func_800AC370(i, 20, 1);
        }
        for (i = 0; i < 4; i++) {
            D_800DCB68[i] = func_800AC3EC(i, 20, 1);
        }
        D_800C4D40 = 0;
        D_800C4D44 = 120;
        D_800C4D2C ^= D_800C4D2C_FLAG_4;
        delta = getAngleDelta(D_800DBFB8[D_800C5C24].vec.vy, D_800D2390.tail.vy);
        if (delta > 0) {
            D_800DCB4E = ABS(delta) / 40;
        } else {
            D_800DCB4E = -ABS(delta) / 40;
        }
        D_800C4D58 = 319;
    }
    if (D_800DCB48 < 41) {
        D_800D2390.tail.vy += D_800DCB4E;
        timer = &D_800C4D58;
        value = *timer - 8;
        *timer = value;
        if (value >= 0) {
            if (value < 320) {
                clamped = value;
            } else {
                clamped = 319;
            }
        } else {
            clamped = 0;
        }
        *timer = clamped;
        D_800C5924 = 1;
    } else {
        D_800C4D58 = 0;
        D_800C5924 = 0;
        D_800D2390.tail.vx += D_800DCB54;
        D_800D2390.head.vz += D_800DCB56;
        D_800C4D30 += D_800DCB52;
        D_800D2390.tail.vy = D_800DBFB8[D_800C5C24].vec.vy;
        for (i = 0; i < 5; i++) {
            D_800C53B8[i] += D_800DCB58[i];
        }
        for (i = 0; i < 4; i++) {
            D_800C53EC[i] += D_800DCB68[i];
        }
    }
    D_800C9730 += D_800DCB50;
    D_800DBFB8[D_800C5C24].position.vy += D_800DCB4C;
    D_800DCB48++;
    if (D_800DCB48 >= 61) {
        D_800C4D2C = 0;
        D_800D23D8.header[0] = 0;
        D_800C4D30 = func_800A009C(50, D_800C4D3C);
        D_800C9730 = func_8009FF0C(50, D_800C4D3C);
        D_800D2390.tail.vx = func_800A0000(50, D_800C4D3C, D_800DBFB8[D_800C5C24].position.vy);
        func_8009FF70(50, D_800C4D3C, endView);
        D_800D2390.head.vz = endView[2];
    }
    func_800B3FD4_1(&D_800C9868, &D_800DBFB8[D_800C5C24].position);
    worldPosToCell(&D_800DBFB8[D_800C5C24].position, D_800C9770);
    D_800C9770[1] = D_800DBFB8[D_800C5C24].vec;
    SetGeomScreen(D_800C9730);
}

s32 func_800B7C70(void) {
    s16 view[3];
    s32 *timer;
    s32 value;
    s32 clamped;
    s32 delta;
    s32 result;
    s32 i;
    s32 mode;

    mode = D_800D226C->unk6C.bytes.unk6C;
    result = 0;
    if (D_800C4D2C < 0) {
        D_800C4D2C = 0x137;
        D_800DCB48 = 0;
        D_800DCB4C = (D_800C97F4 - D_800C9870.word) / 60;
        D_800DCB50 = (func_8009FF0C(0x80, mode) - D_800C9730) / 60;
        D_800DCB52 = (func_800A009C(0x80, mode) - D_800C4D30) / 60;
        D_800DCB54 = getAngleDelta(func_800A0000(0x80, mode, D_800C97F4), D_800D2390.tail.vx) / 60;
        func_8009FF70(0x80, mode, view);
        D_800DCB56 = (view[2] - D_800D2390.head.vz) / 60;
        for (i = 0; i < 5; i++) {
            D_800DCB58[i] = func_800AC370(i, 60, 0);
        }
        for (i = 0; i < 4; i++) {
            D_800DCB68[i] = func_800AC3EC(i, 60, 0);
        }
        D_800C4D40 = 0;
        D_800C4D44 = 16;
        D_800C4D2C ^= D_800C4D2C_FLAG_4;
        delta = getAngleDelta(D_800DBFB8[D_800C5C24].vec.vy, D_800D2390.tail.vy);
        if (delta > 0) {
            D_800DCB4E = ABS(delta) / 60;
        } else {
            D_800DCB4E = -ABS(delta) / 60;
        }
        D_800C4D58 = 0;
    }
    D_800D2390.tail.vy += D_800DCB4E;
    timer = &D_800C4D58;
    value = *timer + 8;
    *timer = value;
    if (value >= 0) {
        if (value < 320) {
            clamped = value;
        } else {
            clamped = 319;
        }
    } else {
        clamped = 0;
    }
    *timer = clamped;
    D_800C9730 += D_800DCB50;
    D_800D2390.tail.vx += D_800DCB54;
    D_800D2390.head.vz += D_800DCB56;
    D_800C4D30 += D_800DCB52;
    D_800DBFB8[D_800C5C24].position.vy += D_800DCB4C;
    for (i = 0; i < 5; i++) {
        D_800C53B8[i] += D_800DCB58[i];
    }
    for (i = 0; i < 4; i++) {
        D_800C53EC[i] += D_800DCB68[i];
    }
    D_800DCB48++;
    if (D_800DCB48 >= 61) {
        result = 1;
        D_800C4D2C = 0;
        D_800D23D8.header[0] = 0;
        D_800C5C04 = 0;
        D_800C4D58 = 0;
    }
    func_800B3FD4_1(&D_800C9868, &D_800DBFB8[D_800C5C24].position);
    worldPosToCell(&D_800DBFB8[D_800C5C24].position, D_800C9770);
    D_800C9770[1] = D_800DBFB8[D_800C5C24].vec;
    SetGeomScreen(D_800C9730);
    return result;
}

s32 func_800B816C(void) {
    s32 *timer;
    s32 value;
    s32 clamped;
    s32 result;

    result = 0;
    if (D_800C4D2C < 0) {
        D_800C4D2C = 4;
        D_800DCB48 = 0;
        D_800C4D40 = 0;
        D_800C4D44 = 16;
        D_800C5C04 = 4;
        D_800C4D2C = 0;
        D_800C4D58 = 0;
    }

    timer = &D_800C4D58;
    value = *timer + 12;
    *timer = value;
    if (value >= 0) {
        if (value < 800) {
            clamped = value;
        } else {
            clamped = 799;
        }
    } else {
        clamped = 0;
    }
    *timer = clamped;

    D_800DCB48++;
    if (D_800DCB48 >= 64) {
        result = 1;
        D_800C4D2C = 0;
        D_800D23D8.header[0] = 0;
        D_800C5C04 = 0;
        D_800C4D58 = 0;
    }
    return result;
}

s32 func_800B8230(void) {
    s32 count;
    s32 result;

    result = 0;
    if (D_800C4D2C < 0) {
        D_800C4D2C = 4;
        D_800DCB48 = 0;
        D_800C4D40 = 0;
        D_800C4D44 = 16;
        D_800C4D2C = 0;
        D_800DCB4C = (D_800C97F4 - D_800C9870.word) / 30;
    }
    D_800DBFB8[D_800C5C2C].position.vy += D_800DCB4C;
    count = D_800DCB48 + 1;
    D_800DCB48 = count;
    if (count >= 31) {
        result = 1;
        D_800D23D8.header[0] = 0;
        D_800C5C04 = 0;
        D_800C4D2C = 0;
        D_800C4D58 = 0;
    }
    D_800C9868.vx = D_800DBFB8[D_800C5C2C].position.vx;
    D_800C9868.vy = -D_800DBFB8[D_800C5C2C].position.vz;
    D_800C9868.vz = D_800DBFB8[D_800C5C2C].position.vy;
    worldPosToCell(&D_800DBFB8[D_800C5C2C].position, D_800C9770);
    D_800C9770[1] = D_800DBFB8[D_800C5C2C].vec;
    return result;
}

void func_800B83B4(WorldObjList *worldObjList) {
    s32 i;
    s32 index;
    s32 marker;
    s32 id;
    D_800C96FC_Struct *entries;
    SlotEntry *slot;

    entries = D_800C96FC;
    for (i = 0; i < 2; i++) {
        // The pointer form is needed for the match.
        id = *(worldObjList->unk6B + i);
        if (id == 0) {
            continue;
        }
        func_8009D840(i);
        if (entries[id].unkA == 0x30) {
            index = func_800B83B4_1(0x40);
            slot = &D_800DBFB8[index];
            slot->position.vx = entries[id].unk0;
            slot->position.vy = entries[id].unk8;
            slot->position.vz = entries[id].unk4;
            slot->vec.vy = entries[id].unkB;

            index = func_800B83B4_1(0x41);
            slot = &D_800DBFB8[index];
            slot->position.vx = entries[id].unk0;
            slot->position.vy = entries[id].unk8;
            slot->position.vz = entries[id].unk4;
            slot->vec.vy = entries[id].unkB;
        } else {
            marker = ConvertVehicleIdToModelId(entries[id].unkA);
            index = func_800B83B4_1(marker);
            slot = &D_800DBFB8[index];
            slot->position.vx = entries[id].unk0;
            slot->position.vy = entries[id].unk8;
            slot->position.vz = entries[id].unk4;
            slot->vec.vy = entries[id].unkB;
        }
    }
}



/**
 * @brief Walk the cmd-stream at @c D_800C96C8 (variant for object slot 1).
 *
 * Mirrors @c func_800BC46C but with a richer opcode set: in addition to
 * end / link / store, dispatches a number of side-effect opcodes (call
 * wrappers, bit ops on the @c D_800D226C slot, scene/inventory pokes).
 *
 * @param out  Output halfword captured by 0xFF08 (returns 1) or 0xFF2B (returns 3).
 * @return     1 if 0xFF08 fired, 3 if 0xFF2B fired, 0 otherwise.
 */
s32 func_800B85DC(s16 *out) {
    ScriptOp *op;
    s32 result;

    result = 0;
    op = func_800AF004(D_800C96C8, 1);

    if (op != 0) {
        while (1) {
            if (op->op == SCRIPT_OP_CODE_END) break;

            if (op->op == SCRIPT_OP_CODE_GOTO) {
                op = (ScriptOp *)&D_800C96C8[op->param];
                continue;
            } else if (op->op == SCRIPT_OP_CODE_WARP_TO_FIELD) {
                *out = op->param;
                result = 1;
                break;
            } else if (op->op == SCRIPT_OP_CODE_START_BATTLE) {
                *out = op->param;
                result = 3;
                break;
            } else if (op->op == SCRIPT_OP_CODE_SHOW_TEXT_BOX) {
                s8 lo = op->param;
                u8 hi = op->param >> 8;
                func_8009B358(lo, hi, 0);
            } else if (op->op == SCRIPT_OP_CODE_SET_WORLD_MAP_STATE) {
                D_800D23D8.header[0] = (u8)op->param;
            } else if (op->op == SCRIPT_OP_CODE_SET_BIT_FLAG) {
                u8 enable = op->param >> 8;
                s8 bitPos = op->param;
                if (enable) {
                    SET_FLAG(D_800D226C->flags, bitPos);
                } else {
                    CLEAR_FLAG(D_800D226C->flags, bitPos);
                }
            } else if (op->op == SCRIPT_OP_CODE_SHOW_CHOICE_BOX) {
                s8 lo = op->param;
                s8 hi = op->param >> 8;
                func_8009B550(lo, hi, 0, 1, 2, 1, 2);
            } else if (op->op == SCRIPT_OP_CODE_SET_SCRIPT_VAR) {
                u8 byteIdx = op->param;
                u8 byteVal = op->param >> 8;
                if (byteIdx < 2) {
                    D_800D226C->bytes[(s8)byteIdx] = byteVal;
                }
            } else if (op->op == SCRIPT_OP_CODE_CLOSE_TEXT_BOX) {
                func_8009D8A8(op->param);
            } else if (op->op == SCRIPT_OP_CODE_CONSUME_INPUT) {
                D_800C4DBC = 1;
            } else if (op->op == SCRIPT_OP_CODE_ADD_ITEM) {
                s8 lo = op->param;
                u8 hi = op->param >> 8;
                addItemToInventory(lo, hi);
            }
            op++;
        }
    }
    return result;
}

void func_800B881C(void) {
    D_800DC9B8_Struct rec;
    GlyphQuery query;
    VECTOR unused; // the stack layout only matches with it
    D_800DC9B8_Struct *p;
    WorldBlockPolygon *desc;
    s32 type;
    s32 i;

    p = &rec;
    D_800DCAB8 = 3;
    D_800DCAB9 = 0;
    D_800DCAD8 = 0;
    // The first three fields are stored through p: writing them directly to rec
    // lets gcc forward them into query and drop three instructions. Writing the
    // other fields through p changes the registers gcc allocates for rec and query.
    p->unk0 = D_800C9868.vx;
    p->unk4 = D_800C9868.vz;
    p->unk8 = -D_800C9868.vy;
    rec.unkC = D_800C9770[1].vy;
    D_800DCABA = -1;
    query.pos.vx = rec.unk0;
    query.pos.vy = rec.unk4;
    query.pos.vz = rec.unk8;
    query.buf.angle = worldPosToCell(&query.pos, &query.buf.proj);
    desc = glyphAt(&query, NULL);
    type = desc->groundType;
    rec.unkE = type < 6;
    for (i = 0; i < 16; i++) {
        D_800DC9B8[i] = rec;
    }
    D_800DCAC8 = rec;
}

void func_800B893C(void) {
    D_800DC9B8_Struct rec;
    GlyphQuery query;
    s32 i;

    if (D_800C5BFC != 0) {
        i = D_800C5C1C;
        rec.unk0 = D_800DBFB8[i].position.vx;
        rec.unk4 = D_800DBFB8[i].position.vy;
        rec.unk8 = D_800DBFB8[i].position.vz;
        rec.unkC = D_800DBFB8[i].vec.vy;
        rec.unkE = D_800C4D68->groundType < 6;
    } else {
        func_800B893C_1(&rec, &D_800C9868);
        rec.unkC = D_800C9770[1].vy;
        rec.unkE = D_800C4D64->groundType < 6;
    }

    if (rec.unk0 != D_800DCAC8.unk0 || rec.unk8 != D_800DCAC8.unk8) {
        D_800DC9B8[D_800DCAB8] = rec;
        D_800DCAB8 = (D_800DCAB8 + 1) & 0xF;
    }
    D_800DCAD8 = 0;
    if (D_800C5C20 >= 0) {
        if ((D_800C4D38 == VEHICLE_CHOCOBO || D_800C5BFC != 0) &&
            (D_800DCAB9 != ((D_800DCAB8 + 0xD) & 0xF) ||
             (D_800C5BFC == 4 && D_800DCAB8 != D_800DCAB9))) {
            if (D_800C4D50 == 0 || D_800DCAB9 == ((D_800DCAB8 + 0x11) & 0xF)) {
                D_800DCAB9 = (D_800DCAB9 + 1) & 0xF;
            }
            D_800DCAD8 = 1;
        }
        if (D_800C5C20 >= 0) {
            D_800DBFB8[D_800C5C20].position.vx = (D_800DC9B8 + D_800DCAB9)->unk0;
            D_800DBFB8[D_800C5C20].position.vy = (D_800DC9B8 + D_800DCAB9)->unk4;
            D_800DBFB8[D_800C5C20].position.vz = (D_800DC9B8 + D_800DCAB9)->unk8;
            if (D_800DBFB8[D_800C5C20].position.vy >= 0x41) {
                D_800DBFB8[D_800C5C20].position.vy = 0x40;
            }
            query.pos = D_800DBFB8[D_800C5C20].position;
            query.buf.angle = worldPosToCell(&query.pos, &query.buf.proj);
            D_800C4D6C = glyphAt(&query, NULL);
            D_800DBFB8[D_800C5C20].vec.vy = D_800DC9B8[D_800DCAB9].unkC;
        }
    }
    D_800DCAC8 = rec;
}


