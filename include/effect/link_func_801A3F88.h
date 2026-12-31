#ifndef EFFECT_LINK_FUNC_801A3F88_H
#define EFFECT_LINK_FUNC_801A3F88_H

// Put a primitive at the front of an ordering table entry, as addPrim does. It leaves p without its top byte, and
// the compiler isn't told that p changes: the original goes on with the changed pointer, while a second pointer the
// compiler made from p keeps its value.
#define link_func_801A3F88(ot, p) __asm__ volatile ( \
    "li     $6, 0xFFFFFF;" \
    "li     $7, 0xFF000000;" \
    "lw     $5, 0( %0 );" \
    "lw     $4, 0( %1 );" \
    "and    $5, $5, $7;" \
    "and    $4, $4, $6;" \
    "or     $5, $5, $4;" \
    "sw     $5, 0( %0 );" \
    "lw     $4, 0( %1 );" \
    "and    %0, %0, $6;" \
    "and    $4, $4, $7;" \
    "or     $4, $4, %0;" \
    "sw     $4, 0( %1 )" \
    : \
    : "r"(p), "r"(ot) \
    : "$4", "$5", "$6", "$7")

#endif
