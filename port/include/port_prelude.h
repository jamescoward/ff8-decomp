/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Included before every decompilation file the port builds (-include). Adapted from ff9-3ds
 * port/include/port_prelude.h (https://github.com/maurizi/ff9-3ds, commit 41c3c74),
 * GPL-3.0-or-later.
 *
 * - INCLUDE_ASM and INCLUDE_RODATA become nothing, so a function still in asm is an undefined
 *   symbol, which the link lists (port/tools/link_report.py).
 * - common.h's PS1-only macros get port versions (port_common.h, included from inside
 *   common.h by a patch), and so do the GTE macros (port_gte.h).
 */
#ifndef PORT_PRELUDE_H
#define PORT_PRELUDE_H

/* include_asm.h: no top-level .include of the asm labels, and empty INCLUDE_ASM */
#define M2CTX

#include "common.h"
#include "port_gte.h"

/* An enum has to be as wide as the PS1's, or the fields after one move (-fno-short-enums). */
typedef char port_enum_is_4_bytes[sizeof(enum { PORT_ENUM_A }) == 4 ? 1 : -1];

#endif
