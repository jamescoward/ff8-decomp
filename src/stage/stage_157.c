#define STAGE_D_800EF7F0 0
#define STAGE_OWN_FUNC_8013E540

#include "stage/stage_code.h"

// Nothing in the stage calls this.
void func_8013E53C(void) {
    SVECTOR vec;

    vec.vx = 128;
    vec.vy = 257;
    vec.vz = 128;
    vec.pad = 255;
    func_800BB140(&vec, 128, 256);
    vec.vy = 256;
    vec.pad = 1;
    func_800BB140(&vec, 128, 511);
}

static s32 func_8013E540(func_8013E540_arg0 *arg0) {
    switch (arg0->unkC) {
    case 0:
        arg0->unkC++;
        break;
    case 1:
        func_8013E2E0();
        break;
    }
    return 0;
}
