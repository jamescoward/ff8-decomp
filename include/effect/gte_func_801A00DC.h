#ifndef EFFECT_GTE_FUNC_801A00DC_H
#define EFFECT_GTE_FUNC_801A00DC_H

// Store IR1 alone, as a word.
#define gte_func_801A00DC(r0) __asm__ volatile ( \
    "swc2   $9, 0( %0 )" \
    : \
    : "r"(r0) \
    : "memory")

#endif
