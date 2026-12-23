/**
 * A start for a long permuter run, the same C as in src/battle/bc_object17.c. It needs the Python packages
 * pycparser, toml and Levenshtein. From the project folder:
 *
 * ./permute.sh --asm-dir asm/ovl/battle/nonmatchings/bc_object17 func_800D0D54
 * cpp -P -nostdinc -Iinclude -DPERMUTER agent/attempts/battle_func_800D0D54.c > permuter/func_800D0D54/base.c
 * echo 'objdump_command = "mipsel-linux-gnu-objdump -drz -m mips:3000"' >> permuter/func_800D0D54/settings.toml
 * python3 tools/decomp-permuter/permuter.py -j4 --best-only --stop-on-zero permuter/func_800D0D54
 */
#include "common.h"
#include "ui/icon.h"
#include "ui/text.h"
#include "ui/window.h"
#include "ui/dialog.h"
#include "peripherals/gamepad.h"
#include "peripherals/button_remap.h"
#include "peripherals/vibration.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "battle/bc_object6.h"
#include "battle/bc_object10.h"
#include "battle/bc_object17.h"
#include "battle/bc_object16.h"
#include "battle/bc_object18.h"
#include "battle/bc_object20.h"
#include "ui/countdown.h"
#include "battle/bc_object9.h"
#include "thread.h"
#include "battle_results/display.h"
#include "battle/bc_object21.h"
#include "ui/display.h"
#include "character.h"
#include "game.h"
#include "gamestate.h"
#include "snd_sfx.h"

static inline TSPRT *func_800D0D54_1(u32 *ot, TSPRT *p, IconTable *table, s32 idx, s32 x, s32 y, u32 color, s32 clut) {
    IconCell *cell;
    u32 word;
    u32 val;
    s32 tpage;
    u32 flags;
    u32 rgbCode;
    s32 n;

    cell = (IconCell *)table;
    rgbCode = color;
    flags = rgbCode >> SPRT_CODE_SHIFT;
    rgbCode &= 0xFFFFFF;
    rgbCode |= SPRT_CODE;
    word = table->descriptors[idx];
    n = word >> 16;
    word &= 0xFFFF;
    // The descriptor's low half is a byte offset from the start of the table.
    cell = (IconCell *)((u8 *)cell + word);

    for (; n > 0; p++, cell++, n--) {
        word = cell->texInfo;
        val = word;
        val &= ICON_UVCLUT_MASK;
        val += getClut(ICON_CLUT_X, ICON_CLUT_Y) << 16;
        val += clut << 16;
        // setIconUVClut has a do while (0) around the same store, which changes the order of the instructions after it.
        *(u32 *)&p->u0 = val;

        val = getTPage(0, flags, 0, 0);
        tpage = val;
        tpage |= getTPage(0, 0, ICON_TPAGE_X, ICON_TPAGE_Y);
        setTSprt(p, 1, 0, tpage);

        val = (flags >> 1) & SPRT_CODE_ABE;
        val <<= SPRT_CODE_SHIFT;
        val |= rgbCode;
        setIconRGBC(p, val);

        word = cell->metrics;
        val = word & ICON_WH_MASK;
        setIconWH(p, val);
        val = (s8)(word >> 24); // signed Y offset, byte 3
        word <<= 16;
        word = (s8)(word >> 24); // signed X offset, byte 1
        setXY0(p, x + word, y + val);

        addPrimFast(ot, p);
    }
    return p;
}

void func_800D0D54(u32 *arg0, s32 arg1, u8 *arg2, u32 arg3) {
    TSPRT *prim;
    IconTable *table;
    s32 count;
    s32 icon;
    s32 x;
    s32 y;
    s32 clut;

    prim = getDisplayListHead();
    table = &g_iconTable;
    count = table->iconCount;
    x = (s16)arg1;
    y = arg1 >> 16;
    while (1) {
        icon = *arg2++;
        if (icon == 0) {
            break;
        }
        if (icon < count) {
            clut = 0;
            prim = func_800D0D54_1(arg0, prim, table, icon, x, y, arg3, clut);
        }
        x += 8;
    }
    storeGpuPacket(prim);
}
