/**
 * A start for a long permuter run, the same C as in src/menu/menugf/menugf.c. It needs the Python packages
 * pycparser, toml and Levenshtein. From the project folder:
 *
 * ./permute.sh --asm-dir asm/ovl/menugf/nonmatchings/menugf func_801E7480
 * cpp -P -nostdinc -Iinclude -DPERMUTER agent/attempts/menugf_func_801E7480.c > permuter/func_801E7480/base.c
 * echo 'objdump_command = "mipsel-linux-gnu-objdump -drz -m mips:3000"' >> permuter/func_801E7480/settings.toml
 * python3 tools/decomp-permuter/permuter.py -j4 --best-only --stop-on-zero permuter/func_801E7480
 */
#include "common.h"
#include "battle.h"
#include "gamestate.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "numstr.h"
#include "menu_tint.h"
#include "card.h"
#include "menugf.h"
#include "psxsdk/libgte.h"
#include "gf.h"
#include "gf_curve.h"
#include "render.h"
#include "game.h"
#include "ui/icon.h"
#include "ui/sprite.h"
#include "ui/font.h"
#include "menumain2b.h"
#include "ability_list.h"
#include "ui/text.h"
#include "ui/display.h"
#include "snd_sfx.h"
#include "overlay.h"
#include "psxsdk/libetc.h"

void *func_801E7480(func_801E6BB8_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 buf[16];
    u8 text[16];
    u8 separator[2];
    GfSaveData *gf;
    AbilityCategoryInfo *info;
    u8 *entry;
    s32 learning;
    s32 category;
    s32 digitBase;
    s32 cap;
    s32 i;
    s32 x;
    s32 y;
    s32 color;
    u32 *words;

    color = DIALOG_COLOR_WHITE;
    x = arg3;
    y = arg4;
    gf = &g_gameState.gfs[arg5];
    arg2 = func_801F0FEC(arg1, arg2, x, y, func_801F08D4(1, 8, 3, 0), color);
    learning = gf->learning;
    if (learning != 0) {
        category = getAbilityCategory(learning);
        words = gf->completeAbilities;
        if (words[learning / 32] & (1 << (learning & 0x1F))) {
            y += 32;
            arg2 = drawIcon(arg1, arg2, ICON_COMPLETE, x, y, g_menuTint[MENU_TINT_NORMAL]);
        } else {
            separator[0] = getMenuString(0xB)[0x12];
            separator[1] = 0;
            digitBase = getMenuString(0xB)[1];
            getMenuString(0xB); // the result is never used, but the original makes this call
            for (i = 0; i < GF_ABILITY_SLOT_COUNT; i++) {
                if (g_kernel.junctionableGfs[arg5].abilities[i].abilityId == learning) {
                    info = &D_80053C3C[category];
                    // The category info locates its table in g_kernel by byte offset and byte stride.
                    entry = (u8 *)&g_kernel + info->dataOffset;
                    entry += info->stride * (learning - info->startIndex);
                    cap = ((AbilityEntry *)entry)->cap;
                    intToDecStringShort(g_gameState.gfs[arg5].aps[i], buf, digitBase);
                    replaceLeadingZeros(buf, 4, digitBase, getMenuString(0xB)[0]);
                    CopyString(text, &buf[2]);
                    AppendString(text, separator);
                    intToDecStringShort(cap, buf, digitBase);
                    replaceLeadingZeros(buf, 4, digitBase, getMenuString(0xB)[0]);
                    AppendString(text, &buf[2]);
                    y = arg4 + 32;
                    arg2 = func_8002C56C(arg1, arg2, arg3, y, text, color);
                }
            }
        }
        x = arg3;
        y = arg4 + 16;
        arg2 = drawIcon(arg1, arg2, category + ICON_ABILITY_JUNCTION, x, arg4 + 14, g_menuTint[MENU_TINT_NORMAL]);
        x += 14;
        arg2 = func_801F0FEC(arg1, arg2, x, y, getAbilityName(learning), color);
    }
    return arg2;
}
