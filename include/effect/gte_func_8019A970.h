#ifndef EFFECT_GTE_FUNC_8019A970_H
#define EFFECT_GTE_FUNC_8019A970_H

// Set the diagonal of the rotation matrix to the low halfword of r0.
#define gte_func_8019A970(r0) __asm__ volatile ( \
    "andi   $12, %0, 0xFFFF;" \
    "ctc2   $12, $0;" \
    "ctc2   $12, $2;" \
    "ctc2   $12, $4" \
    : \
    : "r"(r0) \
    : "$12")

#endif
