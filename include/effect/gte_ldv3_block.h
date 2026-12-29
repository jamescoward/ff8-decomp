#ifndef EFFECT_GTE_LDV3_BLOCK_H
#define EFFECT_GTE_LDV3_BLOCK_H

#include "psxsdk/inline_c.h"

// gte_ldv3 as a statement of its own. The do/while (0) does nothing, but some drawing functions only match with it.
#define gte_ldv3_block(r0, r1, r2) do { gte_ldv3(r0, r1, r2); } while (0)

#endif
