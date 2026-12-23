#ifndef EFFECT_GTE_FUNC_801A0370_H
#define EFFECT_GTE_FUNC_801A0370_H

// Load the difference of two SVECTORs, r0 - r1, into IR1 to IR3. r1's x, y and z stay in $13 to $15
// for gte_func_801A0370_st, so no C that needs those registers may come between the two.
#define gte_func_801A0370_ld(r0, r1) __asm__ volatile ( \
    "lhu    $12, 0( %0 );" \
    "lhu    $13, 0( %1 );" \
    "nop;" \
    "sub    $12, $12, $13;" \
    "mtc2   $12, $9;" \
    "lhu    $12, 2( %0 );" \
    "lhu    $14, 2( %1 );" \
    "nop;" \
    "sub    $12, $12, $14;" \
    "mtc2   $12, $10;" \
    "lhu    $12, 4( %0 );" \
    "lhu    $15, 4( %1 );" \
    "nop;" \
    "sub    $12, $12, $15;" \
    "mtc2   $12, $11" \
    : \
    : "r"(r0), "r"(r1) \
    : "$12", "$13", "$14", "$15")

// Add IR1 to IR3 to what gte_func_801A0370_ld left in $13 to $15, store the sum to the SVECTOR at r0
// and step r0 to the next one.
#define gte_func_801A0370_st(r0) __asm__ volatile ( \
    "mfc2   $12, $9;" \
    "nop;" \
    "add    $12, $12, $13;" \
    "sh     $12, 0( %0 );" \
    "mfc2   $12, $10;" \
    "nop;" \
    "add    $12, $12, $14;" \
    "sh     $12, 2( %0 );" \
    "mfc2   $12, $11;" \
    "nop;" \
    "add    $12, $12, $15;" \
    "sh     $12, 4( %0 );" \
    "addiu  %0, %0, 8" \
    : "=r"(r0) \
    : "0"(r0) \
    : "$12", "$13", "$14", "$15", "memory")

#endif
