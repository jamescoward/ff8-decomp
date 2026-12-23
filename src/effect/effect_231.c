/**
 * @file effect_231.c
 * @brief Disease Breath
 */
#include "common.h"
#include "effect/effect_231.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801D7880_FLAG_80 0x80

#define D_801D7880_VALUE_FF 0xFF

void func_801AE2C0(void);

void func_801AE074(void);

void func_801AC028(void);

void func_801AE690(void);

s32 func_801AD0B4(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801D86BC;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A008C);

static void func_801A00DC(void) {
    D_801D77DC->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF4D8;
    s32 i;


    for (i = 0; i < D_801AF4D8_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801D7880;

search:
    val = list[i];
    if (val == D_801D7880_VALUE_FF) {
        return;
    }
    if ((val & ~D_801D7880_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801D7880_VALUE_FF) {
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
    list = D_801D7880;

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

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801D77DC->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801D77DC->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801D77E4_Struct *p = D_801D77E4;
    RECT *rect = D_801D8440;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801D77DC->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801D77DC->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A321C);

void func_801A3410(void) {
    D_801D77F0_Struct *temp = D_801D77F0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801D77F0_Struct *temp = D_801D77F0;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3688);

void func_801A3758(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3760);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A38EC);

void func_801A39F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3A00);

void func_801A3AFC(void) {
    D_801D77F0_Struct *temp = D_801D77F0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3B24(void) {
}

void func_801A3B2C(void) {
}

void func_801A3B34(void) {
}

void func_801A3B3C(void) {
}

void func_801A3B44(void) {
}

void func_801A3B4C(void) {
}

void func_801A3B54(void) {
}

void func_801A3B5C(void) {
}

void func_801A3B64(void) {
}

void func_801A3B6C(void) {
}

void func_801A3B74(void) {
}

void func_801A3B7C(void) {
}

void func_801A3B84(void) {
}

void func_801A3B8C(void) {
}

void func_801A3B94(void) {
}

void func_801A3B9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3BA4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3C7C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3D0C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3DF0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3E3C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3E8C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3EE4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A3F8C);

void func_801A3FC8(void) {
}

void func_801A3FD0(void) {
}

void func_801A3FD8(void) {
}

void func_801A3FE0(void) {
    D_801D77F4 += 4;
}

void func_801A3FF8(void) {
}

void func_801A4000(void) {
}

void func_801A4008(void) {
}

void func_801A4010(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A4018);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A48C4);

void func_801A4D64(void) {
}

void func_801A4D6C(void) {
}

void func_801A4D74(void) {
}

void func_801A4D7C(void) {
}

void func_801A4D84(void) {
}

void func_801A4D8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A4D94);

void func_801A4DF8(void) {
}

void func_801A4E00(void) {
}

void func_801A4E08(void) {
}

void func_801A4E10(void) {
}

void func_801A4E18(void) {
}

void func_801A4E20(void) {
}

void func_801A4E28(void) {
}

void func_801A4E30(void) {
}

void func_801A4E38(void) {
}

void func_801A4E40(void) {
}

void func_801A4E48(void) {
}

void func_801A4E50(void) {
}

void func_801A4E58(void) {
}

void func_801A4E60(void) {
}

void func_801A4E68(void) {
}

void func_801A4E70(void) {
}

void func_801A4E78(void) {
}

void func_801A4E80(void) {
}

void func_801A4E88(void) {
}

void func_801A4E90(void) {
}

void func_801A4E98(void) {
}

void func_801A4EA0(void) {
}

void func_801A4EA8(void) {
}

void func_801A4EB0(void) {
}

void func_801A4EB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A4EC0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A4F04);

void func_801A510C(void) {
}

void func_801A5114(void) {
}

void func_801A511C(void) {
}

void func_801A5124(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A512C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A5174);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A51BC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A5244);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A5328);

void func_801A53B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A53B8);

void func_801A5C74(void) {
}

void func_801A5C7C(void) {
}

void func_801A5C84(void) {
}

void func_801A5C8C(void) {
}

void func_801A5C94(void) {
}

void func_801A5C9C(void) {
}

void func_801A5CA4(void) {
}

void func_801A5CAC(void) {
}

void func_801A5CB4(void) {
}

void func_801A5CBC(void) {
}

void func_801A5CC4(void) {
}

void func_801A5CCC(void) {
}

void func_801A5CD4(void) {
}

void func_801A5CDC(void) {
}

void func_801A5CE4(void) {
}

void func_801A5CEC(void) {
}

void func_801A5CF4(void) {
}

void func_801A5CFC(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A5D04);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A5EE8);

void func_801A6114(void) {
}

void func_801A611C(void) {
}

void func_801A6124(void) {
}

void func_801A612C(void) {
}

void func_801A6134(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A613C);

void func_801A6330(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A6338);

void func_801A63F8(void) {
}

void func_801A6400(void) {
}

void func_801A6408(void) {
}

void func_801A6410(void) {
}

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

void func_801A6460(void) {
}

void func_801A6468(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A6470);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A64AC);

void func_801A6554(void) {
}

void func_801A655C(void) {
}

void func_801A6564(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A656C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A6628);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A66DC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A6794);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A6970);

void func_801A6CD4(void) {
}

void func_801A6CDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A6CE4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A6D90);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A6F48);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A73F4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7444);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7508);

void func_801A76BC(void) {
    D_801D77D4_Struct_Unk44 *unk44;

    unk44 = D_801D77D4->unk44;
    unk44->unk0 = 0;
    D_801D77F4 = NULL;
    D_801D77D8->unk3E = D_801D77D4->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A76F4(void) {
    D_801D77D8->unk3E = (D_801D77D8->unk4A >> 8) << 7;
    D_801D77F4++;
}

void func_801A7720(void) {

    D_801D77F4 = (s16 *)((u8 *)D_801D77F4 + D_801D77F4[1]);
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7740);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A77A4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7868);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A79A0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7A1C);

void func_801A7AC4(void) {
    D_801D77D4->unk44->unk37 = 2;
    D_801D77F4++;
}

void func_801A7AF4(void) {
    D_801D77D4->unk44->unk37 = 3;
    D_801D77F0->unkB6 = D_801D77F4[1];
    D_801D77F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7B2C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7BCC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7C20);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7C74);

void func_801A7CEC(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D77F4[1] < value) {
        D_801D77F4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D77F4[2];
        D_801D77F4 = (s16 *)((u8 *)D_801D77F4 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7D48);

void func_801A7DDC(void) {
    D_801D77D4->unk44->unk34 = 0x7F80;
    D_801D77F4++;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7E04);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7ED4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A7F54);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8014);

void func_801A80A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A80B0);

void func_801A8268(void) {
    D_801D77F4++;
}

void func_801A8280(void) {

    D_801D77F4 = (s16 *)((u8 *)D_801D77F4 + D_801D77F4[1]);
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A82A0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8308);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8364);

void func_801A83A4(void) {
    D_801D77F4 += 2;
}

void func_801A83BC(void) {
    D_801D77F4 += 2;
}

void func_801A83D4(void) {
    s32 value = D_801D77F4[2];

    ((D_801D77E4_Struct *)((u8 *)D_801D77E4 + D_801D77F4[1]))->unk14 = value;
    D_801D77F4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8408);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8468);

void func_801A84C8(void) {
    D_801D77F0->unk12 = D_801D77F4[1];
    D_801D77F4 += 2;
}

void func_801A84EC(void) {
    D_801D77F0->unk12 = D_801D77F4[1] + D_801D77F0->unk1B;
    D_801D77F4 += 2;
}

void func_801A8518(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D77F4[1] < value) {
        D_801D77F4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D77F4[2];
        D_801D77F4 = (s16 *)((u8 *)D_801D77F4 + value);
    }
}

void func_801A8574(void) {
}

void func_801A857C(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8584);

void func_801A862C(void) {
    D_801D77F4++;
}

void func_801A8644(void) {
    D_801D77EC->unk6 = D_801D77F4[1];
    D_801D77F4 += 2;
}

void func_801A8674(void) {
    D_801D77F0->unk48 = D_801D77F4[1];
    D_801D77F4 += 2;
}

void func_801A8698(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A86A0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8708);

void func_801A8768(void) {
}

void func_801A8770(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8778);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A88B8);

void func_801A89AC(void) {
    s16 *p = D_801D77F4;
    s32 value = p[1];

    p += 2;
    D_801D77F4 = p;
    value <<= 16;
    D_801D77DC->unk74 = D_801D77DC->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A89DC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8ADC);

void func_801A8B80(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8B88);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8C04);

void func_801A8DB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A8DC0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9024);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A906C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A90D4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9110);

void func_801A92D8(void) {
    D_801D86BC = 0;
}

void func_801A92E4(void) {
    // The script holds a single byte at this position.
    D_801D77DC->unkA2 = ((u8 *)D_801D77F4)[2];
    D_801D77F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9314);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9384);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A93E4);

void func_801A945C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801D77F4++;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9480);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9540);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A95DC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9654);

void func_801A96B4(void) {
    D_801D77F4 += 2;
}

void func_801A96CC(void) {
    D_801D77F4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A96E4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9770);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A97E4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A98F4);

void func_801A9970(void) {
}

void func_801A9978(void) {
}

void func_801A9980(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9988);

static void func_801A9A98(void) {
    s32 value = D_801D77F0->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801D77F4[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801D77D8->unk4A >> 12) {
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
        D_801D77F0->unk4A = value;
        break;
    default:
        value |= mask;
        D_801D77F0->unk4A = value;
        break;
    jump:
        value = D_801D77F4[2];
        D_801D77F4 = (s16 *)((u8 *)D_801D77F4 + value);
        return;
    skip:
        D_801D77F4 += 3;
        return;
    set_unk3E:
        D_801D77D8->unk3E = D_801D77F0->unkC8;
        return;
    }
    D_801D77F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9BB4);

void func_801A9C60(void) {
    D_801D77F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9C78);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9CCC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9D20);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9DA8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9E14);

void func_801A9E74(void) {
}

void func_801A9E7C(void) {
    D_801D77F4++;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9E94);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9F08);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801A9F88);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AA3DC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AA4D4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AA554);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AA5F4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AA644);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AA754);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AA864);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AA920);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AA9C8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AAA70);

void func_801AAB04(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AAB0C);

void func_801AAB84(void) {
}

void func_801AAB8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AAB94);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AABDC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AACD4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AADD0);

void func_801AAEB4(void) {
}

void func_801AAEBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AAEC4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB098);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB2B4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB2FC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB44C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB570);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB650);

void func_801AB704(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB70C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB8C4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB940);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AB9E8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ABA9C);

void func_801ABAF8(void) {
    s32 value = D_801D77F4[1];

    D_801D77F4++;
    D_801D77F0->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ABB1C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ABD2C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ABD6C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ABE1C);

void func_801ABE64(void) {
}

void func_801ABE6C(void) {
    s32 index = D_801D77D4->unkF0;

    D_801D77F0->unkC[index] = 0;
    D_801D77F0->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ABE98);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ABF18);

void func_801AC020(void) {
}

void func_801AC028(void) {
    func_801A17B8(D_801D77F4[1]);
    D_801D77F0->unk1E = 1;
    D_801D77F4 += 2;
}

void func_801AC07C(void) {
    func_801AC028();
    D_801D77F0->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC0A8);

void func_801AC0F0(void) {
    func_801AC028();
    D_801D77F0->unk1E = D_801D77D8->unk4A >> 12;
}

void func_801AC128(void) {
    func_801AC028();
    D_801D77F0->unk1E = 9;
}

void func_801AC154(void) {
    func_801AC028();
    D_801D77F0->unk1C = 5;
}

void func_801AC180(void) {
    func_801AC028();
    D_801D77F0->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC1AC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC1EC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC24C);

void func_801AC290(void) {
    D_801D77F0->unkCA |= D_801D77F0_STRUCT_UNKCA_FLAG_8000;
    D_801D77F4++;
}

void func_801AC2B8(void) {
    D_801D77F0->unkCA &= ~D_801D77F0_STRUCT_UNKCA_FLAG_8000;
    D_801D77F4++;
}

void func_801AC2E0(void) {
    func_801A10EC(D_801D77D8->unk42);
    D_801D77F4++;
}

void func_801AC31C(void) {
    func_801A10EC(D_801D77D8->unk42);
    D_801D77F4++;
}

void func_801AC358(void) {
    func_801A114C(D_801D77D8->unk42);
    D_801D77F4++;
}

void func_801AC394(void) {
    D_801D77F0->unkCA = D_801D77F4[1];
    D_801D77F4 += 2;
}

void func_801AC3B8(void) {
}

void func_801AC3C0(void) {
}

void func_801AC3C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC3D0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC47C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC55C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC5E8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC70C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC7E8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC87C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AC8C4);

void func_801ACA3C(void) {
}

void func_801ACA44(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ACA4C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ACB34);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ACBFC);

void func_801ACC88(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ACC90);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ACCFC);

static void func_801ACE48(s32 arg0) {
    func_801AD0B4(arg0);
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ACE68);

void func_801ACED8(void) {
    D_801D77F4 += 4;
}

void func_801ACEF0(void) {
    D_801D77F4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ACF08);

void func_801ACF20(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ACF28);

void func_801ACFD0(void) {
    D_801D77F0->unk92 = D_801D77F4[1];
    D_801D77F0->unk9A = D_801D77F4[2];
    D_801D77F4 += 3;
}

void func_801AD000(void) {
}

void func_801AD008(void) {
}

void func_801AD010(void) {
}

void func_801AD018(void) {
}

void func_801AD020(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD028);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD0B4);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD154);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD1D8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD2AC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD364);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD418);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD4EC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD5CC);

void func_801AD65C(void) {
    D_801D77F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD674);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD76C);

void func_801AD828(void) {
    s32 value = D_801D77F4[1];

    D_801D77F4 += 2;
    D_801D77F0->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD84C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AD990);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ADA6C);

void func_801ADB38(void) {
}

void func_801ADB40(void) {
}

void func_801ADB48(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ADB50);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ADBD8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801ADCF4);

void func_801AE064(void) {
}

void func_801AE06C(void) {
}

void func_801AE074(void) {
    D_801D77F0->unkBC = NULL;
    D_801D77F0->unkCC &= 0x2FFFFFF;
    D_801D77F0->unkD8 = func_801A16FC(D_801D77F4[1]);
    func_801A1188(1);
    D_801D77F4 += 2;
}

void func_801AE0F0(void) {
    func_801AE074();
    D_801D77F0->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE11C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE164);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE1FC);

void func_801AE284(void) {
    D_801D77F0->unkBC = D_801D77F4 + 1;
    D_801D77F4 += 4;
}

void func_801AE2A8(void) {
}

void func_801AE2B0(void) {
}

void func_801AE2B8(void) {
}

void func_801AE2C0(void) {
    D_801D77F0_Struct *temp;

    D_801D77F0->unkB8 = D_801D77F4[1];
    func_801A1188(2);
    temp = D_801D77F0;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801D77F4 += 2;
}

void func_801AE328(void) {
    func_801AE2C0();
    D_801D77F0->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE354);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE3CC);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE494);

void func_801AE560(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE568);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE5A8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE610);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE678);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE690);

void func_801AE8BC(void) {
    D_801D77EC->unk0 = 1;
    func_801AE690();
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE8E8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AE9F8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AEA5C);

void func_801AEAD0(void) {
    s32 *unk8 = &D_801D77EC->unk8; // a D_801D77EC_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801D77EC->unk0 = 0;
    D_801D77E4->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AEAF0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AEBFC);

void func_801AEDF4(void) {
    D_801D77D8->unk3E = (D_801D77D8->unk4A >> 9) << 7;
    D_801D77F4++;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AEE20);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AEF1C);

void func_801AEF80(void) {
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AEF88);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AEFE0);

void func_801AF038(void) {
    D_801D77F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AF050);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AF0A8);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AF11C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AF16C);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AF1B0);

INCLUDE_ASM("asm/ovl/effect_231/nonmatchings/effect_231", func_801AF3A0);
