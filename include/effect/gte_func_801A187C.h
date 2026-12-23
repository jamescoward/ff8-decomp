#ifndef EFFECT_GTE_FUNC_801A187C_H
#define EFFECT_GTE_FUNC_801A187C_H

// Load the halfword at r0 into IR0.
#define gte_func_801A187C(r0) __asm__ volatile ( \
    "lh     $12, 0( %0 );" \
    "nop;" \
    "mtc2   $12, $8" \
    : \
    : "r"(r0) \
    : "$12")

#endif
