#ifndef EFFECT_GTE_FUNC_801A119C_H
#define EFFECT_GTE_FUNC_801A119C_H

// Load the first, third and fifth word of a MATRIX, which hold its diagonal, into the first three
// words of the light colour matrix. The match needs it without volatile.
#define gte_func_801A119C_ldcm(r0) __asm__ ( \
    "lw     $12, 0( %0 );" \
    "lw     $13, 8( %0 );" \
    "lw     $14, 16( %0 );" \
    "ctc2   $12, $16;" \
    "ctc2   $13, $17;" \
    "ctc2   $14, $18" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14")

// Read a count and that many vertices of three halfwords from r0, rotate and move each one, and store
// it to an SVECTOR at r1 with its pad clear. Both pointers move on, but gcc is only told about r0: the
// match needs that.
#define gte_func_801A119C_rt(r0, r1) __asm__ volatile ( \
    "lh     $15, 0( %0 );" \
    "addiu  %0, %0, 2;" \
    "beqz   $15, 2f;" \
    "addi   $15, $15, -1;" \
    "lhu    $12, 0( %0 );" \
    "lhu    $13, 2( %0 );" \
    "lhu    $14, 4( %0 );" \
    "sll    $13, $13, 16;" \
    "or     $12, $12, $13;" \
    "1:;" \
    "mtc2   $12, $0;" \
    "mtc2   $14, $1;" \
    "addiu  %0, %0, 6;" \
    "addiu  %1, %1, 8;" \
    ".word  0x4A480012;" \
    "lhu    $13, 2( %0 );" \
    "lhu    $12, 0( %0 );" \
    "mfc2   $14, $9;" \
    "sll    $13, $13, 16;" \
    "or     $12, $12, $13;" \
    "mfc2   $13, $10;" \
    "andi   $14, $14, 0xFFFF;" \
    "sll    $13, $13, 16;" \
    "or     $13, $13, $14;" \
    "mfc2   $14, $11;" \
    "sw     $13, -8( %1 );" \
    "andi   $14, $14, 0xFFFF;" \
    "sw     $14, -4( %1 );" \
    "lhu    $14, 4( %0 );" \
    "bnez   $15, 1b;" \
    "addi   $15, $15, -1;" \
    "2:" \
    : "=r"(r0) \
    : "r"(r1), "0"(r0) \
    : "$12", "$13", "$14", "$15", "memory")

#endif
