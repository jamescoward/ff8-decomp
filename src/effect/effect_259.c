#include "common.h"
#include "effect/effect_259.h"

// The original is one jump with no stack frame, which the compiler doesn't make.
#ifdef NON_MATCHING
func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A3F44(arg0);
}
#else
INCLUDE_ASM("asm/ovl/effect_259/nonmatchings/effect_259", func_801A0000);
#endif
