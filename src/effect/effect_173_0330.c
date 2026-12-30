/**
 * @file effect_173_0330.c
 * @brief Ice Breath
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_173_0330.h"
#include "effect/lib/emit_mode.h"
#include "effect/lib/fill.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ s32 unk8[1]; // byte offsets from the start of the model, one per mesh
} func_801A0434_model;

typedef struct {
    /** 0x0 */ func_801A0434_model *unk0;
} func_801A0434_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u32 *unk8;
    /** 0x0C */ SVECTOR *unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ VECTOR unk18;
} func_801A0434_arg2;

#define FUNC_801A0434_ARG2_UNK8_FLAG_10000000 0x10000000

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801A0BE0_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801A0BE0_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A0BE0_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801A0BE0_colour *colour;
    func_801A0BE0_depth *depth;
    func_801A0BE0_anim *anim;
} func_801A0BE0_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A0BE0_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801A0BE0_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801A0BE0_depthKey *depth;
    func_801A0BE0_animKey *anim;
} func_801A0BE0_table;

// The packet is a POLY_GT3, but its colours and each pair of texture coordinates are written as one
// word, which the SDK's separate fields can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ u32 unk24;
} func_801A1210_packet;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s32 unk1C[64];
} D_801E815C_Node; /* 0x11C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ VECTOR unk30;
} func_801A20D8_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
    /** 0x68 */ VECTOR unk68;
    /** 0x78 */ VECTOR unk78;
} func_801A3040_work;

extern BattleSpriteAnim D_801E4738;
extern BattleSpriteAnim D_801E48E4;
extern BattleSpriteAnim D_801E4A90;
extern s32 D_801E4D0C[];
extern s32 D_801E56FC[];
extern EffectPoseModel D_801E7AC0;
extern u8 D_801E7D70[];
extern u8 D_801E7E4C[];
extern s32 D_801E80D0[4];
extern s32 D_801E80E0[4];
extern u32 D_801E80F0[];
extern s32 *D_801E8130[5];
extern D_801E8144_entry *D_801E8144[5];
extern u32 D_801E8158[1];
extern func_800B2A84_List D_801E815C;
extern void *D_801E8FD0;
extern SVECTOR D_801E8FD4;
extern SVECTOR D_801E8FDC;
extern SVECTOR D_801E8FE4;
extern VECTOR D_801E8FFC;
extern VECTOR D_801E900C;
extern s32 D_801E903C;

#define FUNC_801A0968_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A0968_arg1;

#define FUNC_801A0900_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A0900_arg1;

void func_801A0330(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A0434(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    // EffectPartFn fixes the parameter types, but the pose state starts with a pointer to the
    // model, and the request starts with a position instead of a pointer to a matrix.
    func_801A0434_arg0 *pose = (func_801A0434_arg0 *)arg0;
    func_801A0434_arg2 *req = (func_801A0434_arg2 *)arg2;
    BattleEffectPrim *prim;
    func_801A0434_model *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    VECTOR scale;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    model = pose->unk0;
    anim = (EffectVertexAnim *)((u8 *)model + model->unk8[arg1->mesh]);
    prim->dispatch = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else {
        // The match needs anim read back from the primitive here.
        func_801A0330((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unkC);
        prim->unk04 = (s32 *)req->unkC;
    }
    if (req->unk16 != 0) {
        arg1->rot[0] += req->unk10;
        arg1->rot[1] += req->unk12;
        arg1->rot[2] += req->unk14;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    m.t[0] = req->unk0.vx + arg1->pos[0];
    m.t[1] = req->unk0.vy + arg1->pos[1];
    m.t[2] = req->unk0.vz + arg1->pos[2];
    if (req->unk8[arg1->index] & FUNC_801A0434_ARG2_UNK8_FLAG_10000000) {
        ApplyMatrixLV(&D_800F02C8, (VECTOR *)m.t, (VECTOR *)m.t);
        m.t[0] += D_800F02C8.t[0];
        m.t[1] += D_800F02C8.t[1];
        m.t[2] += D_800F02C8.t[2];
    } else {
        CompMatrix(&D_800F02C8, &m, &m);
    }
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    if (req->unk18.pad != 0) {
        ScaleMatrix(&m, &req->unk18);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = (u16)req->unk8[arg1->index] | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    D_801E8FD0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E8FD0);
    func_800B36B8(sizeof(BattleEffectPrim));
}

static void func_801A0780(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
    EffectPoseParts *parts;
    EffectPosePart *part;
    s32 *offset;
    s32 *slot;
    s32 count;
    s32 flags;
    s32 i;

    effectFillWords(arg1, 0, arg2 >> 2);
    arg1[0] = (s32)arg0;
    slot = arg1 + 2;
    parts = (EffectPoseParts *)((u8 *)arg0 + arg0->partsOffset);
    count = parts->count;
    offset = parts->offsets;
    for (i = 0; i < count; i++) {
        part = (EffectPosePart *)((u8 *)parts + *offset++);
        flags = part->flags;
        if (flags & EFFECT_POSE_ACC0) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL0) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY0) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC1) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL1) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY1) {
            slot += 3;
        }
        if (flags & (EFFECT_POSE_SCALE_KEY | EFFECT_POSE_SCALE_VEL |
                     EFFECT_POSE_SCALE_ACC)) {
            slot[2] = ONE << 16;
            slot[1] = ONE << 16;
            slot[0] = ONE << 16;
        }
        if (flags & EFFECT_POSE_SCALE_ACC) {
            slot += 9;
        } else if (flags & EFFECT_POSE_SCALE_VEL) {
            slot += 6;
        } else if (flags & EFFECT_POSE_SCALE_KEY) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC3) {
            slot += 6;
        } else if (flags & EFFECT_POSE_VEL3) {
            slot += 4;
        } else if (flags & EFFECT_POSE_KEY3) {
            slot += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ANIM) {
            slot += 4;
        }
    }
}

static void func_801A0900(s32 arg0, func_801A0900_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A0900_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_801A0968(s32 arg0, func_801A0968_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A0968_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

static s32 *func_801A09D0(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        if (arg0 & (EFFECT_POSE_KEY0 | EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
            pos = arg3;
            goto emit;
        }
    } else {
        if (arg0 & EFFECT_POSE_ACC0) {
            vel = arg3 + 3;
            acc = arg3 + 6;
            vel[0] += acc[0];
            vel[1] += acc[1];
            vel[2] += acc[2];
            goto move;
        }
        if (arg0 & EFFECT_POSE_VEL0) {
            vel = arg3 + 3;
move:
            arg3[0] += vel[0];
            arg3[1] += vel[1];
            arg3[2] += vel[2];
            pos = arg3;
            goto emit;
        }
        if (arg0 & EFFECT_POSE_KEY0) {
            pos = arg3;
emit:
            arg5[0] = pos[0] >> 16;
            arg5[1] = pos[1] >> 16;
            arg5[2] = pos[2] >> 16;
        }
    }
    if (arg0 & EFFECT_POSE_KEY0) {
        func_801A0968(arg4, (func_801A0968_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801A0968(arg4, (func_801A0968_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801A0968(arg4, (func_801A0968_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801A0BE0(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801A0BE0_table depthTab;
    func_801A0BE0_table animTab;
    u8 *entry;
    func_801A0BE0_slot slot;
    s16 *vel;
    s16 *acc;
    u16 *rgb;
    u16 frame;
    s32 count;
    s32 frames;
    u32 flags;
    s32 depthKey;
    s32 animKey;
    s32 level;
    s32 value;
    s32 limit;
    s32 i;

    parts = (EffectPoseParts *)((u8 *)arg0[0] + ((EffectPoseModel *)arg0[0])->partsOffset);
    frames = parts->unk004;
    if (arg0[1] >= frames) {
        return 0;
    }
    offset = parts->offsets;
    slot.word = arg0 + 2;
    count = parts->count;
    for (i = 0; i < count; i++) {
        effectFillWords((s32 *)&part, 0, sizeof(part) / sizeof(s32));
        entry = (u8 *)parts + *offset++;
        part.index = i;
        part.scale[2] = ONE;
        part.scale[1] = ONE;
        part.scale[0] = ONE;
        cursor = (s32 *)entry;
        part.unk004 = *cursor++;
        part.mesh = (u8)part.unk004;
        flags = *cursor++;
        slot.word = func_801A09D0(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801A09D0(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801A09D0(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_800EEC5C & BATTLE_STATE_UNK001) {
            if (flags & (EFFECT_POSE_KEY3 | EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
                rgb = slot.colour->unk0;
                goto emit;
            }
        } else {
            if (flags & EFFECT_POSE_ACC3) {
                vel = slot.colour->unk8;
                acc = slot.colour->unk10;
                vel[0] += acc[0];
                vel[1] += acc[1];
                vel[2] += acc[2];
                goto ramp;
            }
            if (flags & EFFECT_POSE_VEL3) {
                vel = slot.colour->unk8;
ramp:
                rgb = slot.colour->unk0;
                level = rgb[0] + vel[0];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[0] = level;
                level = rgb[1] + vel[1];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[1] = level;
                level = rgb[2] + vel[2];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[2] = level;
                goto emit;
            }
            if (flags & EFFECT_POSE_KEY3) {
                rgb = slot.colour->unk0;
emit:
                part.colour.r = rgb[0] >> 8;
                part.colour.g = rgb[1] >> 8;
                part.colour.b = rgb[2] >> 8;
                part.colour.cd = 0;
            }
        }
        if (flags & EFFECT_POSE_KEY3) {
            func_801A0900(arg0[1], (func_801A0900_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801A0900(arg0[1], (func_801A0900_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801A0900(arg0[1], (func_801A0900_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
                slot.depth->unk4 += slot.depth->unk8;
                slot.depth->unk0 += slot.depth->unk4;
                if (slot.depth->unk0 < 0) {
                    slot.depth->unk0 = 0;
                } else {

                    limit = ONE << 16;
                    if (slot.depth->unk0 > limit) {
                        slot.depth->unk0 = limit;
                    }
                }
            }
            depthTab.word = (s32 *)(entry + *cursor++);

            depthKey = *depthTab.word;
            while (depthKey < arg0[1]) {
                if (depthKey == FUNC_801A0900_END) {

                    goto noDepthKey;
                }
                depthTab.depth++;
                depthKey = depthTab.depth->unk0;
            }
            if (depthKey == arg0[1]) {
                depthTab.word = depthTab.depth->unk4;
                value = *depthTab.word++;
                *slot.word++ = value;
                part.depth = value >> 16;
                *slot.word++ = depthTab.word[0];
                *slot.word++ = depthTab.word[1];
            } else {
noDepthKey:
                part.depth = slot.depth->unk0 >> 16;
                slot.depth++;
            }
        }
        if (flags & EFFECT_POSE_ANIM) {
            if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
                slot.anim->unk8 += slot.anim->unkC;
                slot.anim->unk4 += slot.anim->unk8;
                if (slot.anim->unk4 < 0) {
                    slot.anim->unk4 = 0;
                } else {
                    limit = ONE << 16;
                    if (slot.anim->unk4 > limit) {
                        slot.anim->unk4 = limit;
                    }
                }
            }
            animTab.word = (s32 *)(entry + *cursor++);
            animKey = *animTab.word;
            while (animKey < arg0[1]) {
                if (animKey == FUNC_801A0900_END) {
                    goto noAnimKey;
                }
                animTab.anim++;
                animKey = animTab.anim->unk0;
            }
            if (animKey == arg0[1]) {
                animTab.half = animTab.anim->unk4;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameA = frame;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameB = frame;
                value = *animTab.word++;
                *slot.word++ = value;
                part.weight = value >> 16;
                *slot.word++ = animTab.word[0];
                *slot.word++ = animTab.word[1];
            } else {
noAnimKey:
                part.frameA = *slot.half++;
                part.frameB = *slot.half++;
                part.weight = *slot.word >> 16;
                slot.word += 3;
            }
        }
        arg1(arg0, &part, arg2);
    }
    if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static POLY_GT3 *func_801A1210(func_801A1210_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3) {
    func_801A1210_packet *prim;
    EffectEmitGouraudTexTri *rec;
    s32 count; // declared before i, which the match needs
    s32 i;
    D_801E8144_entry *entry;
    s32 *data;
    s32 *verts;
    s32 limit;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitGouraudTexTri records
    rec = (EffectEmitGouraudTexTri *)(data + 1);
    limit = arg0->unk20;
    // the indices into verts count words, but each one points at an SVECTOR
    verts = arg0->unk4;
    prim = (func_801A1210_packet *)arg3;
    for (i = 0; i < count; i++, rec++, entry++) {
        if (entry->unk8.pad >= 0) {
            if (entry->unk0.pad < limit) {
                arg0->unk64 = entry->unk0;
                arg0->unk40 = *(SVECTOR *)&verts[rec->idx0];
                arg0->unk40.vx -= arg0->unk64.vx;
                arg0->unk40.vy -= arg0->unk64.vy;
                arg0->unk40.vz -= arg0->unk64.vz;
                arg0->unk48 = *(SVECTOR *)&verts[rec->idx1];
                arg0->unk48.vx -= arg0->unk64.vx;
                arg0->unk48.vy -= arg0->unk64.vy;
                arg0->unk48.vz -= arg0->unk64.vz;
                arg0->unk50 = *(SVECTOR *)&verts[(u16)rec->idx2uv2];
                arg0->unk50.vx -= arg0->unk64.vx;
                arg0->unk50.vy -= arg0->unk64.vy;
                arg0->unk50.vz -= arg0->unk64.vz;
                arg0->unk8C.t[0] = arg0->unk64.vx + entry->unk8.vx;
                arg0->unk8C.t[1] = arg0->unk64.vy + entry->unk8.vy;
                arg0->unk8C.t[2] = arg0->unk64.vz + entry->unk8.vz;
                arg0->unkC = entry->unk8.pad != 0 ? entry->unk8.pad << 8 : -ONE;
                if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                    entry->unk8.vx += entry->unk10.vx;
                    entry->unk8.vy += entry->unk10.vy;
                    entry->unk8.vz += entry->unk10.vz;
                    entry->unk10.vx -= entry->unk10.vx >> 4;
                    entry->unk10.vy -= entry->unk10.vy >> 4;
                    entry->unk10.vz -= entry->unk10.vz >> 4;
                    entry->unk18 += entry->unk1A;
                    entry->unk1C += entry->unk1E;
                    entry->unk8.pad++;
                    if (entry->unk8.pad >= 16) {
                        entry->unk8.pad = -1;
                    }
                }
                arg0->unk64.vx = entry->unk18;
                arg0->unk64.vy = 0;
                arg0->unk64.vz = entry->unk1C;
                RotMatrix(&arg0->unk64, &arg0->unk8C);
                CompMatrix(&arg0->unk6C, &arg0->unk8C, &arg0->unk8C);
                gte_SetRotMatrix(&arg0->unk8C);
                gte_SetTransMatrix(&arg0->unk8C);
            } else {
                arg0->unk40 = *(SVECTOR *)&verts[rec->idx0];
                arg0->unk48 = *(SVECTOR *)&verts[rec->idx1];
                arg0->unk50 = *(SVECTOR *)&verts[(u16)rec->idx2uv2];
                gte_SetRotMatrix(&arg0->unk6C);
                gte_SetTransMatrix(&arg0->unk6C);
                arg0->unkC = 0;
            }
            gte_ldv3(&arg0->unk40, &arg0->unk48, &arg0->unk50);
            gte_rtpt();
            setlen(prim, 9);
            prim->unk4 = rec->colour0;
            prim->unkC = rec->uv0;
            prim->unk18 = rec->uv1;
            prim->unk24 = rec->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_nclip();
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 != 0 && (arg0->unk30 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->unk8, &prim->unk14, &prim->unk20);
                    gte_avsz3();
                    gte_stotz(&arg0->unk38);
                    gte_ldrgb3(&rec->colour1, &rec->colour2, &prim->unk4);
                    gte_lddp(arg0->unkC);
                    gte_dpct();
                    gte_strgb3(&prim->unk10, &prim->unk1C, &prim->unk4);
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
    return (POLY_GT3 *)prim;
}

static POLY_GT3 *func_801A1878(func_801A1210_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3) {
    s32 *data;
    s32 *cursor;
    POLY_GT3 *end;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]); // data[0] is an offset in bytes
    gte_SetFarColor(arg0->unk8.cv.r, arg0->unk8.cv.g, arg0->unk8.cv.b);
    arg0->unk28 = D_801E8144[arg0->unk24];
    arg0->unk2C += 6;
    end = func_801A1210(arg0, arg1, arg2, arg3);
    arg0->unk24 = arg3 != end;
    return end;
}

#ifdef NON_MATCHING
POLY_GT3 *func_801A1924(func_801A1210_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3) {
    func_801A1210_packet *prim;
    EffectEmitGouraudTexTri *rec;
    s32 count; // declared before i, which the match needs
    s32 i;
    D_801E8144_entry *entry;
    s32 *data;
    s32 *verts;
    s32 limit;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitGouraudTexTri records
    rec = (EffectEmitGouraudTexTri *)(data + 1);
    limit = arg0->unk20;
    // the indices into verts count words, but each one points at an SVECTOR
    verts = arg0->unk4;
    prim = (func_801A1210_packet *)arg3;
    for (i = 0; i < count; i++, rec++, entry++) {
        if (entry->unk0.pad < limit || limit >= 12) {
            arg0->unk40 = *(SVECTOR *)&verts[rec->idx0];
            arg0->unk48 = *(SVECTOR *)&verts[rec->idx1];
            arg0->unk50 = *(SVECTOR *)&verts[(u16)rec->idx2uv2];
            gte_SetRotMatrix(&arg0->unk6C);
            gte_SetTransMatrix(&arg0->unk6C);
            arg0->unkC = 0;
            gte_ldv3(&arg0->unk40, &arg0->unk48, &arg0->unk50);
            gte_rtpt();
            setlen(prim, 9);
            prim->unk4 = rec->colour0;
            prim->unkC = rec->uv0;
            prim->unk18 = rec->uv1;
            prim->unk24 = rec->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_nclip();
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 != 0 && (arg0->unk30 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->unk8, &prim->unk14, &prim->unk20);
                    gte_avsz3();
                    gte_stotz(&arg0->unk38);
                    gte_ldrgb3(&rec->colour1, &rec->colour2, &prim->unk4);
                    gte_lddp(arg0->unkC);
                    gte_dpct();
                    gte_strgb3(&prim->unk10, &prim->unk1C, &prim->unk4);
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
    return (POLY_GT3 *)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1924);
#endif

static POLY_GT3 *func_801A1C80(func_801A1210_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3) {
    s32 *data;
    s32 *cursor;
    POLY_GT3 *end;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]); // data[0] is an offset in bytes
    gte_SetFarColor(arg0->unk8.cv.r, arg0->unk8.cv.g, arg0->unk8.cv.b);
    arg0->unk28 = D_801E8144[arg0->unk24];
    arg0->unk2C += 6;
    end = func_801A1924(arg0, arg1, arg2, arg3);
    arg0->unk24 = arg3 != end;
    return end;
}

static void func_801A1D2C(func_801A1210_arg0 *arg0, s32 *arg1, s32 arg2) {
    s32 count;
    EffectEmitGouraudTexTri *rec;
    s32 i;
    D_801E8144_entry *entry;
    SVECTOR *vert;
    s32 *data;
    s32 random;
    s32 x;
    s32 y;
    s32 z;
    s32 scaled;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitGouraudTexTri records
    rec = (EffectEmitGouraudTexTri *)(data + 1);
    for (i = 0; i < count; i++, rec++, entry++) {
        // the indices count words, but each one points at an SVECTOR
        vert = (SVECTOR *)&arg1[rec->idx0];
        x = vert->vx;
        y = vert->vy;
        z = vert->vz;
        vert = (SVECTOR *)&arg1[rec->idx1];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        vert = (SVECTOR *)&arg1[(u16)rec->idx2uv2];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        random = rand();
        x /= 3;
        y /= 3;
        z /= 3;
        arg0->unk58.vx = x;
        arg0->unk58.vy = y;
        arg0->unk58.vz = z + arg2;
        scaled = SquareRoot0(VectorNormalSS(&arg0->unk58, &arg0->unk58)) - arg2;
        entry->unk0.vx = x;
        entry->unk0.vy = y;
        entry->unk0.vz = z;
        entry->unk8.pad = 0;
        entry->unk8.vz = 0;
        entry->unk8.vy = 0;
        entry->unk8.vx = 0;
        entry->unk0.pad = scaled / 525;
        // reusing x for this value is needed for the match
        x = random % 170 + 90;
        entry->unk10.vx = (x * arg0->unk58.vx) >> 12;
        entry->unk10.vy = (x * arg0->unk58.vy) >> 12;
        entry->unk10.vz = (x * arg0->unk58.vz) >> 12;
        entry->unk18 = 0;
        entry->unk1A = (random & 7) * 16;
        entry->unk1C = 0;
        entry->unk1E = random & 0x38;
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
}

static void func_801A1FC0(func_801A1210_arg0 *arg0) {
    s32 *data;
    s32 *cursor;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]); // data[0] is an offset in bytes
    arg0->unk28 = D_801E8144[arg0->unk24];
    arg0->unk2C += 6;
    func_801A1D2C(arg0, arg0->unk4, D_801E903C);
}

static s32 func_801A2034(D_801E815C_Node *arg0) {
    func_801A0434_arg2 req;

    req.unk0 = arg0->unk10;
    req.unk8 = D_801E8158;
    req.unkC = (SVECTOR *)(D_801E8FCC + 0x1C700);
    req.unk10 = req.unk12 = 0;
    req.unk14 = arg0->unk1A;
    req.unk16 = 1;
    req.unk18.vx = req.unk18.vy = req.unk18.vz = arg0->unk18;
    req.unk18.pad = 1;
    return (func_801A0BE0(arg0->unk1C, func_801A0434, (EffectDrawRequest *)&req) == 0) * 2;
}

static s32 func_801A20D8(D_801E8FBC_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A20D8_work *work;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801A20D8_work));
    prim->anim = &D_801E4A90;
    prim->flags = 0;
    work->unk8 = D_801E8FD4;
    for (i = 0; i < D_801E904C_COUNT; i++) {
        if (D_801E904C[i].unk0 & D_801E904C_UNK0_FLAG_1) {
            prim->frame = D_801E904C[i].unk4;
            work->unk0.vx = 0;
            work->unk0.vy = 0;
            work->unk0.vz = D_801E904C[i].unk10.vx;
            work->unk30.vx = D_801E904C[i].unk8.vx;
            work->unk30.vy = D_801E904C[i].unk8.vy;
            work->unk30.vz = D_801E904C[i].unk8.vz;
            func_800C6F88(D_801E904C[i].unk8.pad, &work->unk10, &work->unk30);
            ApplyMatrixSV(&work->unk10, &work->unk0, &work->unk0);
            work->unk0.vx += work->unk8.vx;
            work->unk0.vy += work->unk8.vy;
            work->unk0.vz += work->unk8.vz;
            func_800C96E4(&work->unk0, D_801E904C[i].unk6, -(D_801E904C[i].unk6 >> 4));
            D_801E8FD0 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E8FD0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E904C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E904C[i].unk0 = 0;
                } else {
                    D_801E904C[i].unk8.pad += D_801E904C[i].unk10.pad;
                    D_801E904C[i].unk10.vx -= D_801E904C[i].unk10.vy;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A20D8_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 13) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801E904C_COUNT; j++) {
                if (D_801E904C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E904C_COUNT) {
                break;
            }
            D_801E904C[j].unk0 = D_801E904C_UNK0_FLAG_1;
            D_801E904C[j].unk4 = 0;
            D_801E904C[j].unk6 = rand() % 1536 + 0x600;
            D_801E904C[j].unk8.vx = rand() % 4096 - 0x800;
            D_801E904C[j].unk8.vy = rand() % 4096 - 0x800;
            D_801E904C[j].unk8.vz = rand() % 4096 - 0x800;
            VectorNormalSS(&D_801E904C[j].unk8, &D_801E904C[j].unk8);
            D_801E904C[j].unk8.pad = rand() % 4096;
            D_801E904C[j].unk10.vx = rand() % 1200 + 400;
            D_801E904C[j].unk10.vy = D_801E904C[j].unk10.vx / (rand() % 14 + 18);
            D_801E904C[j].unk10.pad = rand() % 50 + 25;
        }
    }
    if (++arg0->unkC < 36) {
        return 0;
    }
    for (i = 0; i < D_801E904C_COUNT; i++) {
        if (D_801E904C[i].unk0 & D_801E904C_UNK0_FLAG_1) {
            D_801E904C[i].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801A25AC(D_801E8FBC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        rot.vx = 0;
        rot.vy = arg0->unk18;
        rot.vz = arg0->unk1A;
        RotMatrixYXZ(&rot, &m);
        m.t[0] = arg0->unk10.vx;
        m.t[1] = arg0->unk10.vy;
        m.t[2] = arg0->unk10.vz;
        scale.vx = scale.vy = scale.vz = arg0->unk1C;
        ScaleMatrix(&m, &scale);
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801E4D0C;
        prim->unk08.word = 0;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        if (arg0->unkC >= 12) {
            prim->depth = (arg0->unkC - 12) << 10;
            prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        }
        D_801E8FD0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E8FD0);
        func_800B36B8(sizeof(BattleEffectPrim));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 20;
        return ++arg0->unkC > 15 ? 2 : 0;
    }
    return 0;
}

static s32 func_801A277C(D_801E8FBC_Node *arg0) {
    SVECTOR rot; // unused, like m and scale
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    func_800C96E4(&D_801E8FD4, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E56FC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 32) {
        prim->depth = (arg0->unkC - 32) << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E8FD0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E8FD0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    if (arg0->unkC >= 24) {
        arg0->unk1E += 32;
        arg0->unk1E += arg0->unk1E / 3;
    }
    return ++arg0->unkC > 35 ? 2 : 0;
}

static s32 func_801A28B8(D_801E8FBC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    BattleSpritePrim *prim;
    s32 active;
    s32 speed;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801E4738;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801E904C_COUNT; i++) {
        if (D_801E904C[i].unk0 & D_801E904C_UNK0_FLAG_2) {
            prim->frame = D_801E904C[i].unk4;
            // The four colour bytes are copied a word at a time.
            *(u32 *)&prim->colour = D_801E80F0[prim->frame];
            func_800C96E4(&D_801E904C[i].unk8, D_801E904C[i].unk6, -(D_801E904C[i].unk6 >> 4));
            D_801E8FD0 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E8FD0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E904C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E904C[i].unk0 = 0;
                } else {
                    D_801E904C[i].unk6 += D_801E904C[i].unk6 >> 4;
                    D_801E904C[i].unk8.vx += D_801E904C[i].unk10.vx;
                    D_801E904C[i].unk8.vz += D_801E904C[i].unk10.vz;
                    D_801E904C[i].unk10.vx -= D_801E904C[i].unk10.vx >> 5;
                    D_801E904C[i].unk10.vz -= D_801E904C[i].unk10.vz >> 5;
                    if (D_801E904C[i].unk8.vy < -300) {
                        D_801E904C[i].unk8.vy += D_801E904C[i].unk10.vy;
                        D_801E904C[i].unk10.vy -= D_801E904C[i].unk10.vy >> 5;
                    }
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 31) {
        rot.vx = 0;
        rot.vy = arg0->unk18;
        rot.vz = 0;
        arg0->unk18 += arg0->unk1A;
        RotMatrix(&rot, &m);
        ApplyMatrixLV(&m, &D_801E8FFC, &D_801E900C);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801E904C_COUNT; j++) {
                if (D_801E904C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E904C_COUNT) {
                break;
            }
            D_801E904C[j].unk0 = D_801E904C_UNK0_FLAG_2;
            D_801E904C[j].unk4 = 0;
            D_801E904C[j].unk6 = rand() % 1536 + 0xA00;
            D_801E904C[j].unk8 = D_801E8FD4;
            D_801E904C[j].unk8.vx += rand() % 200 - 100;
            D_801E904C[j].unk8.vy += rand() % 200 - (arg0->unkC << 2);
            D_801E904C[j].unk8.vz += rand() % 200 - 100;
            speed = rand() % 150 + 290;
            D_801E904C[j].unk10.vx = ((speed * D_801E900C.vx) >> 12) + (rand() % 20 - 10);
            D_801E904C[j].unk10.vy = ((speed * D_801E900C.vy) >> 12) + (rand() % 20 - 10) + rand() % 120;
            D_801E904C[j].unk10.vz = ((speed * D_801E900C.vz) >> 12) + (rand() % 20 - 10);
        }
    }
    if (++arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A2E80(D_801E8FBC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801A1210_arg0 *work;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    work = func_800B3698(sizeof(func_801A1210_arg0));
    work->unk0 = D_801E8130[arg0->unkE];
    work->unk24 = arg0->unkE;
    work->unk1C = 0x30;
    work->unk8.word = 0;
    CompMatrix(&D_800F02C8, &m, &work->unk6C);
    if (arg0->unkC >= 10) {
        work->unk20 = arg0->unkC - 10;
        D_801E8FD0 = func_801A1878(work, D_800FA5E8->ot, 2, D_801E8FD0);
    } else {
        work->unk20 = arg0->unkC;
        D_801E8FD0 = func_801A1C80(work, D_800FA5E8->ot, 2, D_801E8FD0);
    }
    func_800B36B8(sizeof(func_801A1210_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (++arg0->unkC < 11 || work->unk24 != 0) {
        return 0;
    }
    return 2;
}

static void func_801A301C(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static s32 func_801A3040(D_801E8FBC_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A3040_work *work;
    s16 size;

    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801A3040_work));
    active = 0;
    prim->anim = &D_801E48E4;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk58.vx = -ONE;
    work->unk58.vy = 0;
    work->unk58.vz = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrix(&work->unk0, &work->unk8);
    for (i = 0; i < D_801E904C_COUNT; i++) {
        if (D_801E904C[i].unk0 & D_801E904C_UNK0_FLAG_4) {
            work->unk28.t[0] = D_801E904C[i].unk8.vx;
            work->unk28.t[1] = D_801E904C[i].unk8.vy;
            work->unk28.t[2] = D_801E904C[i].unk8.vz;
            work->unk68.vx = D_801E904C[i].unk10.vx;
            work->unk68.vy = D_801E904C[i].unk10.vy;
            work->unk68.vz = D_801E904C[i].unk10.vz;
            func_800C6F88(func_800C6EAC(&work->unk58, &work->unk68, &work->unk78), &work->unk28, &work->unk78);
            MulMatrix(&work->unk28, &work->unk8);
            size = D_801E904C[i].unk6;
            work->unk48.vx = size;
            work->unk48.vy = work->unk48.vz = size >> 1;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&D_800F02C8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->frame = D_801E904C[i].unk4;
            D_801E8FD0 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E8FD0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E904C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E904C[i].unk0 = 0;
                } else {
                    j = D_801E904C[i].unk8.pad;
                    D_801E904C[i].unk8.vx += (work->unk68.vx * j) >> 12;
                    D_801E904C[i].unk8.vz += (work->unk68.vz * j) >> 12;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A3040_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 3) {
        for (i = 0; i < 7; i++) {
            for (j = 0; j < D_801E904C_COUNT; j++) {
                if (D_801E904C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E904C_COUNT) {
                break;
            }
            D_801E904C[j].unk0 = D_801E904C_UNK0_FLAG_4;
            D_801E904C[j].unk4 = 0;
            D_801E904C[j].unk6 = rand() % 4096 + 0x1000;
            D_801E904C[j].unk8 = D_801E8FE4;
            D_801E904C[j].unk8.vx += rand() % 5400 - 2700;
            D_801E904C[j].unk8.vz += rand() % 2700 - 1350;
            D_801E904C[j].unk8.pad = rand() % 70 + 30;
            D_801E904C[j].unk10.vx = D_801E904C[j].unk8.vx - arg0->unk10.vx;
            D_801E904C[j].unk10.vy = 0;
            D_801E904C[j].unk10.vz = D_801E904C[j].unk8.vz - arg0->unk10.vz;
            VectorNormalSS(&D_801E904C[j].unk10, &D_801E904C[j].unk10);
        }
    }
    if (++arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A34D0(D_801E8FBC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR dir;
    D_801E815C_Node *node;
    s32 dist;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 31) {
        rot.vx = 0;
        rot.vy = arg0->unk18;
        rot.vz = 0;
        arg0->unk18 += arg0->unk1A;
        RotMatrix(&rot, &m);
        ApplyMatrixLV(&m, &D_801E900C, &dir);
        dist = (D_801E903C * ((rand() % 4096 + 0x300) << 1)) >> 12;
        node = func_800B2A84(&D_801E815C, func_801A2034);
        func_801A0780(&D_801E7AC0, node->unk1C, 64);
        node->unk10.vx = D_801E8FD4.vx + ((dist * dir.vx) >> 12) + (rand() % 800 - 400);
        node->unk10.vy = D_801E8FD4.vy + ((dist * dir.vy) >> 12) + (rand() % 800 - 400);
        node->unk10.vz = D_801E8FD4.vz + ((dist * dir.vz) >> 12) + (rand() % 800 - 400);
        node->unk1A = rand() % 1024;
        node->unk18 = rand() % 2560 + 0x600;
    }
    return ++arg0->unkC > 30 ? 2 : 0;
}

s32 func_801A3790(D_801E8FBC_Node *arg0) {
    VECTOR vec;
    D_801E8FBC_Node *node;
    func_801A1210_arg0 *work;
    s32 i;

    func_800B3960(&D_800EF2D0[D_801E8174], FUNC_800B3960_UNK_F0, 0x1000, &D_801E8FD4);
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = -150;
    ApplyMatrixLV(&D_800EF2D0[D_801E8174].mtx, &vec, &vec);
    D_801E8FD4.vx += vec.vx;
    D_801E8FD4.vy += vec.vy;
    D_801E8FD4.vz += vec.vz;
    D_801E8FE4.vx = (D_801E8FDC.vx + D_801E8FD4.vx) / 2;
    D_801E8FE4.vy = 0;
    D_801E8FE4.vz = (D_801E8FDC.vz + D_801E8FD4.vz) / 2;
    D_801E8FFC.vx = D_801E8FE4.vx - D_801E8FD4.vx;
    D_801E8FFC.vy = 0;
    D_801E8FFC.vz = D_801E8FE4.vz - D_801E8FD4.vz;
    D_801E903C = SquareRoot0(VectorNormal(&D_801E8FFC, &D_801E8FFC));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 1) {
        func_800B37E0(D_801E816C->unk002, &D_801E8FDC);
        func_800B2A00(&D_801E815C, D_801E8FCC + 0x18000, sizeof(D_801E815C_Node), 64);
    }
    if (arg0->unkC == 2) {
        node = func_800B2A84(&D_801E8FBC, func_801A20D8);
        node->unkC = 0;
    }
    if (arg0->unkC == 14) {
        for (i = 0; i < 4; i++) {
            node = func_800B2A84(&D_801E8FBC, func_801A25AC);
            node->unkC = 0;
            node->unkE = D_801E80D0[i];
            node->unk10 = D_801E8FD4;
            node->unk18 = D_800EF2D0[D_801E8174].facing;
            node->unk1A = D_801E80E0[i];
            node->unk1C = 0x1400;
            node->unk1E = 365;
        }
    }
    if (arg0->unkC == 8) {
        node = func_800B2A84(&D_801E8FBC, func_801A277C);
        node->unkC = 0;
        node->unk1C = 0x280;
        node->unk1E = 160;
    }
    if (arg0->unkC == 37) {
        node = func_800B2A84(&D_801E8FBC, func_801A28B8);
        node->unkC = 0;
        node->unk18 = 0x200;
        node->unk1A = -34;
    }
    if (arg0->unkC == 38) {
        node = func_800B2A84(&D_801E8FBC, func_801A34D0);
        node->unkC = 0;
        node->unk18 = 400;
        node->unk1A = -16;
        node->unk18 -= node->unk1A;
    }
    if (arg0->unkC == 70) {
        work = func_800B3698(sizeof(func_801A1210_arg0));
        for (i = 0; i < 5; i++) {
            node = func_800B2A84(&D_801E8FBC, func_801A2E80);
            node->unkC = 0;
            node->unkE = i;
            node->unk10 = D_801E8FD4;
            node->unk10.vy = 0;
            node->unk18 = (D_800EF2D0[D_801E8174].facing + 0x800) & 0xFFF;
            node->unk1C = ONE;
            work->unk0 = D_801E8130[i];
            work->unk24 = i;
            func_801A1FC0(work);
        }
        func_800B36B8(sizeof(func_801A1210_arg0));
    }
    if (arg0->unkC == 74) {
        node = func_800B2A84(&D_801E8FBC, func_801A3040);
        node->unkC = 0;
        node->unk10 = D_801E8FD4;
    }
    if (arg0->unkC == 85) {
        func_800C00D8(D_801E816C->anims->parts, D_801E816C->anims->unk010);
    }
    if (arg0->unkC < 17) {
        func_800C6DB4(arg0->unkC * 192, 0x502020);
    } else if (arg0->unkC >= 87) {
        func_800C6DB4(0xC00 - (arg0->unkC - 87) * 384, 0x502020);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801E7D70, 0, 128);
    }
    if (arg0->unkC == 36) {
        func_800C4764(D_801E7E4C, 0, 128);
    }
    if (++arg0->unkC < 96) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801A3D48(D_801E819C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801E8FCC, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

s32 func_801A3DA0(D_801E819C_Node *arg0) {
    D_801E819C_Node *task;
    s32 count;

    D_801E8FD0 = (arg0->unkC & 1) ? D_801E8FCC + 0xC000 : D_801E8FCC;
    count = func_800B2B68(&D_801E8FBC);
    func_800B2B68(&D_801E815C);
    if (count == 0) {
        task = func_800B2A84(&D_801E819C, func_801A3D48);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
