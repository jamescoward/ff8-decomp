#include "common.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "gamestate.h"
#include "input/gamepad.h"
#include "input/vibration.h"
#include "ui/icon.h"
#include "ui/window.h"
#include "world/we_object11.h"
#include "world/we_object10.h"
#include "cd.h"

// The layout of the SDK's TIM_IMAGE, which libgpu.h doesn't declare.
typedef struct {
    /** 0x00 */ u32 mode;
    /** 0x04 */ RECT *crect;
    /** 0x08 */ u32 *caddr;
    /** 0x0C */ RECT *prect;
    /** 0x10 */ u32 *paddr;
} func_800C2C00_tim;

typedef struct {
    /** 0x00 */ u8 pad0[0x38];
    /** 0x38 */ union {
        s32 offset;
        u8 *ptr;
    } unk38;
} func_800C0CA4_arg1;

// These four are private, but gcc warns about a static prototype while the body is still asm.
u8 *func_800C02D8(func_800C0CA4_arg1 *arg0, s32 arg1, s32 arg2, s32 arg3);
u8 *func_800C0CA4(s32 arg0, func_800C0CA4_arg1 *arg1, u8 *arg2);
u8 *func_800C0D00(s32 arg0, s32 arg1, u8 *arg2);
u8 *func_800C1718(s32 arg0, s32 arg1, u8 *arg2);

#define FUNC_800C2C00_ENTRY_TYPE_MASK 0xF0000000
#define FUNC_800C2C00_ENTRY_TYPE_D 0xD0000000
#define FUNC_800C2C00_ENTRY_VALUE_MASK 0x0FFFFFFF
#define FUNC_800C2C00_CLUT_STP 0x8000

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BF80C);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFBFC);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFCC0);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFD10);
void func_800BFFEC(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        D_800E1D58[i] = NULL;
    }
    for (i = 0; i < 32; i++) {
        D_800DDB00[i] = NULL;
    }
    SetFarColor(0, 60, 120);
    SetFogFar(0x800, 0x200);
    SetFogNear(0x200, 0x200);
    SetColorMatrix(&D_800C5DB8);
    SetLightMatrix(&D_800C5DD8);
}
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C0084);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C0154);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C0224);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C02D8);
u8 *func_800C0CA4(s32 arg0, func_800C0CA4_arg1 *arg1, u8 *arg2) {
    D_800E1D58_Struct *obj;

    if (D_800E1D58[arg0] != NULL) {
        return NULL;
    }
    obj = (D_800E1D58_Struct *)arg2;
    D_800E1D58[arg0] = obj;
    obj->unk44 = NULL;
    return func_800C02D8(arg1, 0x11, arg0, arg0);
}
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C0D00);
u8 *func_800C1718(s32 arg0, s32 arg1, u8 *arg2) {
    LookupTarget *obj;

    if (D_800DDB00[arg0] != NULL) {
        return NULL;
    }
    obj = (LookupTarget *)arg2;
    D_800DDB00[arg0] = obj;
    obj->unk0 = arg1;
    D_800DDB00[arg0]->unk60 = 0;
    D_800DDB00[arg0]->unk10 = 0;
    D_800DDB00[arg0]->unk12 = 400;
    D_800DDB00[arg0]->unk14 = 0;
    D_800DDB00[arg0]->unk18 = 0;
    D_800DDB00[arg0]->unk1A = 0;
    D_800DDB00[arg0]->unk1C = 0;
    D_800DDB00[arg0]->unk20 = 0x1000;
    D_800DDB00[arg0]->unk24 = 0x1000;
    D_800DDB00[arg0]->unk28 = 0x1000;
    D_800DDB00[arg0]->unk50 = 0;
    D_800DDB00[arg0]->field52 = 0;
    D_800DDB00[arg0]->unk60 = 0;
    return arg2 + sizeof(LookupTarget);
}
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C17E4);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C22B0);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C239C);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C2B04);
u8 *func_800C2C00(s8 *arg0, u8 *arg1, s32 *arg2, D_800D2130_Struct *arg3, D_800D2290_Struct *arg4, U64 *arg5, s32 arg6,
                  U64 *arg7) {
    s32 slot;
    func_800C2C00_tim tim;
    func_800C0CA4_arg1 *obj;
    RECT rect;
    s32 i;
    s32 j;
    s32 k;
    s32 size;
    s8 *kind;
    s32 *entry;
    s32 *subEntry;
    s32 *sub;
    u16 *clut;
    u32 pos;
    u16 tpageIndex;
    u16 clutIndex;
    u8 *pool;

    pool = arg1;
    tpageIndex = 0;
    clutIndex = 0;
    for (i = 0; i < D_800E1B90_COUNT; i++) {
        D_800E1B90[i] = D_800E1B90_NONE;
    }
    cdReadAsyncSync(arg5->a, arg5->b, arg2, NULL);
    size = arg2[0];
    sub = (s32 *)((u8 *)arg2 + size);
    kind = arg0;
    for (slot = 0; slot < D_800DD668; slot++, kind++) {
        entry = (s32 *)((u8 *)arg2 + size);
        entry -= 2;
        for (i = 0; i < *kind; i++) {
            while (*entry > 0) {
                entry--;
            }
            entry -= 2;
        }
        if (D_800E1B90[*kind] != D_800E1B90_NONE) {
            continue;
        }
        D_800E1B90[*kind] = slot;
        if ((*entry & FUNC_800C2C00_ENTRY_TYPE_MASK) == FUNC_800C2C00_ENTRY_TYPE_D) {
            cdReadAsyncSync(arg7[*entry & FUNC_800C2C00_ENTRY_VALUE_MASK].a, arg7[*entry & FUNC_800C2C00_ENTRY_VALUE_MASK].b, sub, NULL);
            subEntry = (s32 *)((u8 *)sub + sub[0]);
            subEntry -= 2;
            for (j = 0; *subEntry > 0; subEntry--, j++) {
                D_800DD980[*kind][j] = 0;
                if (*subEntry > 0) { // The match needs this second test.
                    OpenTIM((u32 *)((u8 *)sub + (*subEntry & FUNC_800C2C00_ENTRY_VALUE_MASK)));
                    ReadTIM(&tim);
                    pos = arg4[tpageIndex].word;
                    D_800E1BD8[*kind][j] = LoadTPage(tim.paddr, tim.mode & 7, 0, pos & 0xFFFF, pos >> 16,
                                                     tim.prect->w << (2 - (tim.mode & 3)), tim.prect->h);
                    clut = (u16 *)tim.caddr;
                    for (k = 0; k < tim.crect->w; k++, clut++) {
                        if (*clut != 0) {
                            *clut |= FUNC_800C2C00_CLUT_STP;
                        }
                    }
                    D_800DD980[*kind][j] = LoadClut(tim.caddr, arg3[clutIndex].word & 0xFFFF, arg3[clutIndex].word >> 16);
                    clutIndex++;
                    D_800E1BD0[j] = ((arg4[tpageIndex].word & 0x3F) << (2 - (tim.mode & 3))) | ((arg4[tpageIndex].word >> 8) & 0xFF00);
                    tpageIndex++;
                    while (DrawSync(1) != 0) {
                    }
                }
            }
            subEntry--;
            ((func_800C0CA4_arg1 *)((u8 *)sub + *subEntry))->unk38.ptr = (u8 *)arg2 + entry[-1];
            pool = func_800C0CA4(*kind, (func_800C0CA4_arg1 *)((u8 *)sub + *subEntry), pool);
        } else {
            for (j = 0; *entry > 0; entry--, j++) {
                D_800DD980[*kind][j] = 0;
                if (*entry > 0) { // The match needs this second test.
                    OpenTIM((u32 *)((u8 *)arg2 + (*entry & FUNC_800C2C00_ENTRY_VALUE_MASK)));
                    ReadTIM(&tim);
                    pos = arg4[tpageIndex].word;
                    D_800E1BD8[*kind][j] = LoadTPage(tim.paddr, tim.mode & 7, 0, pos & 0xFFFF, pos >> 16,
                                                     tim.prect->w << (2 - (tim.mode & 3)), tim.prect->h);
                    clut = (u16 *)tim.caddr;
                    for (k = 0; k < tim.crect->w; k++, clut++) {
                        if (*clut != 0) {
                            *clut |= FUNC_800C2C00_CLUT_STP;
                        }
                    }
                    D_800DD980[*kind][j] = GetClut(arg3[clutIndex].word & 0xFFFF, arg3[clutIndex].word >> 16);
                    rect.x = arg3[clutIndex].half.unk0;
                    rect.y = arg3[clutIndex].half.unk2;
                    clutIndex++;
                    rect.h = tim.crect->h;
                    rect.w = tim.crect->w;
                    LoadImage(&rect, tim.caddr);
                    D_800E1BD0[j] = ((arg4[tpageIndex].word & 0x3F) << (2 - (tim.mode & 3))) | ((arg4[tpageIndex].word >> 8) & 0xFF00);
                    tpageIndex++;
                    while (DrawSync(1) != 0) {
                    }
                }
            }
            entry--;
            obj = (func_800C0CA4_arg1 *)((u8 *)arg2 + *entry);
            // The match needs the address added as an integer, which relies on 32-bit pointers.
            obj->unk38.offset = obj->unk38.offset + (s32)arg2 + *entry;
            pool = func_800C0CA4(*kind, (func_800C0CA4_arg1 *)((u8 *)arg2 + *entry), pool);
        }
    }
    kind = arg0;
    for (i = 0; i < D_800DD668; i++, kind++) {
        if (*kind < 0) {
            pool = func_800C1718(i, *kind, pool);
        } else {
            pool = func_800C0D00(i, *kind, pool);
        }
    }
    return pool;
}
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3278);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3674);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3714);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3918);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3B74);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3CE4);
static inline void RunFieldPauseScreen(void (*callback)(void)) {
    DRAWENV pauseDrawEnv;
    DRAWENV fieldDrawEnv;
    RECT pauseWindow;
    RECT vibrationSettingBoxDivider;
    u32 ot[0x202];
    s32 tick;
    s32 vibrationMask;
    s32 controllerSupportsVibration;
    u16 newlyPressedButtons;
    s32 clut;
    void *prim;
    s32 x, y;
    s32 vibrationStateIcon;
    s32 neutralColor;
    s32 vibrationEnabledMask;

    neutralColor = 0x64808080;
    tick = 0;
    RequestActuatorSetup(0);
    DrawSync(0);
    VSync(0);

    SetDefDrawEnv(&pauseDrawEnv, g_activeDispEnv->disp.x, g_activeDispEnv->disp.y, g_activeDispEnv->disp.w, g_activeDispEnv->disp.h);
    pauseDrawEnv.isbg = 0; // keep the frozen field frame visible behind the pause window
    GetDrawEnv(&fieldDrawEnv);
    PutDrawEnv(&pauseDrawEnv);

    pauseWindow.x = (g_activeDispEnv->disp.w - 128) / 2 - 1;
    pauseWindow.y = (g_activeDispEnv->disp.h - 22) / 2 - 1;
    pauseWindow.w = 128;
    pauseWindow.h = 22;

    vibrationSettingBoxDivider.y = pauseWindow.y;
    vibrationSettingBoxDivider.x = pauseWindow.x + 95;
    vibrationSettingBoxDivider.w = 8;
    vibrationSettingBoxDivider.h = 22;

    IsVibrationEnabled(0);
    SetVibrationIntensity(0, 0, 0);
    SetPlayTimePaused(1);

    vibrationEnabledMask = GAMEPAD_VIBRATION_ENABLED_MASK;
    while (1) {
        DrawSync(0);
        ClearOTag(ot, 2);
        prim = &ot[2];
        RecordGamePadInput();
        newlyPressedButtons = GetNewlyPressedButtons(0, 0);
        if (newlyPressedButtons & PADstart) {
            // Unpause
            break;
        }

        controllerSupportsVibration = 1;
        if (!IsFirstGamePadConnected() || !GetActuatorCountForGamePad(0)) {
            SetVibrationEnabled(0, GAMEPAD_VIBRATION_DISABLED_MASK);
            controllerSupportsVibration = 0;
        }
        vibrationMask = IsVibrationEnabled(0);
        // Toggle vibration ON/OFF when any of below buttons were pressed
        if ((newlyPressedButtons & (PADLup | PADLright | PADLdown | PADLleft | PADRright | PADRdown)) && controllerSupportsVibration) {
            if (vibrationMask == vibrationEnabledMask) {
                vibrationMask = GAMEPAD_VIBRATION_DISABLED_MASK;
            } else {
                vibrationMask = GAMEPAD_VIBRATION_ENABLED_MASK;
            }
            SetVibrationEnabled(0, vibrationMask);
        }
        if (GetActuatorCountForGamePad(0)) {
            clut = 0;
        } else {
            clut = 0x140;
        }

        x = pauseWindow.x + 6;
        y = pauseWindow.y + 8;
        prim = drawIconClut(ot, prim, ICON_VIBRATION, x, y, neutralColor, clut);
        vibrationStateIcon = ICON_OFF;
        if (vibrationMask == vibrationEnabledMask) {
            vibrationStateIcon = ICON_ON;
        }

        x = pauseWindow.x + 101;
        prim = drawIconClut(ot, prim, vibrationStateIcon, x, y, neutralColor, clut);
        // blink pause, 16 frames on then 16 frames off
        if (!((tick >> 4) & 1)) {
            prim = drawIcon(ot, prim, ICON_PAUSE, pauseWindow.x, pauseWindow.y, neutralColor);
        }
        prim = func_8002B3A0(ot, prim, &vibrationSettingBoxDivider, neutralColor, WINDOW_FRAME_LEFT);
        prim = func_8002B898(ot, prim, &pauseWindow, neutralColor);
        func_8002B8BC(ot, prim, &pauseWindow, neutralColor, 8);

        VSync(0);
        DrawOTag(ot);
        tick++;
        if (callback != NULL) {
            callback();
        }
    }

    if (IsVibrationEnabled(0) == GAMEPAD_VIBRATION_ENABLED_MASK && !isVibrating()) {
        startVibration(g_unpauseVibrationPattern, 1, 1);
    }
    PutDrawEnv(&fieldDrawEnv);
    SetPlayTimePaused(0);
    DrawSync(0);
    VSync(0);
}

void func_800C3DB0(void (*callback)(void)) {
    RunFieldPauseScreen(callback);
}
