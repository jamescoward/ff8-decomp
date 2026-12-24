#ifndef EFFECT_LIB_POSE_H
#define EFFECT_LIB_POSE_H

#include "effect.h"

/**
 * @file pose.h
 * @brief Walk a pose script and hand each posed part to a callback.
 */

/** @brief A posed model: a header naming the part list behind it. */
typedef struct {
    /* 0x00 */ s32 unk000;
    /* 0x04 */ s32 partsOffset;
} EffectPoseModel;

/**
 * Pose channel flags
 *
 * EffectPosePart::flags carries one trio per channel: the channel is
 * keyed, it also carries a velocity, it also carries an acceleration. The
 * trios are the translation, the rotation, the scale and the colour, in the
 * order effectPoseWalk walks them; the top two bits are single channels
 * of their own, the depth ramp and the vertex-animation cursor.
 */
#define EFFECT_POSE_KEY0 0x1
#define EFFECT_POSE_VEL0 0x2
#define EFFECT_POSE_ACC0 0x4
#define EFFECT_POSE_KEY1 0x8
#define EFFECT_POSE_VEL1 0x10
#define EFFECT_POSE_ACC1 0x20
#define EFFECT_POSE_SCALE_KEY 0x40
#define EFFECT_POSE_SCALE_VEL 0x80
#define EFFECT_POSE_SCALE_ACC 0x100
#define EFFECT_POSE_KEY3 0x200
#define EFFECT_POSE_VEL3 0x400
#define EFFECT_POSE_ACC3 0x800
#define EFFECT_POSE_DEPTH 0x1000
#define EFFECT_POSE_ANIM 0x2000

// One animated part of a posed model; its flags size its pose slot.
typedef struct {
    /* 0x00 */ s32 unk000;
    /* 0x04 */ s32 flags;
} EffectPosePart;

// The part list a posed model carries, each part at a byte offset.
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 unk004;
    /* 0x08 */ s32 offsets[1];
} EffectPoseParts;

/**
 * @brief One posed part, rebuilt from the pose script for every draw.
 *
 * @ref effectPoseWalk zeroes this, walks the script into it and hands it to the
 * per-part callback; the fields past @c colour are the animation cursor.
 */
typedef struct {
    /* 0x00 */ s16 index;    /**< The part's own slot in the pose script. */
    /* 0x02 */ s16 mesh;     /**< Which of the model's meshes it draws. */
    /* 0x04 */ u32 unk004;   /**< The part entry's header word; @c mesh is its low byte. */
    /* 0x08 */ s16 pos[3];
    /* 0x0E */ u8 pad00E[0x10 - 0xE];
    /* 0x10 */ s16 rot[3];
    /* 0x16 */ u8 pad016[0x18 - 0x16];
    /* 0x18 */ s16 scale[3];
    /* 0x1E */ u8 pad01E[0x20 - 0x1E];
    /* 0x20 */ CVECTOR colour;
    /* 0x24 */ s16 depth;
    /* 0x26 */ s16 weight;   /**< Blend between @c frameA and @c frameB. */
    /* 0x28 */ s16 frameA;
    /* 0x2A */ s16 frameB;
} EffectPartPose; /* 0x2C */

#define EFFECT_PART_POSE_UNK004_FLAG_100 0x100
#define EFFECT_PART_POSE_UNK004_FLAG_200 0x200
#define EFFECT_PART_POSE_UNK004_FLAG_400 0x400
#define EFFECT_PART_POSE_UNK004_FLAG_800 0x800
#define EFFECT_PART_POSE_UNK004_FLAG_1000 0x1000
#define EFFECT_PART_POSE_UNK004_FLAG_2000 0x2000
#define EFFECT_PART_POSE_UNK004_FLAG_4000 0x4000
#define EFFECT_PART_POSE_UNK004_FLAG_8000 0x8000
#define EFFECT_PART_POSE_UNK004_FLAG_10000 0x10000
#define EFFECT_PART_POSE_UNK004_FLAG_20000 0x20000
#define EFFECT_PART_POSE_UNK004_FLAG_40000 0x40000
#define EFFECT_PART_POSE_UNK004_FLAG_80000 0x80000

/** @brief What one pose walk draws: the matrix, its colours and its texture. */
typedef struct {
    /* 0x00 */ MATRIX *m;
    /* 0x04 */ u32 *colours;
    /* 0x08 */ void *unk08;
    /* 0x0C */ s32 unk00C;
    /* 0x10 */ s16 unk010;
    /* 0x12 */ u8 pad012[0x14 - 0x12];
} EffectDrawRequest; /* 0x14 */

/** @brief What @ref effectPoseWalk hands each part it has posed to. */
typedef void (*EffectPartFn)(s32 *pose, EffectPartPose *part,
                             EffectDrawRequest *req);

/**
 * @brief Clear @p size bytes of pose state at @p out and seed it from @p model.
 */
void effectPoseInit(EffectPoseModel *model, s32 *out, s32 size);

/** @brief Walk one pose script and hand every part it poses to @p fn. */
s32 effectPoseWalk(s32 *pose, EffectPartFn fn, EffectDrawRequest *req);

#endif /* EFFECT_LIB_POSE_H */
