#ifndef EFFECT_TAIL_FUNC_801A5744_H
#define EFFECT_TAIL_FUNC_801A5744_H

// Write a POLY_FT4's length of 10 words, and the draw mode command that follows it in the same packet.
#define tail_func_801A5744(p) __asm__ volatile ( \
    "lui    $3, 0xE100;" \
    "ori    $2, $0, 10;" \
    "ori    $3, $3, 0x220;" \
    "sb     $2, 3( %0 );" \
    "sw     $3, 0x28( %0 )" \
    : \
    : "r"(p) \
    : "$2", "$3")

#endif
