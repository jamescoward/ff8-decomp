#include "common.h"
#include "battle.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"

extern u8 D_800F16A0;
extern u8 D_800F16A1;
void func_800BD5FC(void);
#define FUNC_801A0000_ENTRY ((func_800B2A84_List *(*)(D_800F1698_Struct *))&func_801A0000)

s32 func_800BF168(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr = arg0->unk10;
    u32 val = D_800F16A4->unk4;

    switch (arg0->unkD) {
    case 0:
        func_800BD5FC();
        func_800BD658();
        if (val < 6) {
            D_800F16A0 = val + 2;
        } else if (val == 0xFFFC || val == 0xFFFA) {
            D_800F1698.unk8 = 8;
            if (val == 0xFFFC) {
                D_800F1698.unkA = 0;
            } else {
                D_800F1698.unkA = (u8)D_800F16A4->unk6 + 0xFB;
            }
        }
        D_800F1698.unk9 = 0;
        FUNC_801A0000_ENTRY(&D_800F1698);
        D_800EEC5C |= BATTLE_STATE_UNK010;
        arg0->unkD++;
        break;
    case 1:
        if (D_800F16A4->unk4 != 0xFFFC && D_800F16A4->unk4 != 0xFFFA) {
            if (D_800F16A1 != 1) {
                return 0;
            }
            if (D_800F02F4.b[0] != 0) {
                break;
            }
        } else {
            if (func_800BD464() != 0) {
                return 0;
            }
            func_800BD508();
            if (val == 0xFFFC) {
                D_800EEC5C &= ~BATTLE_STATE_UNK010;
            }
        }
        ptr->unk1 = 0xFF;
        return 2;
    }
    return 0;
}
