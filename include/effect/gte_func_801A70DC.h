#ifndef EFFECT_GTE_FUNC_801A70DC_H
#define EFFECT_GTE_FUNC_801A70DC_H

// Load only the x and y of V0.
#define gte_func_801A70DC_ld(r0) __asm__ volatile ( \
    "lwc2   $0, 0( %0 )" \
    : \
    : "r"(r0))

// Store IR1 and IR2 as two halfwords.
#define gte_func_801A70DC_st(r0) __asm__ volatile ( \
    "mfc2   $12, $9;" \
    "mfc2   $13, $10;" \
    "sh     $12, 0( %0 );" \
    "sh     $13, 2( %0 )" \
    : \
    : "r"(r0) \
    : "$12", "$13", "memory")

#endif
