/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Divisions by zero, as the PS1 does them (see host/divide.c): -1, or 1 when a signed dividend is
 * negative, and the dividend as the remainder. The ARM11 has no divide instruction, so gcc calls
 * libgcc for each.
 */
#include <stdint.h>

/* What libgcc's __aeabi_idiv and __aeabi_uidiv return for a divisor of 0 (the ARM run-time ABI lets a
 * program define it). They call it with the dividend's sign as the largest int, the smallest or 0, or
 * with the largest unsigned int. */
int __aeabi_idiv0(int limit) {
    return limit == INT32_MIN ? 1 : -1;
}

/* With the remainder the dividend is needed too, so these stand in front of libgcc's (--wrap). Quotient
 * in r0, remainder in r1. */
uint64_t __real___aeabi_idivmod(int32_t dividend, int32_t divisor);
uint64_t __real___aeabi_uidivmod(uint32_t dividend, uint32_t divisor);

uint64_t __wrap___aeabi_idivmod(int32_t dividend, int32_t divisor) {
    if (divisor == 0) {
        return (uint64_t)(uint32_t)dividend << 32 | (dividend < 0 ? 1u : 0xFFFFFFFFu);
    }
    return __real___aeabi_idivmod(dividend, divisor);
}

uint64_t __wrap___aeabi_uidivmod(uint32_t dividend, uint32_t divisor) {
    if (divisor == 0) {
        return (uint64_t)dividend << 32 | 0xFFFFFFFFu;
    }
    return __real___aeabi_uidivmod(dividend, divisor);
}
