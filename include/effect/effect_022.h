#ifndef EFFECT_EFFECT_022_H
#define EFFECT_EFFECT_022_H

#include "effect.h"
#include "effect/effect_022_0D00.h"
#include "effect/effect_022_4C7C.h"
#include "effect/lib/particle.h"
#include "effect/lib/tint.h"

typedef struct {
    /** 0x00 */ u8 pad000[0x1C];
    /** 0x1C */ s16 unk01C;
    /** 0x1E */ s16 unk01E;
    /** 0x20 */ s16 unk020;
    /** 0x22 */ u8 pad022[0x30 - 0x22];
    /** 0x30 */ VECTOR unk030;
    /** 0x40 */ u8 pad040[0x58 - 0x40];
    /** 0x58 */ s16 unk058;
    /** 0x5A */ s16 unk05A;
    /** 0x5C */ s16 unk05C;
    /** 0x5E */ u8 pad05E[0x60 - 0x5E];
    /** 0x60 */ s16 unk060;
    /** 0x62 */ s16 unk062;
    /** 0x64 */ s16 unk064;
    /** 0x66 */ u8 pad066[0x68 - 0x66];
    /** 0x68 */ s16 unk068;
    /** 0x6A */ u8 pad06A[0x70 - 0x6A];
} func_801A722C_arg0;

extern u8 D_801A8F80[];
extern func_801A0DD0_arg0 D_801A90C4;
extern func_801A0DD0_arg0 *D_801A9944[];
extern BattleSpriteAnim D_801A9950;
extern BattleSpriteAnim D_801A9AFC;
extern BattleSpriteAnim D_801A9CA8;
extern BattleSpriteAnim D_801A9E1C;
extern BattleSpriteAnim D_801A9F90;
extern BattleSpriteAnim D_801AA0D4;
extern BattleSpriteAnim D_801AA234;
extern EffectPointSet D_801AA6C0;
extern EffectPointSet D_801AC818;
extern EffectPointSet *D_801AD3A8[];
extern EffectPointSet D_801AD3C4;
extern EffectPointSet D_801AE264;
extern EffectPointSet D_801B328C;
extern EffectPointSet D_801B412C;
extern EffectPointSet *D_801BA9DC[];
extern u8 D_801BA9F0;
extern u8 D_801BB308;
extern u8 D_801C7308;
extern EffectTintStep D_801E3D38[];
extern u8 D_801E3D48[];
extern u8 D_801E3D68[];
extern u8 D_801E3D88[];
extern u8 D_801E3DA8[];
extern u8 *D_801E3DE0;
extern u8 *D_801E3DE4;
extern s32 D_801E3DE8;
extern s32 D_801E3EB8;
extern s32 D_801E3EC8;
extern func_800B2A84_List D_801E40F8;
extern s32 D_801E4108;
extern func_800B2A84_List D_801E4338;
extern s32 D_801E4348;
extern func_800B2A84_List D_801EC688;
extern s32 D_801EC698;
extern func_800B2A84_List D_801ED278;
extern s32 D_801ED288;
extern func_800B2A84_List D_801ED308;
extern EffectRenderPart D_801ED318;
extern s32 D_801ED348;
extern s32 D_801F3108;
extern EffectRender D_801F3118;

void func_801A568C(EffectEntity *arg0, s16 arg1);
void func_801A5724(EffectEntity *arg0);
void func_801A5820(EffectEntity *arg0, s16 arg1);
s32 func_801A6AC0(func_801A66D4_arg0 *arg0);
void func_801A6BC0(EffectEntity *arg0);
void func_801A6C48(EffectEntity *arg0);
void func_801A6CFC(EffectEntity *arg0);
s32 func_801A6D04(EffectEntity *arg0);
void func_801A6DD0(EffectEntity *arg0);
void func_801A6E50(EffectEntity *arg0);
s32 func_801A6F20(EffectEntity *arg0);
void func_801A6FCC(EffectEntity *arg0);
void func_801A700C(EffectEntity *arg0);
s32 func_801A70A0(EffectEntity *arg0);
s32 func_801A722C(EffectEntity *arg0);
s32 func_801A7580(EffectEntity *arg0);
void func_801A813C(EffectEntity *arg0);
void func_801A8184(EffectEntity *arg0);
void func_801A81E0(EffectEntity *arg0);
void func_801A8210(EffectEntity *arg0);
void func_801A824C(EffectEntity *arg0);
void func_801A8368(EffectEntity *entity);
s32 func_801A8ACC(EffectEntity *arg0);
void func_801A8C00(EffectEntity *arg0);
void func_801A8C14(EffectEntity *arg0);
void func_801A8C6C(EffectEntity *arg0);
void func_801A8CBC(EffectEntity *arg0);
s32 func_801A8CF4(EffectEntity *arg0);

#endif /* EFFECT_EFFECT_022_H */
