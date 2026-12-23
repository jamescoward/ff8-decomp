#ifndef EFFECT_GTE_FUNC_801A459C_H
#define EFFECT_GTE_FUNC_801A459C_H

// Load V0 from three halfwords, which don't have to be word aligned.
#define gte_func_801A459C(r0) __asm__ volatile ( \
    "lhu    $12, 0( %0 );" \
    "lhu    $13, 2( %0 );" \
    "nop;" \
    "sll    $13, $13, 16;" \
    "or     $12, $12, $13;" \
    "lhu    $13, 4( %0 );" \
    "mtc2   $12, $0;" \
    "mtc2   $13, $1" \
    : \
    : "r"(r0) \
    : "$12", "$13")

#endif
