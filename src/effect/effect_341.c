#include "common.h"
#include "effect/effect_341.h"

// The original is one jump with no stack frame, which the compiler doesn't make.
#ifdef NON_MATCHING
func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2BAC(arg0);
}
#else
INCLUDE_ASM("asm/ovl/effect_341/nonmatchings/effect_341", func_801A0000);
#endif
