#ifndef SET_PRIM_LEN_H
#define SET_PRIM_LEN_H

// Write a primitive's length byte. The original has inline assembly here: it loads the length with
// ori where the compiler always uses addiu, and it reloads a spilled pointer before loading the
// length, where compiled C loads the constant first.
#define setPrimLen(p, n) \
    __asm__ volatile ("ori $2, $0, " #n "; sb $2, 3(%0)" : : "r"(p) : "$2")

#endif
