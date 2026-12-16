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

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BF80C);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFBFC);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFCC0);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFD10);
void func_800BFFEC(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        D_800E1D58[i] = 0;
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
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C0CA4);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C0D00);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C1718);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C17E4);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C22B0);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C239C);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C2B04);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C2C00);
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
