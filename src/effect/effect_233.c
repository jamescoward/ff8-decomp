/**
 * @file effect_233.c
 * @brief Earthquake
 */
#include "common.h"
#include "effect/effect_233.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A1A0C(s16 arg0);

#define D_801B35D4_FLAG_80 0x80

#define D_801B35D4_VALUE_FF 0xFF

void func_801AE4CC(void);

void func_801AE280(void);

void func_801AC150(void);

void func_801AE89C(void);

s32 func_801AD2C0(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1B8C(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801B4410;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A008C);

static void func_801A00DC(void) {
    D_801B3530->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF698;
    s32 i;


    for (i = 0; i < D_801AF698_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801B35D4;

search:
    val = list[i];
    if (val == D_801B35D4_VALUE_FF) {
        return;
    }
    if ((val & ~D_801B35D4_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801B35D4_VALUE_FF) {
        list[i] = next;
        return;
    }
    list[i] = next;
    i = j;
    j++;
    goto shift;
}

void func_801A114C(s32 arg0) {
    s32 i;
    u8 val;
    u8 *list;

    i = 0;
    list = D_801B35D4;

loop:
    val = list[i];
    if (val == 0xFF) {
        list[i] = arg0;
        return;
    }
    if ((val & 0x7F) == arg0) {
        return;
    }
    i++;
    goto loop;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801B3530->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801B3530->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A16FC);

void func_801A1748(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1750);

void func_801A19AC(void) {
}

void func_801A19B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A19BC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1A0C);

RECT *func_801A1B18(void) {
    D_801B3538_Struct *p = D_801B3538;
    RECT *rect = D_801B4194;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1B44);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1B8C);

void func_801A1C18(s32 arg0, s32 arg1) {
    func_801A1B8C(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1C38);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1CFC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1D68);

static s32 func_801A1DE0(s32 arg0) {
    return ((D_801B3530->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801B3530->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1E18);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A1EB8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2018);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2138);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2294);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2318);

void func_801A23E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A23E8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A244C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A253C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A26D0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A287C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A293C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2A6C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2AE8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2B64);

void func_801A2BE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2BF0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2C9C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2E08);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A2F3C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A30A8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A3174);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A3248);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A32F4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A33D8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A3470);

void func_801A3664(void) {
    D_801B3544_Struct *temp = D_801B3544;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A368C(void) {
    D_801B3544_Struct *temp = D_801B3544;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A36B4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A3718);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A3794);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A38DC);

void func_801A39AC(void) {
}

void func_801A39B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A39BC);

void func_801A3AC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A3AD0);

void func_801A3BCC(void) {
    D_801B3544_Struct *temp = D_801B3544;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3BF4(void) {
}

void func_801A3BFC(void) {
}

void func_801A3C04(void) {
}

void func_801A3C0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A3C14);

void func_801A49BC(void) {
}

void func_801A49C4(void) {
}

void func_801A49CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A49D4);

void func_801A4B44(void) {
}

void func_801A4B4C(void) {
}

void func_801A4B54(void) {
}

void func_801A4B5C(void) {
}

void func_801A4B64(void) {
}

void func_801A4B6C(void) {
}

void func_801A4B74(void) {
}

void func_801A4B7C(void) {
}

void func_801A4B84(void) {
}

void func_801A4B8C(void) {
}

void func_801A4B94(void) {
}

void func_801A4B9C(void) {
}

void func_801A4BA4(void) {
}

void func_801A4BAC(void) {
}

void func_801A4BB4(void) {
}

void func_801A4BBC(void) {
}

void func_801A4BC4(void) {
}

void func_801A4BCC(void) {
}

void func_801A4BD4(void) {
    D_801B3548 += 4;
}

void func_801A4BEC(void) {
}

void func_801A4BF4(void) {
}

void func_801A4BFC(void) {
}

void func_801A4C04(void) {
}

void func_801A4C0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A4C14);

void func_801A50B4(void) {
}

void func_801A50BC(void) {
}

void func_801A50C4(void) {
}

void func_801A50CC(void) {
}

void func_801A50D4(void) {
}

void func_801A50DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A50E4);

void func_801A5148(void) {
}

void func_801A5150(void) {
}

void func_801A5158(void) {
}

void func_801A5160(void) {
}

void func_801A5168(void) {
}

void func_801A5170(void) {
}

void func_801A5178(void) {
}

void func_801A5180(void) {
}

void func_801A5188(void) {
}

void func_801A5190(void) {
}

void func_801A5198(void) {
}

void func_801A51A0(void) {
}

void func_801A51A8(void) {
}

void func_801A51B0(void) {
}

void func_801A51B8(void) {
}

void func_801A51C0(void) {
}

void func_801A51C8(void) {
}

void func_801A51D0(void) {
}

void func_801A51D8(void) {
}

void func_801A51E0(void) {
}

void func_801A51E8(void) {
}

void func_801A51F0(void) {
}

void func_801A51F8(void) {
}

void func_801A5200(void) {
}

void func_801A5208(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A5210);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A5254);

void func_801A545C(void) {
}

void func_801A5464(void) {
}

void func_801A546C(void) {
}

void func_801A5474(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A547C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A54C4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A550C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A5594);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A5678);

void func_801A5700(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A5708);

void func_801A5FC4(void) {
}

void func_801A5FCC(void) {
}

void func_801A5FD4(void) {
}

void func_801A5FDC(void) {
}

void func_801A5FE4(void) {
}

void func_801A5FEC(void) {
}

void func_801A5FF4(void) {
}

void func_801A5FFC(void) {
}

void func_801A6004(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A600C);

void func_801A6200(void) {
}

void func_801A6208(void) {
}

void func_801A6210(void) {
}

void func_801A6218(void) {
}

void func_801A6220(void) {
}

void func_801A6228(void) {
}

void func_801A6230(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A6238);

void func_801A6418(void) {
}

void func_801A6420(void) {
}

void func_801A6428(void) {
}

void func_801A6430(void) {
}

void func_801A6438(void) {
}

void func_801A6440(void) {
}

void func_801A6448(void) {
}

void func_801A6450(void) {
}

void func_801A6458(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A6460);

void func_801A6520(void) {
}

void func_801A6528(void) {
}

void func_801A6530(void) {
}

void func_801A6538(void) {
}

void func_801A6540(void) {
}

void func_801A6548(void) {
}

void func_801A6550(void) {
}

void func_801A6558(void) {
}

void func_801A6560(void) {
}

void func_801A6568(void) {
}

void func_801A6570(void) {
}

void func_801A6578(void) {
}

void func_801A6580(void) {
}

void func_801A6588(void) {
}

void func_801A6590(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A6598);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A65D4);

void func_801A667C(void) {
}

void func_801A6684(void) {
}

void func_801A668C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A6694);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A6750);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A6804);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A68BC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A6A98);

void func_801A6DFC(void) {
}

void func_801A6E04(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A6E0C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A6EB8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7070);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A751C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A756C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7630);

void func_801A77E4(void) {
    D_801B3528_Struct_Unk44 *unk44;

    unk44 = D_801B3528->unk44;
    unk44->unk0 = 0;
    D_801B3548 = NULL;
    D_801B352C->unk3E = D_801B3528->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A781C(void) {
    D_801B352C->unk3E = (D_801B352C->unk4A >> 8) << 7;
    D_801B3548++;
}

void func_801A7848(void) {

    D_801B3548 = (s16 *)((u8 *)D_801B3548 + D_801B3548[1]);
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7868);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A78CC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7990);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7AC8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7B44);

void func_801A7BEC(void) {
    D_801B3528->unk44->unk37 = 2;
    D_801B3548++;
}

void func_801A7C1C(void) {
    D_801B3528->unk44->unk37 = 3;
    D_801B3544->unkB6 = D_801B3548[1];
    D_801B3548 += 2;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7C54);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7CF4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7D48);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7D9C);

void func_801A7E14(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B3548[1] < value) {
        D_801B3548 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B3548[2];
        D_801B3548 = (s16 *)((u8 *)D_801B3548 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7E70);

void func_801A7F04(void) {
    D_801B3528->unk44->unk34 = 0x7F80;
    D_801B3548++;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7F2C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A7FFC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A807C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A813C);

void func_801A81D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A81D8);

void func_801A8390(void) {
    D_801B3548++;
}

void func_801A83A8(void) {

    D_801B3548 = (s16 *)((u8 *)D_801B3548 + D_801B3548[1]);
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A83C8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A8430);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A848C);

void func_801A84CC(void) {
    D_801B3548 += 2;
}

void func_801A84E4(void) {
    D_801B3548 += 2;
}

void func_801A84FC(void) {
    s32 value = D_801B3548[2];

    ((D_801B3538_Struct *)((u8 *)D_801B3538 + D_801B3548[1]))->unk14 = value;
    D_801B3548 += 3;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A8530);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A8590);

void func_801A85F0(void) {
    D_801B3544->unk12 = D_801B3548[1];
    D_801B3548 += 2;
}

void func_801A8614(void) {
    D_801B3544->unk12 = D_801B3548[1] + D_801B3544->unk1B;
    D_801B3548 += 2;
}

void func_801A8640(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B3548[1] < value) {
        D_801B3548 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B3548[2];
        D_801B3548 = (s16 *)((u8 *)D_801B3548 + value);
    }
}

void func_801A869C(void) {
}

void func_801A86A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A86AC);

void func_801A8754(void) {
    D_801B3548++;
}

void func_801A876C(void) {
    D_801B3540->unk6 = D_801B3548[1];
    D_801B3548 += 2;
}

void func_801A879C(void) {
    D_801B3544->unk48 = D_801B3548[1];
    D_801B3548 += 2;
}

void func_801A87C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A87C8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A8830);

void func_801A8890(void) {
}

void func_801A8898(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A88A0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A89E0);

void func_801A8AD4(void) {
    s16 *p = D_801B3548;
    s32 value = p[1];

    p += 2;
    D_801B3548 = p;
    value <<= 16;
    D_801B3530->unk74 = D_801B3530->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A8B04);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A8C04);

void func_801A8CA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A8CB0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A8D2C);

void func_801A8EE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A8EE8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A914C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9194);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A91FC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9238);

void func_801A9400(void) {
    D_801B4410 = 0;
}

void func_801A940C(void) {
    // The script holds a single byte at this position.
    D_801B3530->unkA2 = ((u8 *)D_801B3548)[2];
    D_801B3548 += 2;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A943C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A94AC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A950C);

void func_801A9584(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801B3548++;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A95A8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9668);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9704);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A977C);

void func_801A97DC(void) {
    D_801B3548 += 2;
}

void func_801A97F4(void) {
    D_801B3548 += 3;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A980C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9898);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A990C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9A1C);

void func_801A9A98(void) {
}

void func_801A9AA0(void) {
}

void func_801A9AA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9AB0);

static void func_801A9BC0(void) {
    s32 value = D_801B3544->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801B3548[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801B352C->unk4A >> 12) {
    case 5:
        if (value & mask) {
            break;
        }
        goto set_unk3E;
    case 4:
        if (value & mask) {
            goto set_unk3E;
        }
        break;
    case 3:
        if (value & mask) {
            goto skip;
        }
        goto jump;
    case 2:
        if (value & mask) {
            goto jump;
        }
        goto skip;
    case 1:
        mask = ~mask;
        value &= mask;
        D_801B3544->unk4A = value;
        break;
    default:
        value |= mask;
        D_801B3544->unk4A = value;
        break;
    jump:
        value = D_801B3548[2];
        D_801B3548 = (s16 *)((u8 *)D_801B3548 + value);
        return;
    skip:
        D_801B3548 += 3;
        return;
    set_unk3E:
        D_801B352C->unk3E = D_801B3544->unkC8;
        return;
    }
    D_801B3548 += 2;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9CDC);

void func_801A9D88(void) {
    D_801B3548 += 2;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9DA0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9DF4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9E48);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9ED0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9F3C);

void func_801A9F9C(void) {
}

void func_801A9FA4(void) {
    D_801B3548++;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801A9FBC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AA030);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AA0B0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AA504);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AA5FC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AA67C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AA71C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AA76C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AA87C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AA98C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AAA48);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AAAF0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AAB98);

void func_801AAC2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AAC34);

void func_801AACAC(void) {
}

void func_801AACB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AACBC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AAD04);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AADFC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AAEF8);

void func_801AAFDC(void) {
}

void func_801AAFE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AAFEC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AB1C0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AB3DC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AB424);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AB574);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AB698);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AB778);

void func_801AB82C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AB834);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AB9EC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ABA68);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ABB10);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ABBC4);

void func_801ABC20(void) {
    s32 value = D_801B3548[1];

    D_801B3548++;
    D_801B3544->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ABC44);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ABE54);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ABE94);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ABF44);

void func_801ABF8C(void) {
}

void func_801ABF94(void) {
    s32 index = D_801B3528->unkF0;

    D_801B3544->unkC[index] = 0;
    D_801B3544->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ABFC0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC040);

void func_801AC148(void) {
}

void func_801AC150(void) {
    func_801A1A0C(D_801B3548[1]);
    D_801B3544->unk1E = 1;
    D_801B3548 += 2;
}

void func_801AC1A4(void) {
    func_801AC150();
    D_801B3544->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC1D0);

void func_801AC218(void) {
    func_801AC150();
    D_801B3544->unk1E = D_801B352C->unk4A >> 12;
}

void func_801AC250(void) {
    func_801AC150();
    D_801B3544->unk1E = 9;
}

void func_801AC27C(void) {
    func_801AC150();
    D_801B3544->unk1C = 5;
}

void func_801AC2A8(void) {
    func_801AC150();
    D_801B3544->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC2D4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC314);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC374);

void func_801AC3B8(void) {
    D_801B3544->unkCA |= D_801B3544_STRUCT_UNKCA_FLAG_8000;
    D_801B3548++;
}

void func_801AC3E0(void) {
    D_801B3544->unkCA &= ~D_801B3544_STRUCT_UNKCA_FLAG_8000;
    D_801B3548++;
}

void func_801AC408(void) {
    func_801A10EC(D_801B352C->unk42);
    D_801B3548++;
}

void func_801AC444(void) {
    func_801A10EC(D_801B352C->unk42);
    D_801B3548++;
}

void func_801AC480(void) {
    func_801A114C(D_801B352C->unk42);
    D_801B3548++;
}

void func_801AC4BC(void) {
    D_801B3544->unkCA = D_801B3548[1];
    D_801B3548 += 2;
}

void func_801AC4E0(void) {
}

void func_801AC4E8(void) {
}

void func_801AC4F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC4F8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC5A4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC684);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC710);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC834);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC910);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC9A4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AC9EC);

void func_801ACB64(void) {
}

void func_801ACB6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ACB74);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ACC5C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ACD24);

void func_801ACDB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ACDB8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ACE24);

static void func_801ACF70(s32 arg0) {
    func_801AD2C0(arg0);
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ACF90);

void func_801AD000(void) {
    D_801B3548 += 4;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD018);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD114);

void func_801AD12C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD134);

void func_801AD1DC(void) {
    D_801B3544->unk92 = D_801B3548[1];
    D_801B3544->unk9A = D_801B3548[2];
    D_801B3548 += 3;
}

void func_801AD20C(void) {
}

void func_801AD214(void) {
}

void func_801AD21C(void) {
}

void func_801AD224(void) {
}

void func_801AD22C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD234);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD2C0);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD360);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD3E4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD4B8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD570);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD624);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD6F8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD7D8);

void func_801AD868(void) {
    D_801B3548 += 2;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD880);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AD978);

void func_801ADA34(void) {
    s32 value = D_801B3548[1];

    D_801B3548 += 2;
    D_801B3544->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ADA58);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ADB9C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ADC78);

void func_801ADD44(void) {
}

void func_801ADD4C(void) {
}

void func_801ADD54(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ADD5C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ADDE4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801ADF00);

void func_801AE270(void) {
}

void func_801AE278(void) {
}

void func_801AE280(void) {
    D_801B3544->unkBC = NULL;
    D_801B3544->unkCC &= 0x2FFFFFF;
    D_801B3544->unkD8 = func_801A16FC(D_801B3548[1]);
    func_801A1188(1);
    D_801B3548 += 2;
}

void func_801AE2FC(void) {
    func_801AE280();
    D_801B3544->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE328);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE370);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE408);

void func_801AE490(void) {
    D_801B3544->unkBC = D_801B3548 + 1;
    D_801B3548 += 4;
}

void func_801AE4B4(void) {
}

void func_801AE4BC(void) {
}

void func_801AE4C4(void) {
}

void func_801AE4CC(void) {
    D_801B3544_Struct *temp;

    D_801B3544->unkB8 = D_801B3548[1];
    func_801A1188(2);
    temp = D_801B3544;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801B3548 += 2;
}

void func_801AE534(void) {
    func_801AE4CC();
    D_801B3544->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE560);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE5D8);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE6A0);

void func_801AE76C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE774);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE7B4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE81C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE884);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AE89C);

void func_801AEAC8(void) {
    D_801B3540->unk0 = 1;
    func_801AE89C();
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AEAF4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AEC04);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AEC68);

void func_801AECDC(void) {
    s32 *unk8 = &D_801B3540->unk8; // a D_801B3540_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801B3540->unk0 = 0;
    D_801B3538->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AECFC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AEE08);

void func_801AF000(void) {
    D_801B352C->unk3E = (D_801B352C->unk4A >> 9) << 7;
    D_801B3548++;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF02C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF128);

void func_801AF18C(void) {
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF194);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF1EC);

void func_801AF244(void) {
    D_801B3548 += 2;
}

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF25C);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF2B4);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF328);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF378);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF3BC);

INCLUDE_ASM("asm/ovl/effect_233/nonmatchings/effect_233", func_801AF5AC);
