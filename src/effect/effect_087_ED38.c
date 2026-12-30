/**
 * @file effect_087_ED38.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "effect/effect_087_ED38.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_087_1F20.h"
#include "effect/effect_087_DB98.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "battle/bc_object10.h"
#include "effect/effect_087.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "effect/lib/step.h"
#include "psxsdk/libc.h"
#include "effect/lib/rot.h"
#include "battle/bc_object1.h"
#include "battle/bc_object12b.h"
#include "effect/lib/particle.h"
#include "effect/effect_087_5150.h"
#include "effect/effect_087_6550.h"
#include "effect/lib/func_801A29E8.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801B2808_record;

static void func_801B2BE0(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

static s32 func_801AF5E8(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_801AEE3C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_801AFC80(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801B22D4_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801B22A4_arg0;

void func_801B1F7C(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801B254C_scratch;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801AF5E8_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801AF5E8_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801AF5E8_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801AF5E8_colour *colour;
    func_801AF5E8_depth *depth;
    func_801AF5E8_anim *anim;
} func_801AF5E8_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801AF5E8_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801AF5E8_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801AF5E8_depthKey *depth;
    func_801AF5E8_animKey *anim;
} func_801AF5E8_table;

static s32 *func_801AF3DC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801AF374_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801AF374_arg1;

static void func_801AF374(s32 arg0, func_801AF374_arg1 *arg1, s32 *arg2);

#define FUNC_801AF30C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801AF30C_arg1;

static void func_801AF30C(s32 arg0, func_801AF30C_arg1 *arg1, s16 *arg2);

static void func_801B2A50(SVECTOR *arg0);

void func_801B1ED4(EffectEntity *entity);

void func_801B1E8C(EffectEntity *entity);

void func_801B1DE4(EffectEntity *entity);

void func_801B0C78(EffectEntity *entity);

void func_801B0BD4(EffectEntity *entity);

void func_801B09E4(EffectEntity *entity);

void func_801B093C(EffectEntity *entity);

void func_801B0898(EffectEntity *entity);

void func_801B0660(EffectEntity *entity);

void func_801B022C(EffectEntity *entity);

void func_801B01E4(EffectEntity *entity);

void func_801B0158(EffectEntity *entity);

void func_801B00B0(EffectEntity *entity);

void func_801B0068(EffectEntity *entity);

void func_801AFFD4(EffectEntity *entity);

#define D_801E3218_TRACK_7FFE 0x7FFE

#define D_801E3218_TRACK_7FFF 0x7FFF

typedef struct {
    /** 0x00 */ s16 **unk0[4];
} func_801B1CBC_arg0;

void func_801AED38(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801AEE3C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A66E0_arg2 *req = (func_801A66E0_arg2 *)arg2;
    func_801A4EC0_arg0 *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->unk0 = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else {
        func_801AED38((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk4 = (u32 *)req->unk48;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
    } else {
        // The match needs pos stored a second time.
        pos.vx = pos.vx;
        pos.vy = pos.vy;
        pos.vz = pos.vz;
        gte_SetRotMatrix(&req->unk0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        MulMatrix2(&req->unk0, &m);
    }
    m.t[0] += req->unk0.t[0];
    m.t[1] += req->unk0.t[1];
    m.t[2] += req->unk0.t[2];
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_4000) {
        prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    } else {
        prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    }
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk14 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk10 = req->unk58;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.x = prim->unk1C.y = 0;
    prim->unk1C.w = prim->unk1C.h = 256;
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 256;
    g_effectPrimCursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

static void func_801AF18C(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801AF30C(s32 arg0, func_801AF30C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF30C_END) {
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

static void func_801AF374(s32 arg0, func_801AF374_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF374_END) {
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

static s32 *func_801AF3DC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801E97A0 != 0) {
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
        func_801AF374(arg4, (func_801AF374_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801AF374(arg4, (func_801AF374_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801AF374(arg4, (func_801AF374_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801AF5E8(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801AF5E8_table depthTab;
    func_801AF5E8_table animTab;
    u8 *entry;
    func_801AF5E8_slot slot;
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
        slot.word = func_801AF3DC(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801AF3DC(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801AF3DC(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801E97A0 != 0) {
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
            func_801AF30C(arg0[1], (func_801AF30C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801AF30C(arg0[1], (func_801AF30C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801AF30C(arg0[1], (func_801AF30C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801E97A0 == 0) {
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
                if (depthKey == FUNC_801AF30C_END) {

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
            if (D_801E97A0 == 0) {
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
                if (animKey == FUNC_801AF30C_END) {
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
    if (D_801E97A0 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

EffectEntity *func_801AFC08(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5) {
    func_801AFEDC_arg0 *task;

    task = effectSpawnTask(&D_801F0A9C, arg1, sizeof(func_801AFEDC_arg0), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
    return (EffectEntity *)task;
}

s32 func_801AFC80(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    if (arg0->unk60.vy != 0) {
        effectMatrixRotY(&req.unk0, arg0->unk60.vy);
    }
    if (arg0->unk60.vx != 0) {
        effectMatrixRotX(&req.unk0, arg0->unk60.vx);
    }
    if (arg0->unk60.vz != 0) {
        effectMatrixRotZ(&req.unk0, arg0->unk60.vz);
    }
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801EAABC;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801AF5E8(arg0->unk94, func_801AEE3C, (EffectDrawRequest *)&req);
}

void func_801AFDB0(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801EAABC;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801AF5E8(arg0->unk94, func_801AEE3C, (EffectDrawRequest *)&req);
}

void func_801AFEDC(EffectEntity *entity) {
    func_801AFEDC_arg0 *task = (func_801AFEDC_arg0 *)entity;
    func_801AEE3C_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801EAABC;
    func_801AF5E8(task->unk94, func_801AEE3C, (EffectDrawRequest *)&req);
}

static s16 func_801AFF40(EffectEntity *entity) {
    BattleEffectSlot *slot = func_800B36E8(&D_800EF2D0[entity->unk02D]);
    s16 scale;

    if (slot->unk026 < 2048) {
        scale = 4096;
    } else {
        scale = (slot->unk026 - 2048) / 2 + 4096;
        if (scale > 8192) {
            scale = 8192;
        }
    }
    return scale;
}

void func_801AFFD4(EffectEntity *entity) {
    func_801AFEDC_arg0 *task = (func_801AFEDC_arg0 *)entity;
    BattleEffectSlot *slot = task->unk240;

    func_801AF18C(task->unk74, task->unk94, task->unk78);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk1C);
    task->unk1C.vy = 0;
    if (task->unk8A == 0) {
        task->unk50.vx = task->unk50.vy = task->unk50.vz = 3072;
    } else {
        task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    }
    func_801AFC80((func_801A745C_arg0 *)task);
    task->pc++;
}

void func_801B0068(EffectEntity *entity) {
    if (func_801AFC80((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B00B0(EffectEntity *entity) {
}

s32 func_801B00B8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFFD4, func_801B0068, func_801B00B0 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B0158(EffectEntity *entity) {
    func_801AFEDC_arg0 *task = (func_801AFEDC_arg0 *)entity;
    BattleEffectSlot *slot = task->unk240;

    func_801AF18C(task->unk74, task->unk94, task->unk78);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk1C);
    task->unk1C.vy = 0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = func_801AFF40(entity);
    func_801AFC80((func_801A745C_arg0 *)task);
    entity->pc++;
}

void func_801B01E4(EffectEntity *entity) {
    if (func_801AFC80((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B022C(EffectEntity *entity) {
}

s32 func_801B0234(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0158, func_801B01E4, func_801B022C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B02D4(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E979C == 1) {
            D_801E979C = 0;
            D_801E97A0 = 0;
            func_800C5338(0);
        }
    } else {
        if (D_801E979C == 0) {
            D_801E979C = 1;
            D_801E97A0 = 1;
            func_800C5338(1);
        }
    }
}

void func_801B0340(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E979C == 1) {
            D_801E979C = 0;
            D_801E97A0 = 0;
        }
    } else {
        if (D_801E979C == 0) {
            D_801E979C = 1;
            D_801E97A0 = 1;
        }
    }
}

void func_801B0388(s32 arg0) {
    func_800BB084(D_801E992C->unkC);
    D_801E9928->unk164 = 0;
}

void func_801B03BC(s32 arg0) {
    D_801E9928->unk100 += D_801E992C->unk8;
    D_801E9928->unk164 = 0;
}

void func_801B03E4(s32 arg0) {
    func_800C49A8(D_801E992C->unkC, &D_801E9928->unk16A);
    D_801E9928->unk164 = 0;
}

void func_801B042C(s32 arg0) {
    D_801E9928->unk100 += D_801E992C->unk8;
    D_801E9928->unk16A = 1;
    D_801E9928->unk164 = 0;
}

void func_801B0460(s32 arg0) {
    D_801E9928->unk164 = 0;
}

void func_801B0470(s32 arg0) {
    D_801E9928->unk164 = 0;
}

void func_801B0480(s32 arg0) {
    D_801E9928->unk164 = 0;
}

void func_801B0490(s32 arg0) {
    D_801E9928->unk164 = 0;
}

void func_801B04A0(s32 arg0) {
    D_801E9928->unk164 = 0;
}

void func_801B04B0(s32 arg0) {
    D_801E9928->unk164 = 0;
}

void func_801B04C0(s32 arg0) {
    D_801E9928->unk164 = 0;
}

void func_801B04D0(s32 arg0) {
    D_801E9928->unk164 = 0;
}

s32 func_801B04E0(void) {
    if (D_801E9928->unk166 == 0 && D_801E992C->unk0 == 0) {
        D_801E9928->unk166 = 1;
        D_801E992C++;
        return 1;
    }
    return 0;
}

void func_801B0534(void) {
    D_801E992C = D_801E31C8;
    D_801E9928 = &D_801E97BC;
    effectZeroWords(D_801E9928, sizeof(D_801E9928_Struct));
    D_801E9928->unk100 = D_801E97AC;
    D_801E97AC += 0xA000;
    D_801E9928->unk114[0] = PSX_RAM(u8, 0x801F0000);
    D_801E9928->unk114[1] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk114[2] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk114[3] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk104[0] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk104[1] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk104[2] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk104[3] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk124[0] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk124[1] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk124[2] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk124[3] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk124[4] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk124[5] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk124[6] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk124[7] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk144[0] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk144[1] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk144[2] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk144[3] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk144[4] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk144[5] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk144[6] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk144[7] = PSX_RAM(u8, 0x801F4000);
    D_801E9928->unk164 = 0;
    D_801E9928->unk166 = 0;
}

static void func_801B060C(void) {
    D_801E9928->unk0[D_801E9928->unk168] = D_801E992C->unkC;
    D_801E9928->unk80[D_801E9928->unk168] = D_801E992C->unkC + D_801E992C->unk8;
    D_801E9928->unk168++;
}

void func_801B0660(EffectEntity *entity) {
    switch (D_801E992C->unk0) {
    case 0:
        D_801E9928->unk166 = 0;
        break;
    case 1:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk100;
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B0388);
        entity->pc++;
        break;
    case 2:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk104[D_801E992C->unk4];
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B0460);
        func_801B060C();
        entity->pc++;
        break;
    case 3:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk124[D_801E992C->unk4];
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B0480);
        func_801B060C();
        entity->pc++;
        break;
    case 4:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk144[D_801E992C->unk4];
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B04A0);
        func_801B060C();
        entity->pc++;
        break;
    case 5:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk114[D_801E992C->unk4];
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B04C0);
        func_801B060C();
        entity->pc++;
        break;
    case 6:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk100;
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B03E4);
        entity->pc++;
        break;
    case 0xFF:
        D_801E9928->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801B0898(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E992C->unk0 == 6) {
        if (D_801E9928->unk164 == 0 && D_801E9928->unk16A != 0) {
            D_801E9928->unk16A = 0;
            D_801E992C++;
            entity->pc--;
        }
    } else if (D_801E9928->unk164 == 0) {
        D_801E992C++;
        entity->pc--;
    }
}

void func_801B093C(EffectEntity *entity) {
}

s32 func_801B0944(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0660, func_801B0898, func_801B093C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B09E4(EffectEntity *entity) {
    switch (D_801E992C->unk0) {
    case 0:
        D_801E9928->unk166 = 1;
        D_801E992C++;
        break;
    case 1:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk100;
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B03BC);
        entity->pc++;
        break;
    case 2:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk104[D_801E992C->unk4];
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B0470);
        entity->pc++;
        break;
    case 3:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk124[D_801E992C->unk4];
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B0490);
        entity->pc++;
        break;
    case 4:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk144[D_801E992C->unk4];
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B04B0);
        entity->pc++;
        break;
    case 5:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk114[D_801E992C->unk4];
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B04D0);
        entity->pc++;
        break;
    case 6:
        D_801E9928->unk164 = 1;
        D_801E992C->unkC = D_801E9928->unk100;
        func_8009B5C4(D_801E992C->unk2, D_801E992C->unkC, 0, func_801B042C);
        entity->pc++;
        break;
    case 0xFF:
        D_801E9928->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801B0BD4(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E992C->unk0 == 6) {
        if (D_801E9928->unk164 == 0 && D_801E9928->unk16A != 0) {
            D_801E9928->unk16A = 0;
            D_801E992C++;
            entity->pc--;
        }
    } else if (D_801E9928->unk164 == 0) {
        D_801E992C++;
        entity->pc--;
    }
}

void func_801B0C78(EffectEntity *entity) {
}

static s32 func_801B0C80(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B09E4, func_801B0BD4, func_801B0C78 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B0D20(void) {
    s32 i;
    s32 count;

    effectTextInit();
    count = D_801E9928->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        effectTextHex((u32)D_801E9928->unk0[i]);
        effectTextHex((u32)D_801E9928->unk80[i]);
        effectTextNewline();
    }
}

static void func_801B0DD0(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    D_800FA5F0 = (s32)line;
}

void func_801B0F60(void) {
    MATRIX mtx;
    SVECTOR in;
    SVECTOR out;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801E3218->unkDA);
    effectMatrixRotX(&mtx, D_801E3218->unkD8);
    in.vx = 0;
    in.vy = 0;
    in.vz = D_801E3218->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&in);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&out);
    switch (D_801E3218->unkCE) {
    case 0:
        pos.vx = D_801E3218->unk5C.vx + out.vx;
        pos.vy = D_801E3218->unk5C.vy + out.vy;
        pos.vz = D_801E3218->unk5C.vz + out.vz;
        D_801E3218->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801E3218->unk54.vx + out.vx;
        pos.vy = D_801E3218->unk54.vy + out.vy;
        pos.vz = D_801E3218->unk54.vz + out.vz;
        D_801E3218->unk5C.vx = pos.vx + out.vx;
        D_801E3218->unk5C.vy = pos.vy + out.vy;
        D_801E3218->unk5C.vz = pos.vz + out.vz;
        break;
    }
    D_800E3D78 = D_801E3218->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801E3218->unkE0;
    D_800F02A0 = D_801E3218->unkDC;
}

s32 func_801B1190(void) {
    s32 result = 0;
    s16 from;
    s16 to;

    D_801E3218->unkE2++;
    if (D_801E3218->unk50 == NULL) {
        D_801E3218->unkD2 += D_801E3218->unkD4;
        if (D_801E3218->unkD4 > 0) {
            if (D_801E3218->unkD2 > D_801E3218->unkD6) {
                D_801E3218->unkD2 = D_801E3218->unkD6;
            }
        } else if (D_801E3218->unkD4 < 0) {
            if (D_801E3218->unkD2 < D_801E3218->unkD6) {
                D_801E3218->unkD2 = D_801E3218->unkD6;
            }
        }
        D_801E3218->unkD0 += D_801E3218->unkD2;
    } else {
        D_801E3218->unkD0 = *D_801E3218->unk50;
        if (D_801E3218->unkD0 != ONE) {
            D_801E3218->unk50++;
        }
    }
    if (D_801E3218->unkD0 >= ONE) {
        D_801E3218->unkD0 = ONE;
        result = 1;
    }
    if (D_801E3218->unkB4 == 0) {
        to = D_801E3218->unkC4;
        if (D_801E3218->unkC2 > to) {
            to += 4096;
        }
        D_801E3218->unkD8 = (D_801E3218->unkC2 + (to - D_801E3218->unkC2) * D_801E3218->unkD0 / 4096) & 0xFFF;
    } else {
        from = D_801E3218->unkC2;
        if (from < D_801E3218->unkC4) {
            from += 4096;
        }
        D_801E3218->unkD8 = (from + (D_801E3218->unkC4 - from) * D_801E3218->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801E3218->unkB6) {
    case 0:
        to = D_801E3218->unkC8;
        if (D_801E3218->unkC6 > to) {
            to += 4096;
        }
        D_801E3218->unkDA = (D_801E3218->unkC6 + (to - D_801E3218->unkC6) * D_801E3218->unkD0 / 4096) & 0xFFF;
        break;
    case 1:
        from = D_801E3218->unkC6;
        if (from < D_801E3218->unkC8) {
            from += 4096;
        }
        D_801E3218->unkDA = (from + (D_801E3218->unkC8 - from) * D_801E3218->unkD0 / 4096) & 0xFFF;
        break;
    case 2:
        break;
    }
    if (D_801E3218->unkB8 == 0) {
        to = D_801E3218->unkCC;
        if (D_801E3218->unkCA > to) {
            to += 4096;
        }
        D_801E3218->unkDC = (D_801E3218->unkCA + (to - D_801E3218->unkCA) * D_801E3218->unkD0 / 4096) & 0xFFF;
    } else {
        from = D_801E3218->unkCA;
        if (from < D_801E3218->unkCC) {
            from += 4096;
        }
        D_801E3218->unkDC = (from + (D_801E3218->unkCC - from) * D_801E3218->unkD0 / 4096) & 0xFFF;
    }
    D_801E3218->unkE0 = D_801E3218->unkBA + (D_801E3218->unkBC - D_801E3218->unkBA) * D_801E3218->unkD0 / 4096;
    D_801E3218->unkDE = D_801E3218->unkBE + (D_801E3218->unkC0 - D_801E3218->unkBE) * D_801E3218->unkD0 / 4096;
    switch (D_801E3218->unkCE) {
    case 0:
        D_801E3218->unk5C.vx = D_801E3218->unk64.vx + (D_801E3218->unk6C.vx - D_801E3218->unk64.vx) * D_801E3218->unkD0 / 4096;
        D_801E3218->unk5C.vy = D_801E3218->unk64.vy + (D_801E3218->unk6C.vy - D_801E3218->unk64.vy) * D_801E3218->unkD0 / 4096;
        D_801E3218->unk5C.vz = D_801E3218->unk64.vz + (D_801E3218->unk6C.vz - D_801E3218->unk64.vz) * D_801E3218->unkD0 / 4096;
        break;
    case 1:
        D_801E3218->unk54.vx = D_801E3218->unk74.vx + (D_801E3218->unk7C.vx - D_801E3218->unk74.vx) * D_801E3218->unkD0 / 4096;
        D_801E3218->unk54.vy = D_801E3218->unk74.vy + (D_801E3218->unk7C.vy - D_801E3218->unk74.vy) * D_801E3218->unkD0 / 4096;
        D_801E3218->unk54.vz = D_801E3218->unk74.vz + (D_801E3218->unk7C.vz - D_801E3218->unk74.vz) * D_801E3218->unkD0 / 4096;
        break;
    }
    func_801B0F60();
    return result;
}

void func_801B16AC(void) {
    effectZeroWords(D_801E3218, sizeof(D_801E3218_Struct));
}

void func_801B16D4(void) {
}

void func_801B16DC(func_801B16DC_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801E3218->unkE8);
    D_801E3218->unkAC = arg0;
    D_801E3218->unkE2 = 0;
    D_801E3218->unkD0 = 0;
    D_801E3218->unk50 = arg0->unk0;
    D_801E3218->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801E3218->unkC2 = arg0->unk2A;
        D_801E3218->unkC6 = arg0->unk2E;
        D_801E3218->unkCA = arg0->unk32;
        D_801E3218->unkBA = arg0->unk36;
        D_801E3218->unkBE = arg0->unk26;
        break;
    case 1:
        D_801E3218->unkC2 = D_801E3218->unkD8;
        D_801E3218->unkC6 = D_801E3218->unkDA;
        D_801E3218->unkCA = D_801E3218->unkDC;
        D_801E3218->unkBA = D_801E3218->unkE0;
        D_801E3218->unkBE = D_801E3218->unkDE;
        break;
    }
    D_801E3218->unkD2 = arg0->unk3A;
    D_801E3218->unkD4 = arg0->unk3C;
    D_801E3218->unkD6 = arg0->unk3E;
    D_801E3218->unkCE = arg0->unk24;
    D_801E3218->unkC4 = arg0->unk2C;
    D_801E3218->unkC8 = arg0->unk30;
    D_801E3218->unkCC = arg0->unk34;
    D_801E3218->unkB4 = arg0->unk40;
    D_801E3218->unkB6 = arg0->unk42;
    D_801E3218->unkB8 = arg0->unk44;
    D_801E3218->unkBC = arg0->unk38;
    D_801E3218->unkC0 = arg0->unk28;
    D_801E3218->unkC6 = (D_801E3218->unkC6 + D_801E3218->unkE8) & 0xFFF;
    D_801E3218->unkC8 = (D_801E3218->unkC8 + D_801E3218->unkE8) & 0xFFF;
    switch (D_801E3218->unkCE) {
    case 0:
        D_801E3218->unk64 = D_801E3218->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801E3218->unk64.vx += out.vx;
        D_801E3218->unk64.vy += out.vy;
        D_801E3218->unk64.vz += out.vz;
        D_801E3218->unk6C = D_801E3218->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801E3218->unk6C.vx += out.vx;
        D_801E3218->unk6C.vy += out.vy;
        D_801E3218->unk6C.vz += out.vz;
        break;
    case 1:
        D_801E3218->unk74 = D_801E3218->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801E3218->unk74.vx += out.vx;
        D_801E3218->unk74.vy += out.vy;
        D_801E3218->unk74.vz += out.vz;
        D_801E3218->unk7C = D_801E3218->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801E3218->unk7C.vx += out.vx;
        D_801E3218->unk7C.vy += out.vy;
        D_801E3218->unk7C.vz += out.vz;
        break;
    }
    func_801B1190();
}

static void func_801B1A98(D_801E3218_track *arg0, s16 *arg1) {
    s16 *stream = *arg0->unk0;

    arg0->unk8 = *stream++;
    switch (arg0->unk8) {
    case 0:
        break;
    case 1:
        if (*stream == D_801E3218_TRACK_7FFE) {
            arg0->unkA = *arg1;
        } else {
            arg0->unkA = *stream;
        }
        stream++;
        arg0->unkC = *stream++;
        break;
    case 2:
        arg0->unk10 = *stream++;
        break;
    }
    arg0->unk4 = stream;
}

static s32 func_801B1B34(D_801E3218_track *arg0, s16 *arg1) {
    s16 value;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == D_801E3218_TRACK_7FFF) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == D_801E3218_TRACK_7FFF) {
            return 1;
        }
        arg0->unk4++;
        *arg1 = arg0->unkE = arg0->unkA + (arg0->unkC - arg0->unkA) * value / 4096;
        break;
    case 2:
        if (D_801E3218->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

static s32 func_801B1C2C(D_801E3218_track *arg0, s16 *arg1) {
    if (*arg0->unk0 == NULL) {
        return 1;
    }
    if (func_801B1B34(arg0, arg1) == 1) {
        arg0->unk0++;
        if (*arg0->unk0 == NULL) {
            return 1;
        }
        func_801B1A98(arg0, arg1);
    }
    return 0;
}

void func_801B1CBC(func_801B1CBC_arg0 *arg0) {
    D_801E3218->unkE6 = 0;
    D_801E3218->unk0[0].unk0 = arg0->unk0[0];
    D_801E3218->unk0[1].unk0 = arg0->unk0[1];
    D_801E3218->unk0[2].unk0 = arg0->unk0[2];
    D_801E3218->unk0[3].unk0 = arg0->unk0[3];
    func_801B1A98(&D_801E3218->unk0[0], &D_801E3218->unk5C.vy);
    func_801B1A98(&D_801E3218->unk0[1], &D_801E3218->unkDE);
    func_801B1A98(&D_801E3218->unk0[2], &D_801E3218->unkD8);
    func_801B1A98(&D_801E3218->unk0[3], &D_801E3218->unkDA);
}

void func_801B1D5C(void) {
    func_801B1C2C(&D_801E3218->unk0[0], &D_801E3218->unk5C.vy);
    func_801B1C2C(&D_801E3218->unk0[1], &D_801E3218->unkDE);
    func_801B1C2C(&D_801E3218->unk0[2], &D_801E3218->unkD8);
    func_801B1C2C(&D_801E3218->unk0[3], &D_801E3218->unkDA);
    D_801E3218->unkE6++;
    func_801B0F60();
}

void func_801B1DE4(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;
    BattleEffectSlot *slot;
    s32 id;

    if (((EffectEntity *)script)->unk024 >= script->stopFrame) {
        slot = &D_801B6958->unk18->parts.unk30;
        if (script->unk2A0 == 0) {
            id = 30;
        } else if (script->unk2A0 == 1) {
            id = 33;
        } else if (script->unk2A0 == 2) {
            id = 28;
        } else {
            id = 29;
        }
        func_800B3960(slot, id, 0, (SVECTOR *)&script->unk290);
        effectDrawScriptStart(script);
        effectDrawScriptRun(script);
        ((EffectEntity *)script)->pc++;
    }
}

void func_801B1E8C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B1ED4(EffectEntity *entity) {
}

s32 func_801B1EDC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B1DE4, func_801B1E8C, func_801B1ED4 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B1F7C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    CVECTOR colour = D_800E3D10;

    if (arg1 == 0) {
        arg0->unk028.cv = D_800E3D10;
        arg0->unk028.cv.cd = 0;
        arg0->unk7 = 0;
        return;
    }
    switch (arg2) {
    case 0:
        break;
    case 3:
        arg0->unk028.cv.cd = 2;
        arg0->unk7 = 255 - (arg1 * 255) / 4096;
        arg0->unk7 = arg0->unk7 / 4;
        break;
    case 1:
        arg0->unk028.cv.cd = 2;
        colour.r >>= 1;
        colour.g >>= 1;
        colour.b >>= 1;
        break;
    case 2:
        arg0->unk028.cv.cd = 2;
        break;
    }
    arg0->unk028.cv.r = colour.r - (colour.r * arg1) / 4096;
    arg0->unk028.cv.g = colour.g - (colour.g * arg1) / 4096;
    arg0->unk028.cv.b = colour.b - (colour.b * arg1) / 4096;
}

void func_801B20F0(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801B1F7C(slot, arg0, arg1);
        }
    }
}

void func_801B2174(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801B1F7C(slot, arg0, arg1);
        }
    }
}

void func_801B220C(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801B1F7C(slot, arg0, arg1);
        }
    }
}

void func_801B22A4(func_801B22A4_arg0 *arg0, s16 arg1) {
    func_801B1F7C(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801B22D4(func_801B22D4_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

void func_801B235C(func_801B235C_arg0 *arg0, func_801B235C_arg1 *arg1, u16 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    EffectMesh *mesh = &arg0->parts.unkCC;
    D_800F05F0_Entry *entry = &arg0->parts.unkDC;

    slot->unk07C = -1;
    slot->unk078 = NULL;
    slot->unk060.unk001 = 0;
    slot->unk060.unk000 = 0;
    slot->flags |= BATTLE_SLOT_FLAG_UNK02;
    slot->unk060.mesh = slot->unk060.unk008 = mesh;
    slot->unk028.word = 0x808080;
    slot->unk02C.cv = D_800E3E80;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg1 + arg1->unk04);
    mesh->parts = (u32 *)((u8 *)arg1 + arg1->unk08);
    mesh->unk008 = (u8 *)arg1 + arg1->unk0C;
    mesh->unk00C.u = (u16 *)((u8 *)arg1 + arg1->unk10);
    arg0->parts.unk13E = 0x1000;
    slot->unk084 = (u8 *)entry; // unk084 is a byte pointer in the shared slot struct
    entry->unk2 = arg2;
    entry->unk30 = (u8 *)arg1 + arg1->unk10;
}

void func_801B241C(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801B2450(EffectEntity *entity) {
    func_801B235C_arg0 *task = (func_801B235C_arg0 *)entity;
    BattleEffectSlot *slot = &task->parts.unk30;
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&slot->unk060, &slot->unk060.unk00C) == 1) {
        entity->unk138++;
        func_800BCF6C(&slot->unk060, &slot->unk060.unk00C, slot->unk060.unk00C.unk0.b);
        result = 1;
    }
    return result;
}

s32 func_801B24EC(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801B254C(func_801B235C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801B254C_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801B254C_scratch));
    attachment = &slot->unk060;
    RotMatrixYXZ((SVECTOR *)&slot->unkC, &slot->mtx);
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    ScaleMatrix(&slot->mtx, &arg0->parts.unk114);
    CompMatrix(&D_800F02C8, &slot->mtx, &scratch->unk0);
    func_800BD1B4(attachment, &scratch->unk0);
    scratch->unk20.unk04 = arg1;
    scratch->unk20.unk14 = 0;
    scratch->unk20.unk16 = 0;
    scratch->unk20.unk18 = 320;
    scratch->unk20.unk1A = 216;
    scratch->unk20.unk1C.word = slot->unk028.word;
    scratch->unk20.unk28 = scratch->unk20.unk29 = scratch->unk20.unk2A = slot->unk7;
    scratch->unk20.unk24 = 0;
    scratch->unk20.unk20 = slot->unk07C;
    scratch->unk20.unk10 = D_801EA850;
    arg2 = func_800BB1B4(attachment->mesh, &scratch->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800BBE48(slot);
    if (arg0->parts.unk13E != ONE) {
        centre.vx = (slot->unk03A + slot->unk034) / 2;
        centre.vz = (slot->unk03E + slot->unk038) / 2;
        slot->unk034 = centre.vx + ((slot->unk034 - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk03A = centre.vx + ((slot->unk03A - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk038 = centre.vz + ((slot->unk038 - centre.vz) * arg0->parts.unk13E) / 4096;
        slot->unk03E = centre.vz + ((slot->unk03E - centre.vz) * arg0->parts.unk13E) / 4096;
    }
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK20)) {
        arg2 = func_800BC060(slot, D_800FA5E8->unk4064, 16, arg2);
    }
    func_800B36B8(sizeof(func_801B254C_scratch));
    return arg2;
}

static void func_801B27F0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801B2808(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801B2808_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801B2808_record *)(entry->unk30 + entry->unk30[arg1]);
    uv = record->unk5[arg2];
    n = record->unk0;
    for (i = 0; i < 12; i++) {
        if ((entry->unk2 >> i) & 1) {
            if (--n == -1) {
                n = i;
                break;
            }
        }
    }
    x = 832 - (n / 2) * 64;
    y = (n & 1) * 128;
    rect.x = uv[0] + x;
    rect.y = uv[1] + y + 256;
    rect.w = record->unk3;
    rect.h = record->unk4;
    func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
}

#ifdef NON_MATCHING
void func_801B2918(EffectEntity *entity) {
    EffectEntityUnk110 *table = entity->unk110;

    if (table == NULL) {
        return;
    }
    if (entity->unk132 != 0) {
        if (--entity->unk132 > 0) {
            return;
        }
        entity->unk12C++;
    }
    entity->unk130 = table[entity->unk12C].unk0;
    entity->unk132 = table[entity->unk12C].unk2;
    if (entity->unk130 == 0xFF) {
        entity->unk110 = NULL;
        return;
    }
    if (entity->unk130 == 0xFE) {
        entity->unk12C = 0;
        entity->unk130 = table[0].unk0;
        entity->unk132 = table[entity->unk12C].unk2;
    }
    func_801B2808(&((func_801B235C_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2918);
#endif

static void func_801B29F8(EffectEntity *arg0, void *arg1, func_801B235C_arg1 *arg2, u16 arg3) {
    func_801B235C(effectSpawnTask(&D_801EFC5C, arg1, sizeof(func_801B235C_arg0), arg0), arg2, arg3);
}

static void func_801B2A50(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    D_800FA5F0 = (s32)line;
}

static void func_801B2BE0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B2A50(&pos);
}

void func_801B2C18(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801E321C >= 63) {
            D_801E321C = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801E321C < 0) {
            D_801E321C = 0;
        }
    }
    if (buttons & PADLright) {
        D_801E321E += 0x100;
        if (D_801E321E > ONE) {
            D_801E321E = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801E321E -= 0x100;
        if (D_801E321E < 0) {
            D_801E321E = 0;
        }
    }
    func_801B2BE0(arg0, D_801E321C, D_801E321E);
}
