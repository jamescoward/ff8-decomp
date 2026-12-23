#define STAGE_D_800EF7F0 0
#define STAGE_OWN_FUNC_8013E540

#include "stage/stage_code.h"
#include "psxsdk/libc.h"

static void func_8013E53C(s32 arg0);

extern s32 D_8013E80C;
extern s32 D_8013E810;
extern s32 D_8013E814;
extern s32 D_8013E818;

static void func_8013E53C(s32 arg0) {
    s32 level;

    D_800EF7F0 = 0;
    if (arg0 != 0 || D_8013E810 == 0) {
        D_8013E80C = (u32)func_80023D04() % 30 + 30;
        D_8013E810 = (u32)func_80023D04() % 30 + 90;
        D_8013E814 = D_8013E810 - 60;
        D_8013E818 = (u32)func_80023D04() % 768 + 256;
        if (rand() < 16384) {
            D_8013E818 = -D_8013E818;
        }
    } else if (D_8013E80C != 0) {
        D_8013E80C--;
    } else {
        if (D_8013E810 > 60) {
            level = ((D_8013E810 - 60) << 12) / D_8013E814;
            level = ONE - rsin(rsin(level / 4) / 4);
        } else if (D_8013E810 > 30) {
            level = ONE;
        } else {
            level = (D_8013E810 << 12) / 30;
            level = ONE - rsin(level / 4 + 1024);
        }
        D_800EF7F0 = (D_8013E818 * level) >> 12;
        D_8013E810--;
    }
}

static s32 func_8013E540(func_8013E540_arg0 *arg0) {
    switch (arg0->unkC) {
    case 0:
        func_8013E53C(1);
        arg0->unkC++;
        return 0;
    case 1:
        if (!(D_800EF734 & D_800EF734_FLAG_2)) {
            func_800C599C(D_800EF7EC, 0);
        }
        if (!(D_800EF734 & D_800EF734_FLAG_8)) {
            func_8013E53C(0);
        }
        func_8013E2E0();
        return 0;
    }
    return 0;
}
