#ifndef EFFECT_GTE_FUNC_801A2144_H
#define EFFECT_GTE_FUNC_801A2144_H

// Load V0 from three halfwords that need no word alignment.
#define gte_func_801A2144_ld(r0) __asm__ volatile ( \
    "lhu    $12, 0( %0 );" \
    "lhu    $13, 2( %0 );" \
    "lhu    $14, 4( %0 );" \
    "sll    $13, $13, 16;" \
    "or     $12, $12, $13;" \
    "mtc2   $12, $0;" \
    "mtc2   $14, $1" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14")

// Store IR1 to IR3 to an SVECTOR and clear its pad.
#define gte_func_801A2144_st(r0) __asm__ volatile ( \
    "mfc2   $12, $9;" \
    "mfc2   $13, $10;" \
    "mfc2   $14, $11;" \
    "sh     $12, 0( %0 );" \
    "sh     $13, 2( %0 );" \
    "andi   $14, $14, 0xFFFF;" \
    "sw     $14, 4( %0 )" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14", "memory")

#endif
