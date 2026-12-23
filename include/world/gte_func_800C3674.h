#ifndef WORLD_GTE_FUNC_800C3674_H
#define WORLD_GTE_FUNC_800C3674_H

// Load a vertex's packed x and y into V0.
#define gte_func_800C3674(r0) __asm__ volatile ( \
    "mtc2   %0, $0" \
    : \
    : "r"(r0))

#endif
