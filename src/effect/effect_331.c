#include "common.h"
#include "effect/effect_331.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801D8338_FLAG_80 0x80

#define D_801D8338_VALUE_FF 0xFF

void func_801ADA5C(void);

void func_801AD810(void);

void func_801AB698(void);

void func_801ADE2C(void);

s32 func_801AC724(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801D9174;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A008C);

static void func_801A00DC(void) {
    D_801D8294->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AEC5C;
    s32 i;


    for (i = 0; i < D_801AEC5C_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801D8338;

search:
    val = list[i];
    if (val == D_801D8338_VALUE_FF) {
        return;
    }
    if ((val & ~D_801D8338_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801D8338_VALUE_FF) {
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
    list = D_801D8338;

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

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801D8294->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801D8294->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801D829C_Struct *p = D_801D829C;
    RECT *rect = D_801D8EF8;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801D8294->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801D8294->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A321C);

void func_801A3410(void) {
    D_801D82A8_Struct *temp = D_801D82A8;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801D82A8_Struct *temp = D_801D82A8;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A387C);

void func_801A3978(void) {
    D_801D82A8_Struct *temp = D_801D82A8;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A39A0(void) {
}

void func_801A39A8(void) {
}

void func_801A39B0(void) {
}

void func_801A39B8(void) {
}

void func_801A39C0(void) {
}

void func_801A39C8(void) {
}

void func_801A39D0(void) {
}

void func_801A39D8(void) {
}

void func_801A39E0(void) {
}

void func_801A39E8(void) {
}

void func_801A39F0(void) {
}

void func_801A39F8(void) {
}

void func_801A3A00(void) {
}

void func_801A3A08(void) {
}

void func_801A3A10(void) {
}

void func_801A3A18(void) {
}

void func_801A3A20(void) {
}

void func_801A3A28(void) {
}

void func_801A3A30(void) {
}

void func_801A3A38(void) {
}

void func_801A3A40(void) {
}

void func_801A3A48(void) {
}

void func_801A3A50(void) {
}

void func_801A3A58(void) {
}

void func_801A3A60(void) {
}

void func_801A3A68(void) {
}

void func_801A3A70(void) {
}

void func_801A3A78(void) {
    D_801D82AC += 4;
}

void func_801A3A90(void) {
}

void func_801A3A98(void) {
}

void func_801A3AA0(void) {
}

void func_801A3AA8(void) {
}

void func_801A3AB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A3AB8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A3F58);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A4240);

void func_801A45E0(void) {
}

void func_801A45E8(void) {
}

void func_801A45F0(void) {
}

void func_801A45F8(void) {
}

void func_801A4600(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A4608);

void func_801A466C(void) {
}

void func_801A4674(void) {
}

void func_801A467C(void) {
}

void func_801A4684(void) {
}

void func_801A468C(void) {
}

void func_801A4694(void) {
}

void func_801A469C(void) {
}

void func_801A46A4(void) {
}

void func_801A46AC(void) {
}

void func_801A46B4(void) {
}

void func_801A46BC(void) {
}

void func_801A46C4(void) {
}

void func_801A46CC(void) {
}

void func_801A46D4(void) {
}

void func_801A46DC(void) {
}

void func_801A46E4(void) {
}

void func_801A46EC(void) {
}

void func_801A46F4(void) {
}

void func_801A46FC(void) {
}

void func_801A4704(void) {
}

void func_801A470C(void) {
}

void func_801A4714(void) {
}

void func_801A471C(void) {
}

void func_801A4724(void) {
}

void func_801A472C(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A4734);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A4778);

void func_801A4980(void) {
}

void func_801A4988(void) {
}

void func_801A4990(void) {
}

void func_801A4998(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A49A0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A49E8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A4A30);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A4AB8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A4B9C);

void func_801A4C24(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A4C2C);

void func_801A54E8(void) {
}

void func_801A54F0(void) {
}

void func_801A54F8(void) {
}

void func_801A5500(void) {
}

void func_801A5508(void) {
}

void func_801A5510(void) {
}

void func_801A5518(void) {
}

void func_801A5520(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A5528);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A56FC);

void func_801A58F0(void) {
}

void func_801A58F8(void) {
}

void func_801A5900(void) {
}

void func_801A5908(void) {
}

void func_801A5910(void) {
}

void func_801A5918(void) {
}

void func_801A5920(void) {
}

void func_801A5928(void) {
}

void func_801A5930(void) {
}

void func_801A5938(void) {
}

void func_801A5940(void) {
}

void func_801A5948(void) {
}

void func_801A5950(void) {
}

void func_801A5958(void) {
}

void func_801A5960(void) {
}

void func_801A5968(void) {
}

void func_801A5970(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A5978);

void func_801A5A38(void) {
}

void func_801A5A40(void) {
}

void func_801A5A48(void) {
}

void func_801A5A50(void) {
}

void func_801A5A58(void) {
}

void func_801A5A60(void) {
}

void func_801A5A68(void) {
}

void func_801A5A70(void) {
}

void func_801A5A78(void) {
}

void func_801A5A80(void) {
}

void func_801A5A88(void) {
}

void func_801A5A90(void) {
}

void func_801A5A98(void) {
}

void func_801A5AA0(void) {
}

void func_801A5AA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A5AB0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A5AEC);

void func_801A5B94(void) {
}

void func_801A5B9C(void) {
}

void func_801A5BA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A5BAC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A5C68);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A5D1C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A5DD4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A5FB0);

void func_801A6314(void) {
}

void func_801A631C(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A6324);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A63D0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A6588);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A6A34);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A6A84);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A6B48);

void func_801A6CFC(void) {
    D_801D828C_Struct_Unk44 *unk44;

    unk44 = D_801D828C->unk44;
    unk44->unk0 = 0;
    D_801D82AC = NULL;
    D_801D8290->unk3E = D_801D828C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A6D34(void) {
    D_801D8290->unk3E = (D_801D8290->unk4A >> 8) << 7;
    D_801D82AC++;
}

void func_801A6D60(void) {

    D_801D82AC = (s16 *)((u8 *)D_801D82AC + D_801D82AC[1]);
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A6D80);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A6DE4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A6EA8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A6FE0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A705C);

void func_801A7104(void) {
    D_801D828C->unk44->unk37 = 2;
    D_801D82AC++;
}

void func_801A7134(void) {
    D_801D828C->unk44->unk37 = 3;
    D_801D82A8->unkB6 = D_801D82AC[1];
    D_801D82AC += 2;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A716C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A720C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7260);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A72B4);

void func_801A732C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D82AC[1] < value) {
        D_801D82AC += 3;
    } else {
        // The offset is in bytes.
        value = D_801D82AC[2];
        D_801D82AC = (s16 *)((u8 *)D_801D82AC + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7388);

void func_801A741C(void) {
    D_801D828C->unk44->unk34 = 0x7F80;
    D_801D82AC++;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7444);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7514);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7594);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7654);

void func_801A76E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A76F0);

void func_801A78A8(void) {
    D_801D82AC++;
}

void func_801A78C0(void) {

    D_801D82AC = (s16 *)((u8 *)D_801D82AC + D_801D82AC[1]);
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A78E0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7948);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A79A4);

void func_801A79E4(void) {
    D_801D82AC += 2;
}

void func_801A79FC(void) {
    D_801D82AC += 2;
}

void func_801A7A14(void) {
    s32 value = D_801D82AC[2];

    ((D_801D829C_Struct *)((u8 *)D_801D829C + D_801D82AC[1]))->unk14 = value;
    D_801D82AC += 3;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7A48);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7AA8);

void func_801A7B08(void) {
    D_801D82A8->unk12 = D_801D82AC[1];
    D_801D82AC += 2;
}

void func_801A7B2C(void) {
    D_801D82A8->unk12 = D_801D82AC[1] + D_801D82A8->unk1B;
    D_801D82AC += 2;
}

void func_801A7B58(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D82AC[1] < value) {
        D_801D82AC += 3;
    } else {
        // The offset is in bytes.
        value = D_801D82AC[2];
        D_801D82AC = (s16 *)((u8 *)D_801D82AC + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7BB4);

void func_801A7BEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7BF4);

void func_801A7C9C(void) {
    D_801D82AC++;
}

void func_801A7CB4(void) {
    D_801D82A4->unk6 = D_801D82AC[1];
    D_801D82AC += 2;
}

void func_801A7CE4(void) {
    D_801D82A8->unk48 = D_801D82AC[1];
    D_801D82AC += 2;
}

void func_801A7D08(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7D10);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7D78);

void func_801A7DD8(void) {
}

void func_801A7DE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7DE8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A7F28);

void func_801A801C(void) {
    s16 *p = D_801D82AC;
    s32 value = p[1];

    p += 2;
    D_801D82AC = p;
    value <<= 16;
    D_801D8294->unk74 = D_801D8294->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A804C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A814C);

void func_801A81F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A81F8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8274);

void func_801A8428(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8430);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8694);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A86DC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8744);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8780);

void func_801A8948(void) {
    D_801D9174 = 0;
}

void func_801A8954(void) {
    // The script holds a single byte at this position.
    D_801D8294->unkA2 = ((u8 *)D_801D82AC)[2];
    D_801D82AC += 2;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8984);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A89F4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8A54);

void func_801A8ACC(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801D82AC++;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8AF0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8BB0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8C4C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8CC4);

void func_801A8D24(void) {
    D_801D82AC += 2;
}

void func_801A8D3C(void) {
    D_801D82AC += 3;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8D54);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8DE0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8E54);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8F64);

void func_801A8FE0(void) {
}

void func_801A8FE8(void) {
}

void func_801A8FF0(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A8FF8);

static void func_801A9108(void) {
    s32 value = D_801D82A8->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801D82AC[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801D8290->unk4A >> 12) {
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
        D_801D82A8->unk4A = value;
        break;
    default:
        value |= mask;
        D_801D82A8->unk4A = value;
        break;
    jump:
        value = D_801D82AC[2];
        D_801D82AC = (s16 *)((u8 *)D_801D82AC + value);
        return;
    skip:
        D_801D82AC += 3;
        return;
    set_unk3E:
        D_801D8290->unk3E = D_801D82A8->unkC8;
        return;
    }
    D_801D82AC += 2;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9224);

void func_801A92D0(void) {
    D_801D82AC += 2;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A92E8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A933C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9390);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9418);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9484);

void func_801A94E4(void) {
}

void func_801A94EC(void) {
    D_801D82AC++;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9504);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9578);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A95F8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9A4C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9B44);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9BC4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9C64);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9CB4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9DC4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9ED4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801A9F90);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA038);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA0E0);

void func_801AA174(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA17C);

void func_801AA1F4(void) {
}

void func_801AA1FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA204);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA24C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA344);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA440);

void func_801AA524(void) {
}

void func_801AA52C(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA534);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA708);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA924);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AA96C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AAABC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AABE0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AACC0);

void func_801AAD74(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AAD7C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AAF34);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AAFB0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB058);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB10C);

void func_801AB168(void) {
    s32 value = D_801D82AC[1];

    D_801D82AC++;
    D_801D82A8->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB18C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB39C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB3DC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB48C);

void func_801AB4D4(void) {
}

void func_801AB4DC(void) {
    s32 index = D_801D828C->unkF0;

    D_801D82A8->unkC[index] = 0;
    D_801D82A8->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB508);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB588);

void func_801AB690(void) {
}

void func_801AB698(void) {
    func_801A17B8(D_801D82AC[1]);
    D_801D82A8->unk1E = 1;
    D_801D82AC += 2;
}

void func_801AB6EC(void) {
    func_801AB698();
    D_801D82A8->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB718);

void func_801AB760(void) {
    func_801AB698();
    D_801D82A8->unk1E = D_801D8290->unk4A >> 12;
}

void func_801AB798(void) {
    func_801AB698();
    D_801D82A8->unk1E = 9;
}

void func_801AB7C4(void) {
    func_801AB698();
    D_801D82A8->unk1C = 5;
}

void func_801AB7F0(void) {
    func_801AB698();
    D_801D82A8->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB81C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB85C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AB8BC);

void func_801AB900(void) {
    D_801D82A8->unkCA |= D_801D82A8_STRUCT_UNKCA_FLAG_8000;
    D_801D82AC++;
}

void func_801AB928(void) {
    D_801D82A8->unkCA &= ~D_801D82A8_STRUCT_UNKCA_FLAG_8000;
    D_801D82AC++;
}

void func_801AB950(void) {
    func_801A10EC(D_801D8290->unk42);
    D_801D82AC++;
}

void func_801AB98C(void) {
    func_801A10EC(D_801D8290->unk42);
    D_801D82AC++;
}

void func_801AB9C8(void) {
    func_801A114C(D_801D8290->unk42);
    D_801D82AC++;
}

void func_801ABA04(void) {
    D_801D82A8->unkCA = D_801D82AC[1];
    D_801D82AC += 2;
}

void func_801ABA28(void) {
}

void func_801ABA30(void) {
}

void func_801ABA38(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ABA40);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ABAEC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ABBCC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ABC58);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ABD7C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ABE58);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ABEEC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ABF34);

void func_801AC0AC(void) {
}

void func_801AC0B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC0BC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC1A4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC26C);

void func_801AC2F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC300);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC36C);

static void func_801AC4B8(s32 arg0) {
    func_801AC724(arg0);
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC4D8);

void func_801AC548(void) {
    D_801D82AC += 4;
}

void func_801AC560(void) {
    D_801D82AC += 3;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC578);

void func_801AC590(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC598);

void func_801AC640(void) {
    D_801D82A8->unk92 = D_801D82AC[1];
    D_801D82A8->unk9A = D_801D82AC[2];
    D_801D82AC += 3;
}

void func_801AC670(void) {
}

void func_801AC678(void) {
}

void func_801AC680(void) {
}

void func_801AC688(void) {
}

void func_801AC690(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC698);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC724);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC7C4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC848);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC91C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AC9D4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ACA88);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ACB5C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ACC3C);

void func_801ACCCC(void) {
    D_801D82AC += 2;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ACCE4);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ACDDC);

void func_801ACE98(void) {
    s32 value = D_801D82AC[1];

    D_801D82AC += 2;
    D_801D82A8->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ACEBC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AD000);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AD0DC);

void func_801AD1A8(void) {
}

void func_801AD1B0(void) {
}

void func_801AD1B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AD1C0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AD248);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AD364);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AD6D4);

void func_801AD808(void) {
}

void func_801AD810(void) {
    D_801D82A8->unkBC = NULL;
    D_801D82A8->unkCC &= 0x2FFFFFF;
    D_801D82A8->unkD8 = func_801A16FC(D_801D82AC[1]);
    func_801A1188(1);
    D_801D82AC += 2;
}

void func_801AD88C(void) {
    func_801AD810();
    D_801D82A8->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AD8B8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AD900);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AD998);

void func_801ADA20(void) {
    D_801D82A8->unkBC = D_801D82AC + 1;
    D_801D82AC += 4;
}

void func_801ADA44(void) {
}

void func_801ADA4C(void) {
}

void func_801ADA54(void) {
}

void func_801ADA5C(void) {
    D_801D82A8_Struct *temp;

    D_801D82A8->unkB8 = D_801D82AC[1];
    func_801A1188(2);
    temp = D_801D82A8;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801D82AC += 2;
}

void func_801ADAC4(void) {
    func_801ADA5C();
    D_801D82A8->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ADAF0);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ADB68);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ADC30);

void func_801ADCFC(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ADD04);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ADD44);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ADDAC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ADE14);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801ADE2C);

void func_801AE058(void) {
    D_801D82A4->unk0 = 1;
    func_801ADE2C();
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE084);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE194);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE1F8);

void func_801AE26C(void) {
    s32 *unk8 = &D_801D82A4->unk8; // a D_801D82A4_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801D82A4->unk0 = 0;
    D_801D829C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE28C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE398);

void func_801AE590(void) {
    D_801D8290->unk3E = (D_801D8290->unk4A >> 9) << 7;
    D_801D82AC++;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE5BC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE6B8);

void func_801AE71C(void) {
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE724);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE77C);

void func_801AE7D4(void) {
    D_801D82AC += 2;
}

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE7EC);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE844);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE8B8);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE908);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AE94C);

INCLUDE_ASM("asm/ovl/effect_331/nonmatchings/effect_331", func_801AEB3C);
