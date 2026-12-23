#ifndef EFFECT_GTE_FUNC_801ABBD8_H
#define EFFECT_GTE_FUNC_801ABBD8_H

// Load a MATRIX's translation into the back colour.
#define gte_func_801ABBD8_ldbk(r0) __asm__ volatile ( \
    "lw     $12, 20( %0 );" \
    "lw     $13, 24( %0 );" \
    "ctc2   $12, $13;" \
    "lw     $14, 28( %0 );" \
    "ctc2   $13, $14;" \
    "ctc2   $14, $15" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14")

// Set the rotation matrix to one that scales x, y and z by the low halfword of r0.
#define gte_func_801ABBD8_ldrot(r0) __asm__ volatile ( \
    "andi   $12, %0, 0xFFFF;" \
    "ctc2   $12, $0;" \
    "ctc2   $12, $2;" \
    "ctc2   $12, $4;" \
    "ctc2   $0, $1;" \
    "ctc2   $0, $3" \
    : \
    : "r"(r0) \
    : "$12")

#endif
