#define STAGE_D_800EF7F0 0
#define STAGE_OWN_FUNC_8013E540

#include "stage/stage_code.h"

static void func_8013E53C(void);

extern s32 D_8013E614;

static void func_8013E53C(void) {
    D_8013E614++;
    if (!(D_8013E614 & 1) && D_800FA504[1] == 0) {
        D_800FA504[1] = -1;
    }
}

static s32 func_8013E540(func_8013E540_arg0 *arg0) {
    switch (arg0->unkC) {
    case 0:
        arg0->unkC++;
        break;
    case 1:
        if (!(D_800EF734 & (D_800EF734_FLAG_1 | D_800EF734_FLAG_2))) {
            func_8013E53C();
        }
        func_8013E2E0();
        break;
    }
    return 0;
}
