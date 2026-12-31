/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Port versions of the PS1-only macros in include/common.h. A patch in port/config/patches.txt
 * includes this file part way through common.h, after its macros are defined and before the
 * inline functions that use them.
 */
#ifndef PORT_COMMON_H
#define PORT_COMMON_H

#include "port_mem.h"

/* docs/port-design.md section 4 */
#undef PSX_RAM
#define PSX_RAM(type, addr) ((type *)PSX_ADDR(addr))
#undef PSX_NULLABLE
#define PSX_NULLABLE(p) PSX_NZ(p)
#undef PSX_LINK_ADDR
#define PSX_LINK_ADDR(p) ((u32)(p))
#undef PSX_IS_PTR
#define PSX_IS_PTR(v) ((u32)(v) - (u32)psx_ram < PSX_RAM_SIZE)

/* A marked address (common.h). The port's addresses have the top bit clear, so here the mark is that bit set. */
#undef PSX_KUSEG
#define PSX_KUSEG(v) ((s32)((u32)(v) | 0x80000000u))
#undef PSX_IS_KUSEG
#define PSX_IS_KUSEG(v) ((s32)(v) < 0)
#undef PSX_KUSEG_ADDR
#define PSX_KUSEG_ADDR(v) ((s32)((u32)(v) & 0x7FFFFFFFu))
#undef PSX_KUSEG_AS
#define PSX_KUSEG_AS(v, from) ((v) != 0 && (s32)(from) < 0 ? PSX_KUSEG(v) : (s32)(v))

/* The byte at p, as the PS1 has it, for code that reads past the end of a table into the addresses behind it. fn is the one
 * function whose address can be there, and ps1 where the PS1 has it. */
static __inline__ u8 port_ps1_byte(const u8 *p, const void *fn, u32 ps1) {
    u32 at = (u32)p & 3, word = *(const u32 *)(p - at);
    if (PSX_IS_PTR(word)) {
        word = (word & 0xFFFFFF) | 0x80000000u;
    } else if (word == (u32)fn) {
        word = ps1;
    }
    return (u8)(word >> (at * 8));
}

/* PSY-Z runs the vblank handler from VSync(). */
int VSync(int mode);
#undef PSX_WAIT_INTERRUPT
#define PSX_WAIT_INTERRUPT() ((void)VSync(0))

#undef NOP
#define NOP() ((void)0)
#undef MTC0
#define MTC0(value, reg) ((void)(value))

/* Battle threads point $gp at the scratchpad. The port keeps the value in a variable. */
extern u32 port_gp;
#undef GP_ALLOC
#define GP_ALLOC(ptr, size) ((ptr) = (__typeof__(ptr))port_gp, port_gp += (size))
#undef GP_FREE
#define GP_FREE(size) (port_gp -= (size))
#undef GP_SAVE_SET
#define GP_SAVE_SET(saved, addr) ((saved) = (__typeof__(saved))port_gp, port_gp = (u32)(addr))
#undef GP_RESTORE_RET
#define GP_RESTORE_RET(saved, ret) ((ret) = (__typeof__(ret))port_gp, port_gp = (u32)(saved))

/*
 * The OT link macros, in C. lwl/swl at offset 2 read and write a tag's low 24 bits (the link)
 * and leave its top byte (the length) alone. psx_ram is 16 MiB aligned, so a pointer's low 24
 * bits are its PS1 address's (docs/port-design.md section 7).
 */
#define PORT_TAG(p) (*(u32 *)(p))
#define PORT_SET_LINK(p, link) (PORT_TAG(p) = (PORT_TAG(p) & 0xFF000000) | ((u32)(link) & 0xFFFFFF))

#undef addPrimFast
#define addPrimFast(ot, p) { PORT_SET_LINK(p, PORT_TAG(ot)); PORT_SET_LINK(ot, p); }
#undef getAddrFast
#define getAddrFast(ot, dst) ((dst) = ((u32)(dst) & 0xFF) | (PORT_TAG(ot) << 8))
#undef setAddrFast
#define setAddrFast(p, val) PORT_SET_LINK(p, (u32)(val) >> 8)
#undef getAddrNewFast
#define getAddrNewFast(ot, dst) ((dst) = PORT_TAG(ot) << 8)
#undef addOtFast
#define addOtFast(p, head) { PORT_SET_LINK(p, (u32)(head) >> 8); (head) = (u32)(p) << 8; }
#undef addOtTagFast
#define addOtTagFast(p, head, tag) { PORT_SET_LINK(p, (u32)(head) >> 8); (tag) = (u32)(p) << 8; }

#endif
