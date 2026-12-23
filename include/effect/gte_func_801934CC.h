#ifndef EFFECT_GTE_FUNC_801934CC_H
#define EFFECT_GTE_FUNC_801934CC_H

// Set V0 to zero.
#define gte_func_801934CC() __asm__ volatile ( \
    "mtc2   $0, $0;" \
    "mtc2   $0, $1")

#endif
