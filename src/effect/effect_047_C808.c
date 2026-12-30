/**
 * @file effect_047_C808.c
 * @brief Curse
 */
#include "common.h"
#include "effect/effect_047_C808.h"
#include "effect.h"
#include "effect/effect_047.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_047_B668.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "effect/effect_047_1D78.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/rot.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object13.h"

void func_801AFA0C(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

static void func_801AECD4(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x288-byte task that func_801AD6C4 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[125];
} func_801AD6C4_task;

static s32 func_801AD0A4(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_801AC90C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_801AD73C(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801AD0A4_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801AD0A4_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801AD0A4_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801AD0A4_colour *colour;
    func_801AD0A4_depth *depth;
    func_801AD0A4_anim *anim;
} func_801AD0A4_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801AD0A4_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801AD0A4_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801AD0A4_depthKey *depth;
    func_801AD0A4_animKey *anim;
} func_801AD0A4_table;

static s32 *func_801ACE98(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801ACE30_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ACE30_arg1;

static void func_801ACE30(s32 arg0, func_801ACE30_arg1 *arg1, s32 *arg2);

#define FUNC_801ACDC8_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801ACDC8_arg1;

static void func_801ACDC8(s32 arg0, func_801ACDC8_arg1 *arg1, s16 *arg2);

void func_801AEB44(SVECTOR *arg0);

static s32 func_801AF738(EffectEntity *entity);

void func_801AF730(EffectEntity *entity);

void func_801AF708(EffectEntity *entity);

void func_801AF6C8(EffectEntity *entity);

void func_801AF648(EffectEntity *entity);

static void func_801AF5D0(EffectEntity *entity);

void func_801AF044(EffectEntity *entity);

static void func_801AEFE8(EffectEntity *entity);

void func_801AEFA4(EffectEntity *entity);

static void func_801AEF48(EffectEntity *entity);

static void func_801AEEFC(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AEA9C(EffectEntity *entity);

void func_801AEA54(EffectEntity *entity);

static void func_801AE9F8(EffectEntity *entity);

void func_801AE8A0(EffectEntity *entity);

void func_801AE7FC(EffectEntity *entity);

static void func_801AE60C(EffectEntity *entity);

void func_801AE564(EffectEntity *entity);

static void func_801AE4C0(EffectEntity *entity);

static void func_801AE288(EffectEntity *entity);

s32 func_801AE0F8(void);

void func_801ADE44(EffectEntity *entity);

void func_801ADDFC(EffectEntity *entity);

static void func_801ADCE4(EffectEntity *entity);

void func_801ADC3C(EffectEntity *entity);

void func_801ADBF4(EffectEntity *entity);

static void func_801ADB70(EffectEntity *entity);

void func_801ADAC8(EffectEntity *entity);

void func_801ADA80(EffectEntity *entity);

static void func_801AD9FC(EffectEntity *entity);

static void func_801ADEEC(s32 arg0);

static void func_801ADFFC(s32 arg0);

static void func_801AE14C(void);

static void func_801AE234(void);

static void func_801AF1D8(EffectEntity *entity);

static s32 func_801AF3FC(EffectEntity *entity);

void func_801AC808(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801AC90C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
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
        func_801AC808((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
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
    prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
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
    g_effectPrimCursor = func_801A5100(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

static void func_801ACC48(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801ACDC8(s32 arg0, func_801ACDC8_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801ACDC8_END) {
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

static void func_801ACE30(s32 arg0, func_801ACE30_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801ACE30_END) {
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

static s32 *func_801ACE98(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801D93D4 != 0) {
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
        func_801ACE30(arg4, (func_801ACE30_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801ACE30(arg4, (func_801ACE30_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801ACE30(arg4, (func_801ACE30_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801AD0A4(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801AD0A4_table depthTab;
    func_801AD0A4_table animTab;
    u8 *entry;
    func_801AD0A4_slot slot;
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
        slot.word = func_801ACE98(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801ACE98(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801ACE98(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801D93D4 != 0) {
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
            func_801ACDC8(arg0[1], (func_801ACDC8_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801ACDC8(arg0[1], (func_801ACDC8_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801ACDC8(arg0[1], (func_801ACDC8_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801D93D4 == 0) {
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
                if (depthKey == FUNC_801ACDC8_END) {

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
            if (D_801D93D4 == 0) {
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
                if (animKey == FUNC_801ACDC8_END) {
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
    if (D_801D93D4 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

void func_801AD6C4(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AD6C4_task *task;

    task = effectSpawnTask(&D_801DCC70, arg1, sizeof(func_801AD6C4_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_801AD73C(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801D9F10;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801AD0A4(arg0->unk94, func_801AC90C, (EffectDrawRequest *)&req);
}

void func_801AD86C(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D9F10;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801AD0A4(arg0->unk94, func_801AC90C, (EffectDrawRequest *)&req);
}

void func_801AD998(EffectEntity *entity) {
    func_801AD6C4_task *task = (func_801AD6C4_task *)entity;
    func_801AC90C_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801D9F10;
    func_801AD0A4(task->unk94, func_801AC90C, (EffectDrawRequest *)&req);
}

static void func_801AD9FC(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot;

    func_801ACC48(task->unk74, task->unk94, task->unk78);
    slot = func_801A20D4(56);
    if (slot != NULL) {
        func_800B3960(slot, 15, 0, &task->unk1C);
    }
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk88 = -256;
    func_801AD73C(task);
    entity->pc++;
}

void func_801ADA80(EffectEntity *entity) {
    if (func_801AD73C((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADAC8(EffectEntity *entity) {
}

static s32 func_801ADAD0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD9FC, func_801ADA80, func_801ADAC8 };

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

static void func_801ADB70(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot;

    func_801ACC48(task->unk74, task->unk94, task->unk78);
    slot = func_801A20D4(55);
    if (slot != NULL) {
        func_800B3960(slot, 15, 0, &task->unk1C);
    }
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk88 = -256;
    func_801AD73C(task);
    entity->pc++;
}

void func_801ADBF4(EffectEntity *entity) {
    if (func_801AD73C((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADC3C(EffectEntity *entity) {
}

static s32 func_801ADC44(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADB70, func_801ADBF4, func_801ADC3C };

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

static void func_801ADCE4(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot;
    SVECTOR a;
    SVECTOR b;

    if (task->unk24 >= 15) {
        func_801ACC48(task->unk74, task->unk94, task->unk78);
        slot = func_801A20D4(55);
        if (slot != NULL) {
            func_800B3960(slot, 15, 0, &a);
            slot = func_801A20D4(56);
            if (slot != NULL) {
                func_800B3960(slot, 15, 0, &b);
                task->unk1C.vx = (a.vx + b.vx) / 2;
                task->unk1C.vy = (a.vy + b.vy) / 2;
                task->unk1C.vz = (a.vz + b.vz) / 2;
            }
        }
        task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
        task->unk88 = -128;
        func_801AD73C(task);
        task->unk29++;
    }
}

void func_801ADDFC(EffectEntity *entity) {
    if (func_801AD73C((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADE44(EffectEntity *entity) {
}

static s32 func_801ADE4C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADCE4, func_801ADDFC, func_801ADE44 };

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

static void func_801ADEEC(s32 arg0) {
    if (arg0 == 0) {
        if (D_801D93D0 == 1) {
            D_801D93D0 = 0;
            D_801D93D4 = 0;
            func_800C5338(0);
        }
    } else {
        if (D_801D93D0 == 0) {
            D_801D93D0 = 1;
            D_801D93D4 = 1;
            func_800C5338(1);
        }
    }
}

void func_801ADF58(s32 arg0) {
    if (arg0 == 0) {
        if (D_801D93D0 == 1) {
            D_801D93D0 = 0;
            D_801D93D4 = 0;
        }
    } else {
        if (D_801D93D0 == 0) {
            D_801D93D0 = 1;
            D_801D93D4 = 1;
        }
    }
}

void func_801ADFA0(s32 arg0) {
    func_800BB084(D_801D9560->unkC);
    D_801D955C->unk164 = 0;
}

void func_801ADFD4(s32 arg0) {
    D_801D955C->unk100 += D_801D9560->unk8;
    D_801D955C->unk164 = 0;
}

static void func_801ADFFC(s32 arg0) {
    func_800C49A8(D_801D9560->unkC, &D_801D955C->unk16A);
    D_801D955C->unk164 = 0;
}

void func_801AE044(s32 arg0) {
    D_801D955C->unk100 += D_801D9560->unk8;
    D_801D955C->unk16A = 1;
    D_801D955C->unk164 = 0;
}

void func_801AE078(s32 arg0) {
    D_801D955C->unk164 = 0;
}

void func_801AE088(s32 arg0) {
    D_801D955C->unk164 = 0;
}

void func_801AE098(s32 arg0) {
    D_801D955C->unk164 = 0;
}

void func_801AE0A8(s32 arg0) {
    D_801D955C->unk164 = 0;
}

void func_801AE0B8(s32 arg0) {
    D_801D955C->unk164 = 0;
}

void func_801AE0C8(s32 arg0) {
    D_801D955C->unk164 = 0;
}

void func_801AE0D8(s32 arg0) {
    D_801D955C->unk164 = 0;
}

void func_801AE0E8(s32 arg0) {
    D_801D955C->unk164 = 0;
}

s32 func_801AE0F8(void) {
    if (D_801D955C->unk166 == 0) {
        if (D_801D9560->unk0 == 0) {
            D_801D955C->unk166 = 1;
            D_801D9560++;
            return 1;
        }
        return 0;
    }
    return 0;
}

static void func_801AE14C(void) {
    D_801D9560 = D_801D936C;
    D_801D955C = &D_801D93F0;
    effectZeroWords(D_801D955C, 0x16C);
    D_801D955C->unk100 = D_801D93E0;
    D_801D93E0 += 0xA000;
    D_801D955C->unk114[0] = PSX_RAM(u8, 0x801F0000);
    D_801D955C->unk114[1] = PSX_RAM(u8, 0x801F0000);
    D_801D955C->unk114[2] = PSX_RAM(u8, 0x801F0000);
    D_801D955C->unk114[3] = PSX_RAM(u8, 0x801F0000);
    D_801D955C->unk104[0] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk104[1] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk104[2] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk104[3] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk124[0] = PSX_RAM(u8, 0x801F0000);
    D_801D955C->unk124[1] = PSX_RAM(u8, 0x801F1BA0);
    D_801D955C->unk124[2] = PSX_RAM(u8, 0x801F2824);
    D_801D955C->unk124[3] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk124[4] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk124[5] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk124[6] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk124[7] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk144[0] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk144[1] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk144[2] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk144[3] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk144[4] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk144[5] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk144[6] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk144[7] = PSX_RAM(u8, 0x801F530C);
    D_801D955C->unk164 = 0;
    D_801D955C->unk166 = 0;
}

static void func_801AE234(void) {
    D_801D955C->unk0[D_801D955C->unk168] = D_801D9560->unkC;
    D_801D955C->unk80[D_801D955C->unk168] = D_801D9560->unkC + D_801D9560->unk8;
    D_801D955C->unk168++;
}

static void func_801AE288(EffectEntity *entity) {
    switch (D_801D9560->unk0) {
    case 0:
        D_801D955C->unk166 = 0;
        break;
    case 1:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk100;
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801ADFA0);
        entity->pc++;
        break;
    case 2:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk104[D_801D9560->unk4];
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801AE078);
        func_801AE234();
        entity->pc++;
        break;
    case 3:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk124[D_801D9560->unk4];
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801AE098);
        func_801AE234();
        entity->pc++;
        break;
    case 4:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk144[D_801D9560->unk4];
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801AE0B8);
        func_801AE234();
        entity->pc++;
        break;
    case 5:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk114[D_801D9560->unk4];
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801AE0D8);
        func_801AE234();
        entity->pc++;
        break;
    case 6:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk100;
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801ADFFC);
        entity->pc++;
        break;
    case 0xFF:
        D_801D955C->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

static void func_801AE4C0(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801D9560->unk0 == 6) {
        if (D_801D955C->unk164 == 0 && D_801D955C->unk16A != 0) {
            D_801D955C->unk16A = 0;
            D_801D9560++;
            entity->pc--;
        }
    } else if (D_801D955C->unk164 == 0) {
        D_801D9560++;
        entity->pc--;
    }
}

void func_801AE564(EffectEntity *entity) {
}

static s32 func_801AE56C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE288, func_801AE4C0, func_801AE564 };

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

static void func_801AE60C(EffectEntity *entity) {
    switch (D_801D9560->unk0) {
    case 0:
        D_801D9560++;
        D_801D955C->unk166 = 1;
        break;
    case 1:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk100;
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801ADFD4);
        entity->pc++;
        break;
    case 2:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk104[D_801D9560->unk4];
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801AE088);
        entity->pc++;
        break;
    case 3:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk124[D_801D9560->unk4];
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801AE0A8);
        entity->pc++;
        break;
    case 4:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk144[D_801D9560->unk4];
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801AE0C8);
        entity->pc++;
        break;
    case 5:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk114[D_801D9560->unk4];
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801AE0E8);
        entity->pc++;
        break;
    case 6:
        D_801D955C->unk164 = 1;
        D_801D9560->unkC = D_801D955C->unk100;
        func_8009B5C4(D_801D9560->unk2, D_801D9560->unkC, 0, func_801AE044);
        entity->pc++;
        break;
    case 0xFF:
        D_801D955C->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801AE7FC(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801D9560->unk0 == 6) {
        if (D_801D955C->unk164 == 0 && D_801D955C->unk16A != 0) {
            D_801D955C->unk16A = 0;
            D_801D9560++;
            entity->pc--;
        }
    } else if (D_801D955C->unk164 == 0) {
        D_801D9560++;
        entity->pc--;
    }
}

void func_801AE8A0(EffectEntity *entity) {
}

static s32 func_801AE8A8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE60C, func_801AE7FC, func_801AE8A0 };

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

void func_801AE948(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801D955C->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        effectTextHex((u32)D_801D955C->unk0[i]);
        effectTextHex((u32)D_801D955C->unk80[i]);
        effectTextNewline();
    }
}

static void func_801AE9F8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AEA54(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AEA9C(EffectEntity *entity) {
}

static s32 func_801AEAA4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE9F8, func_801AEA54, func_801AEA9C };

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

void func_801AEB44(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = g_effectPrimCursor;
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
    g_effectPrimCursor = line;
}

static void func_801AECD4(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AEB44(&pos);
}

void func_801AED0C(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D93BC >= 63) {
            D_801D93BC = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D93BC < 0) {
            D_801D93BC = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D93BE += 0x100;
        if (D_801D93BE > ONE) {
            D_801D93BE = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D93BE -= 0x100;
        if (D_801D93BE < 0) {
            D_801D93BE = 0;
        }
    }
    func_801AECD4(arg0, D_801D93BC, D_801D93BE);
}

void func_801AEE20(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AFD8C, sizeof(D_801AFD8C_Struct));
    D_801AFD8C->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AFD8C->unk0.vx = 0;
    D_801AFD8C->unk0.vy = 0;
    D_801AFD8C->unk0.vz = 0;
    delta.vx = D_801AFD8C->unk8.vx - D_801AFD8C->unk0.vx;
    delta.vz = D_801AFD8C->unk8.vz - D_801AFD8C->unk0.vz;
    D_801AFD8C->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

static void func_801AEEFC(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

static void func_801AEF48(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x600) {
        entity->pos.vx = 0x600;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801AEFA4(EffectEntity *entity) {
    if (func_801A0324(3) != 0) {
        entity->pc++;
    }
}

static void func_801AEFE8(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= EFFECT_TINT_STEP;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801AF044(EffectEntity *entity) {
}

static s32 func_801AF04C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEEFC, func_801AEF48, func_801AEFA4,
                                  func_801AEFE8, func_801AF044 };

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

void func_801AF0FC(EffectEntity *entity) {
    if (func_801A025C(1) != 0) {
        entity->pc++;
    }
}

void func_801AF140(EffectEntity *entity) {
    if (func_801A0324(1) != 0) {
        func_800C4764(D_801AFD90, 0, 128);
        entity->pc++;
    }
}

static void func_801AF194(EffectEntity *entity) {
    if (func_801AE0F8() == 1) {
        entity->pc++;
    }
}

static void func_801AF1D8(EffectEntity *entity) {
    if (D_801D955C->unk166 == 0) {
        func_801ADEEC(0);
        entity->pc++;
    } else if (D_801AFD8C->unk46 >= 53) {
        func_801ADEEC(1);
    }
}

static void func_801AF254(EffectEntity *entity) {
    if (D_801AFD8C->unk46 >= 54) {
        entity->pc++;
    }
}

void func_801AF28C(EffectEntity *entity) {
    if (func_801A025C(2) != 0) {
        entity->pc++;
    }
}

void func_801AF2D0(EffectEntity *entity) {
    if (func_801A0324(2) != 0) {
        entity->pc++;
    }
}

void func_801AF314(EffectEntity *entity) {
    if (D_801AFD8C->unk46 >= 51) {
        D_801AFD8C->unk48 = 1;
        entity->pc++;
    }
}

void func_801AF350(EffectEntity *entity) {
    if (func_801A025C(3) != 0) {
        entity->pc++;
    }
}

void func_801AF394(EffectEntity *entity) {
    if (func_801A0324(3) != 0) {
        entity->pc++;
    }
}

static void func_801AF3D8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF3F4(EffectEntity *entity) {
}

static s32 func_801AF3FC(EffectEntity *entity) {
    EffectHandler handlers[12] = {
        func_801AF0FC, func_801AF140, func_801AF194, func_801AF1D8, func_801AF254, func_801AF28C,
        func_801AF2D0, func_801AF314, func_801AF350, func_801AF394, func_801AF3D8, func_801AF3F4
    };

    func_801A02A0(entity);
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

void func_801AF4C0(EffectEntity *entity) {
}

void func_801AF4C8(EffectEntity *entity) {
    s32 count = D_801AFD8C->unk40;

    switch (count) {
    case 1:
        func_801AD6C4(entity, func_801ADAD0, &D_801DE630, 0x154, 0, 0);
        func_801AD6C4(entity, func_801ADC44, &D_801E1468, 0x154, count, 0);
        func_801AD6C4(entity, func_801ADE4C, &D_801E42A0, 0x1F4, 2, 0);
        effectSpawnTask(&D_801DC4C0, func_801AF04C, 0xB0, entity);
        break;
    case 2:
        effectStartChildScript(entity, func_801AEAA4, D_801DCCA0, 0, 0, 0);
        break;
    }
}

static void func_801AF5D0(EffectEntity *entity) {
    func_801AEE20(entity);
    func_801AE14C();
    effectSpawnTask(&D_801D95D0, func_801AE56C, 48, entity);
    effectSpawnTask(&D_801D9720, func_801AF3FC, 72, entity);
    entity->pc++;
}

void func_801AF648(EffectEntity *entity) {
    if (D_801AFD8C->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF6C8(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AFD8C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF708(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF730(EffectEntity *entity) {
}

static s32 func_801AF738(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF5D0, func_801AF648, func_801AF6C8,
                                  func_801AF708, func_801AF730 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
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

static void func_801AF7F8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF80C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF820(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D93E0;
        D_801D93E0 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D93E0;
        D_801D93E0 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AF890(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D9F00, func_801AF738, 0x58, entity);
    entity->pc++;
}

static void func_801AF8E8(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->unk02E++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801AF948(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF95C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF984(EffectEntity *entity) {
    func_800B2FF8(D_801B0144, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF9C8(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF9F0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AFA0C(EffectEntity *entity) {
}

s32 func_801AFA14(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AF7F8, func_801AF80C, func_801AF820, func_801AF890, func_801AF8E8,
        func_801AF948, func_801AF95C, func_801AF984, func_801AF9C8, func_801AF9F0,
        func_801AFA0C
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        D_801D8F20 = D_801D9CA8;
        D_801D9CA4 = (s32)D_801D9CB0;
    } else {
        D_801D8F20 = D_801D9CAC;
        D_801D9CA4 = (s32)D_801D9CB4;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D9F00);
    entity->unk05E += func_800B2B68(&D_801D9720);
    entity->unk05E += func_800B2B68(&D_801D95D0);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DC4C0);
    entity->unk05E += func_800B2B68(&D_801DCC70);
    entity->unk05E += func_800B2B68(&D_801D99B0);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait == 0) {
            effectReleaseWait(entity);
            return 2;
        }
    }
    return 0;
}
