/**
 * @file effect_229.c
 * @brief Homing Laser (Quistis)
 */
#include "common.h"
#include "effect/effect_229.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801DA444_FLAG_80 0x80

#define D_801DA444_VALUE_FF 0xFF

void func_801AEB9C(void);

void func_801AE950(void);

void func_801AC7D8(void);

void func_801AEF6C(void);

s32 func_801AD864(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801DB280;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A008C);

static void func_801A00DC(void) {
    D_801DA3A0->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AFDD0;
    s32 i;


    for (i = 0; i < D_801AFDD0_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801DA444;

search:
    val = list[i];
    if (val == D_801DA444_VALUE_FF) {
        return;
    }
    if ((val & ~D_801DA444_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801DA444_VALUE_FF) {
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
    list = D_801DA444;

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

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801DA3A0->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801DA3A0->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801DA3A8_Struct *p = D_801DA3A8;
    RECT *rect = D_801DB004;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801DA3A0->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801DA3A0->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A321C);

void func_801A3410(void) {
    D_801DA3B4_Struct *temp = D_801DA3B4;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801DA3B4_Struct *temp = D_801DA3B4;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A387C);

void func_801A3978(void) {
    D_801DA3B4_Struct *temp = D_801DA3B4;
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

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A3A60);

void func_801A3AEC(void) {
}

void func_801A3AF4(void) {
}

void func_801A3AFC(void) {
    D_801DA3B8 += 4;
}

void func_801A3B14(void) {
}

void func_801A3B1C(void) {
}

void func_801A3B24(void) {
}

void func_801A3B2C(void) {
}

void func_801A3B34(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A3B3C);

void func_801A3FDC(void) {
}

void func_801A3FE4(void) {
}

void func_801A3FEC(void) {
}

void func_801A3FF4(void) {
}

void func_801A3FFC(void) {
}

void func_801A4004(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A400C);

void func_801A4070(void) {
}

void func_801A4078(void) {
}

void func_801A4080(void) {
}

void func_801A4088(void) {
}

void func_801A4090(void) {
}

void func_801A4098(void) {
}

void func_801A40A0(void) {
}

void func_801A40A8(void) {
}

void func_801A40B0(void) {
}

void func_801A40B8(void) {
}

void func_801A40C0(void) {
}

void func_801A40C8(void) {
}

void func_801A40D0(void) {
}

void func_801A40D8(void) {
}

void func_801A40E0(void) {
}

void func_801A40E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A40F0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A4F80);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A4FE4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A5124);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A51B4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A5248);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A5404);

void func_801A56AC(void) {
}

void func_801A56B4(void) {
}

void func_801A56BC(void) {
}

void func_801A56C4(void) {
}

void func_801A56CC(void) {
}

void func_801A56D4(void) {
}

void func_801A56DC(void) {
}

void func_801A56E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A56EC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A5730);

void func_801A5938(void) {
}

void func_801A5940(void) {
}

void func_801A5948(void) {
}

void func_801A5950(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A5958);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A59A0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A59E8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A5A70);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A5B54);

void func_801A5BDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A5BE4);

void func_801A64A0(void) {
}

void func_801A64A8(void) {
}

void func_801A64B0(void) {
}

void func_801A64B8(void) {
}

void func_801A64C0(void) {
}

void func_801A64C8(void) {
}

void func_801A64D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A64D8);

void func_801A669C(void) {
}

void func_801A66A4(void) {
}

void func_801A66AC(void) {
}

void func_801A66B4(void) {
}

void func_801A66BC(void) {
}

void func_801A66C4(void) {
}

void func_801A66CC(void) {
}

void func_801A66D4(void) {
}

void func_801A66DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A66E4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A68C4);

void func_801A6AA8(void) {
}

void func_801A6AB0(void) {
}

void func_801A6AB8(void) {
}

void func_801A6AC0(void) {
}

void func_801A6AC8(void) {
}

void func_801A6AD0(void) {
}

void func_801A6AD8(void) {
}

void func_801A6AE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A6AE8);

void func_801A6BA8(void) {
}

void func_801A6BB0(void) {
}

void func_801A6BB8(void) {
}

void func_801A6BC0(void) {
}

void func_801A6BC8(void) {
}

void func_801A6BD0(void) {
}

void func_801A6BD8(void) {
}

void func_801A6BE0(void) {
}

void func_801A6BE8(void) {
}

void func_801A6BF0(void) {
}

void func_801A6BF8(void) {
}

void func_801A6C00(void) {
}

void func_801A6C08(void) {
}

void func_801A6C10(void) {
}

void func_801A6C18(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A6C20);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A6C5C);

void func_801A6D04(void) {
}

void func_801A6D0C(void) {
}

void func_801A6D14(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A6D1C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A6DD8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A6E8C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A6F44);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A7120);

void func_801A7484(void) {
}

void func_801A748C(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A7494);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A7540);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A76F8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A7BA4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A7BF4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A7CB8);

void func_801A7E6C(void) {
    D_801DA398_Struct_Unk44 *unk44;

    unk44 = D_801DA398->unk44;
    unk44->unk0 = 0;
    D_801DA3B8 = NULL;
    D_801DA39C->unk3E = D_801DA398->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A7EA4(void) {
    D_801DA39C->unk3E = (D_801DA39C->unk4A >> 8) << 7;
    D_801DA3B8++;
}

void func_801A7ED0(void) {

    D_801DA3B8 = (s16 *)((u8 *)D_801DA3B8 + D_801DA3B8[1]);
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A7EF0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A7F54);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8018);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8150);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A81CC);

void func_801A8274(void) {
    D_801DA398->unk44->unk37 = 2;
    D_801DA3B8++;
}

void func_801A82A4(void) {
    D_801DA398->unk44->unk37 = 3;
    D_801DA3B4->unkB6 = D_801DA3B8[1];
    D_801DA3B8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A82DC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A837C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A83D0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8424);

void func_801A849C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DA3B8[1] < value) {
        D_801DA3B8 += 3;
    } else {
        // The offset is in bytes.
        value = D_801DA3B8[2];
        D_801DA3B8 = (s16 *)((u8 *)D_801DA3B8 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A84F8);

void func_801A858C(void) {
    D_801DA398->unk44->unk34 = 0x7F80;
    D_801DA3B8++;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A85B4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8684);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8704);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A87C4);

void func_801A8858(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8860);

void func_801A8A18(void) {
    D_801DA3B8++;
}

void func_801A8A30(void) {

    D_801DA3B8 = (s16 *)((u8 *)D_801DA3B8 + D_801DA3B8[1]);
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8A50);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8AB8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8B14);

void func_801A8B54(void) {
    D_801DA3B8 += 2;
}

void func_801A8B6C(void) {
    D_801DA3B8 += 2;
}

void func_801A8B84(void) {
    s32 value = D_801DA3B8[2];

    ((D_801DA3A8_Struct *)((u8 *)D_801DA3A8 + D_801DA3B8[1]))->unk14 = value;
    D_801DA3B8 += 3;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8BB8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8C18);

void func_801A8C78(void) {
    D_801DA3B4->unk12 = D_801DA3B8[1];
    D_801DA3B8 += 2;
}

void func_801A8C9C(void) {
    D_801DA3B4->unk12 = D_801DA3B8[1] + D_801DA3B4->unk1B;
    D_801DA3B8 += 2;
}

void func_801A8CC8(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DA3B8[1] < value) {
        D_801DA3B8 += 3;
    } else {
        // The offset is in bytes.
        value = D_801DA3B8[2];
        D_801DA3B8 = (s16 *)((u8 *)D_801DA3B8 + value);
    }
}

void func_801A8D24(void) {
}

void func_801A8D2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8D34);

void func_801A8DDC(void) {
    D_801DA3B8++;
}

void func_801A8DF4(void) {
    D_801DA3B0->unk6 = D_801DA3B8[1];
    D_801DA3B8 += 2;
}

void func_801A8E24(void) {
    D_801DA3B4->unk48 = D_801DA3B8[1];
    D_801DA3B8 += 2;
}

void func_801A8E48(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8E50);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8EB8);

void func_801A8F18(void) {
}

void func_801A8F20(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A8F28);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9068);

void func_801A915C(void) {
    s16 *p = D_801DA3B8;
    s32 value = p[1];

    p += 2;
    D_801DA3B8 = p;
    value <<= 16;
    D_801DA3A0->unk74 = D_801DA3A0->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A918C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A928C);

void func_801A9330(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9338);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A93B4);

void func_801A9568(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9570);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A97D4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A981C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9884);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A98C0);

void func_801A9A88(void) {
    D_801DB280 = 0;
}

void func_801A9A94(void) {
    // The script holds a single byte at this position.
    D_801DA3A0->unkA2 = ((u8 *)D_801DA3B8)[2];
    D_801DA3B8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9AC4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9B34);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9B94);

void func_801A9C0C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801DA3B8++;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9C30);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9CF0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9D8C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9E04);

void func_801A9E64(void) {
    D_801DA3B8 += 2;
}

void func_801A9E7C(void) {
    D_801DA3B8 += 3;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9E94);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9F20);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801A9F94);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA0A4);

void func_801AA120(void) {
}

void func_801AA128(void) {
}

void func_801AA130(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA138);

static void func_801AA248(void) {
    s32 value = D_801DA3B4->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801DA3B8[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801DA39C->unk4A >> 12) {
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
        D_801DA3B4->unk4A = value;
        break;
    default:
        value |= mask;
        D_801DA3B4->unk4A = value;
        break;
    jump:
        value = D_801DA3B8[2];
        D_801DA3B8 = (s16 *)((u8 *)D_801DA3B8 + value);
        return;
    skip:
        D_801DA3B8 += 3;
        return;
    set_unk3E:
        D_801DA39C->unk3E = D_801DA3B4->unkC8;
        return;
    }
    D_801DA3B8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA364);

void func_801AA410(void) {
    D_801DA3B8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA428);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA47C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA4D0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA558);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA5C4);

void func_801AA624(void) {
}

void func_801AA62C(void) {
    D_801DA3B8++;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA644);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA6B8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AA738);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AAB8C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AAC84);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AAD04);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AADA4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AADF4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AAF04);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB014);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB0D0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB178);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB220);

void func_801AB2B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB2BC);

void func_801AB334(void) {
}

void func_801AB33C(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB344);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB38C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB484);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB580);

void func_801AB664(void) {
}

void func_801AB66C(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB674);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AB848);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ABA64);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ABAAC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ABBFC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ABD20);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ABE00);

void func_801ABEB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ABEBC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC074);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC0F0);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC198);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC24C);

void func_801AC2A8(void) {
    s32 value = D_801DA3B8[1];

    D_801DA3B8++;
    D_801DA3B4->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC2CC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC4DC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC51C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC5CC);

void func_801AC614(void) {
}

void func_801AC61C(void) {
    s32 index = D_801DA398->unkF0;

    D_801DA3B4->unkC[index] = 0;
    D_801DA3B4->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC648);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC6C8);

void func_801AC7D0(void) {
}

void func_801AC7D8(void) {
    func_801A17B8(D_801DA3B8[1]);
    D_801DA3B4->unk1E = 1;
    D_801DA3B8 += 2;
}

void func_801AC82C(void) {
    func_801AC7D8();
    D_801DA3B4->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC858);

void func_801AC8A0(void) {
    func_801AC7D8();
    D_801DA3B4->unk1E = D_801DA39C->unk4A >> 12;
}

void func_801AC8D8(void) {
    func_801AC7D8();
    D_801DA3B4->unk1E = 9;
}

void func_801AC904(void) {
    func_801AC7D8();
    D_801DA3B4->unk1C = 5;
}

void func_801AC930(void) {
    func_801AC7D8();
    D_801DA3B4->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC95C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC99C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AC9FC);

void func_801ACA40(void) {
    D_801DA3B4->unkCA |= D_801DA3B4_STRUCT_UNKCA_FLAG_8000;
    D_801DA3B8++;
}

void func_801ACA68(void) {
    D_801DA3B4->unkCA &= ~D_801DA3B4_STRUCT_UNKCA_FLAG_8000;
    D_801DA3B8++;
}

void func_801ACA90(void) {
    func_801A10EC(D_801DA39C->unk42);
    D_801DA3B8++;
}

void func_801ACACC(void) {
    func_801A10EC(D_801DA39C->unk42);
    D_801DA3B8++;
}

void func_801ACB08(void) {
    func_801A114C(D_801DA39C->unk42);
    D_801DA3B8++;
}

void func_801ACB44(void) {
    D_801DA3B4->unkCA = D_801DA3B8[1];
    D_801DA3B8 += 2;
}

void func_801ACB68(void) {
}

void func_801ACB70(void) {
}

void func_801ACB78(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ACB80);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ACC2C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ACD0C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ACD98);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ACEBC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ACF98);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD02C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD074);

void func_801AD1EC(void) {
}

void func_801AD1F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD1FC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD2E4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD3AC);

void func_801AD438(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD440);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD4AC);

static void func_801AD5F8(s32 arg0) {
    func_801AD864(arg0);
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD618);

void func_801AD688(void) {
    D_801DA3B8 += 4;
}

void func_801AD6A0(void) {
    D_801DA3B8 += 3;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD6B8);

void func_801AD6D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD6D8);

void func_801AD780(void) {
    D_801DA3B4->unk92 = D_801DA3B8[1];
    D_801DA3B4->unk9A = D_801DA3B8[2];
    D_801DA3B8 += 3;
}

void func_801AD7B0(void) {
}

void func_801AD7B8(void) {
}

void func_801AD7C0(void) {
}

void func_801AD7C8(void) {
}

void func_801AD7D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD7D8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD864);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD904);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AD988);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ADA5C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ADB14);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ADBC8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ADC9C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ADD7C);

void func_801ADE0C(void) {
    D_801DA3B8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ADE24);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ADF1C);

void func_801ADFD8(void) {
    s32 value = D_801DA3B8[1];

    D_801DA3B8 += 2;
    D_801DA3B4->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801ADFFC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AE140);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AE21C);

void func_801AE2E8(void) {
}

void func_801AE2F0(void) {
}

void func_801AE2F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AE300);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AE388);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AE4A4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AE814);

void func_801AE948(void) {
}

void func_801AE950(void) {
    D_801DA3B4->unkBC = NULL;
    D_801DA3B4->unkCC &= 0x2FFFFFF;
    D_801DA3B4->unkD8 = func_801A16FC(D_801DA3B8[1]);
    func_801A1188(1);
    D_801DA3B8 += 2;
}

void func_801AE9CC(void) {
    func_801AE950();
    D_801DA3B4->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AE9F8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AEA40);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AEAD8);

void func_801AEB60(void) {
    D_801DA3B4->unkBC = D_801DA3B8 + 1;
    D_801DA3B8 += 4;
}

void func_801AEB84(void) {
}

void func_801AEB8C(void) {
}

void func_801AEB94(void) {
}

void func_801AEB9C(void) {
    D_801DA3B4_Struct *temp;

    D_801DA3B4->unkB8 = D_801DA3B8[1];
    func_801A1188(2);
    temp = D_801DA3B4;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801DA3B8 += 2;
}

void func_801AEC04(void) {
    func_801AEB9C();
    D_801DA3B4->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AEC30);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AECA8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AED70);

void func_801AEE3C(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AEE44);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AEE84);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AEEEC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AEF54);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AEF6C);

void func_801AF198(void) {
    D_801DA3B0->unk0 = 1;
    func_801AEF6C();
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF1C4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF2D4);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF338);

void func_801AF3AC(void) {
    s32 *unk8 = &D_801DA3B0->unk8; // a D_801DA3B0_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801DA3B0->unk0 = 0;
    D_801DA3A8->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF3CC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF4D8);

void func_801AF6D0(void) {
    D_801DA39C->unk3E = (D_801DA39C->unk4A >> 9) << 7;
    D_801DA3B8++;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF6FC);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF7F8);

void func_801AF85C(void) {
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF864);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF8BC);

void func_801AF914(void) {
    D_801DA3B8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF92C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF984);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AF9F8);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AFA48);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AFA8C);

INCLUDE_ASM("asm/ovl/effect_229/nonmatchings/effect_229", func_801AFC7C);
