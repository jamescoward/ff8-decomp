#ifndef EFFECT_GTE_FUNC_801A0774_H
#define EFFECT_GTE_FUNC_801A0774_H

// Load an SVECTOR's x, y and z into the light matrix's L11 to L13, and its pad into L21 and RBK.
#define gte_func_801A0774(r0) __asm__ volatile ( \
    "lw     $13, 4( %0 );" \
    "lw     $12, 0( %0 );" \
    "sra    $14, $13, 16;" \
    "ctc2   $12, $8;" \
    "ctc2   $13, $9;" \
    "ctc2   $14, $13" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14")

#endif
