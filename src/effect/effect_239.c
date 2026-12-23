/**
 * @file effect_239.c
 * @brief Ochu Dance
 */
#include "common.h"
#include "effect/effect_239.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801DF62C_FLAG_80 0x80

#define D_801DF62C_VALUE_FF 0xFF

void func_801AE098(void);

void func_801ADE4C(void);

void func_801ABE00(void);

void func_801AE468(void);

s32 func_801ACE8C(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801E0468;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A008C);

static void func_801A00DC(void) {
    D_801DF588->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF2C8;
    s32 i;


    for (i = 0; i < D_801AF2C8_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801DF62C;

search:
    val = list[i];
    if (val == D_801DF62C_VALUE_FF) {
        return;
    }
    if ((val & ~D_801DF62C_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801DF62C_VALUE_FF) {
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
    list = D_801DF62C;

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

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801DF588->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801DF588->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801DF590_Struct *p = D_801DF590;
    RECT *rect = D_801E01EC;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801DF588->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801DF588->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A321C);

void func_801A3410(void) {
    D_801DF59C_Struct *temp = D_801DF59C;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801DF59C_Struct *temp = D_801DF59C;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A387C);

void func_801A3978(void) {
    D_801DF59C_Struct *temp = D_801DF59C;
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

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A39B8);

void func_801A3B18(void) {
}

void func_801A3B20(void) {
}

void func_801A3B28(void) {
}

void func_801A3B30(void) {
}

void func_801A3B38(void) {
}

void func_801A3B40(void) {
}

void func_801A3B48(void) {
}

void func_801A3B50(void) {
}

void func_801A3B58(void) {
}

void func_801A3B60(void) {
}

void func_801A3B68(void) {
}

void func_801A3B70(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3B78);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3C50);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3CE0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3DC4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3E10);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3E60);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3EB8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3F60);

void func_801A3F9C(void) {
}

void func_801A3FA4(void) {
}

void func_801A3FAC(void) {
}

void func_801A3FB4(void) {
    D_801DF5A0 += 4;
}

void func_801A3FCC(void) {
}

void func_801A3FD4(void) {
}

void func_801A3FDC(void) {
}

void func_801A3FE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A3FEC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A4898);

void func_801A4D38(void) {
}

void func_801A4D40(void) {
}

void func_801A4D48(void) {
}

void func_801A4D50(void) {
}

void func_801A4D58(void) {
}

void func_801A4D60(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A4D68);

void func_801A4DCC(void) {
}

void func_801A4DD4(void) {
}

void func_801A4DDC(void) {
}

void func_801A4DE4(void) {
}

void func_801A4DEC(void) {
}

void func_801A4DF4(void) {
}

void func_801A4DFC(void) {
}

void func_801A4E04(void) {
}

void func_801A4E0C(void) {
}

void func_801A4E14(void) {
}

void func_801A4E1C(void) {
}

void func_801A4E24(void) {
}

void func_801A4E2C(void) {
}

void func_801A4E34(void) {
}

void func_801A4E3C(void) {
}

void func_801A4E44(void) {
}

void func_801A4E4C(void) {
}

void func_801A4E54(void) {
}

void func_801A4E5C(void) {
}

void func_801A4E64(void) {
}

void func_801A4E6C(void) {
}

void func_801A4E74(void) {
}

void func_801A4E7C(void) {
}

void func_801A4E84(void) {
}

void func_801A4E8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A4E94);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A4ED8);

void func_801A50E0(void) {
}

void func_801A50E8(void) {
}

void func_801A50F0(void) {
}

void func_801A50F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A5100);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A5148);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A5190);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A5218);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A52FC);

void func_801A5384(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A538C);

void func_801A5C48(void) {
}

void func_801A5C50(void) {
}

void func_801A5C58(void) {
}

void func_801A5C60(void) {
}

void func_801A5C68(void) {
}

void func_801A5C70(void) {
}

void func_801A5C78(void) {
}

void func_801A5C80(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A5C88);

void func_801A5E5C(void) {
}

void func_801A5E64(void) {
}

void func_801A5E6C(void) {
}

void func_801A5E74(void) {
}

void func_801A5E7C(void) {
}

void func_801A5E84(void) {
}

void func_801A5E8C(void) {
}

void func_801A5E94(void) {
}

void func_801A5E9C(void) {
}

void func_801A5EA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A5EAC);

void func_801A60D8(void) {
}

void func_801A60E0(void) {
}

void func_801A60E8(void) {
}

void func_801A60F0(void) {
}

void func_801A60F8(void) {
}

void func_801A6100(void) {
}

void func_801A6108(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A6110);

void func_801A61D0(void) {
}

void func_801A61D8(void) {
}

void func_801A61E0(void) {
}

void func_801A61E8(void) {
}

void func_801A61F0(void) {
}

void func_801A61F8(void) {
}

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

void func_801A6238(void) {
}

void func_801A6240(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A6248);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A6284);

void func_801A632C(void) {
}

void func_801A6334(void) {
}

void func_801A633C(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A6344);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A6400);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A64B4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A656C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A6748);

void func_801A6AAC(void) {
}

void func_801A6AB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A6ABC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A6B68);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A6D20);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A71CC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A721C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A72E0);

void func_801A7494(void) {
    D_801DF580_Struct_Unk44 *unk44;

    unk44 = D_801DF580->unk44;
    unk44->unk0 = 0;
    D_801DF5A0 = NULL;
    D_801DF584->unk3E = D_801DF580->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A74CC(void) {
    D_801DF584->unk3E = (D_801DF584->unk4A >> 8) << 7;
    D_801DF5A0++;
}

void func_801A74F8(void) {

    D_801DF5A0 = (s16 *)((u8 *)D_801DF5A0 + D_801DF5A0[1]);
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7518);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A757C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7640);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7778);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A77F4);

void func_801A789C(void) {
    D_801DF580->unk44->unk37 = 2;
    D_801DF5A0++;
}

void func_801A78CC(void) {
    D_801DF580->unk44->unk37 = 3;
    D_801DF59C->unkB6 = D_801DF5A0[1];
    D_801DF5A0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7904);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A79A4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A79F8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7A4C);

void func_801A7AC4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DF5A0[1] < value) {
        D_801DF5A0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801DF5A0[2];
        D_801DF5A0 = (s16 *)((u8 *)D_801DF5A0 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7B20);

void func_801A7BB4(void) {
    D_801DF580->unk44->unk34 = 0x7F80;
    D_801DF5A0++;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7BDC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7CAC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7D2C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7DEC);

void func_801A7E80(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A7E88);

void func_801A8040(void) {
    D_801DF5A0++;
}

void func_801A8058(void) {

    D_801DF5A0 = (s16 *)((u8 *)D_801DF5A0 + D_801DF5A0[1]);
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8078);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A80E0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A813C);

void func_801A817C(void) {
    D_801DF5A0 += 2;
}

void func_801A8194(void) {
    D_801DF5A0 += 2;
}

void func_801A81AC(void) {
    s32 value = D_801DF5A0[2];

    ((D_801DF590_Struct *)((u8 *)D_801DF590 + D_801DF5A0[1]))->unk14 = value;
    D_801DF5A0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A81E0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8240);

void func_801A82A0(void) {
    D_801DF59C->unk12 = D_801DF5A0[1];
    D_801DF5A0 += 2;
}

void func_801A82C4(void) {
    D_801DF59C->unk12 = D_801DF5A0[1] + D_801DF59C->unk1B;
    D_801DF5A0 += 2;
}

void func_801A82F0(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DF5A0[1] < value) {
        D_801DF5A0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801DF5A0[2];
        D_801DF5A0 = (s16 *)((u8 *)D_801DF5A0 + value);
    }
}

void func_801A834C(void) {
}

void func_801A8354(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A835C);

void func_801A8404(void) {
    D_801DF5A0++;
}

void func_801A841C(void) {
    D_801DF598->unk6 = D_801DF5A0[1];
    D_801DF5A0 += 2;
}

void func_801A844C(void) {
    D_801DF59C->unk48 = D_801DF5A0[1];
    D_801DF5A0 += 2;
}

void func_801A8470(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8478);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A84E0);

void func_801A8540(void) {
}

void func_801A8548(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8550);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8690);

void func_801A8784(void) {
    s16 *p = D_801DF5A0;
    s32 value = p[1];

    p += 2;
    D_801DF5A0 = p;
    value <<= 16;
    D_801DF588->unk74 = D_801DF588->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A87B4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A88B4);

void func_801A8958(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8960);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A89DC);

void func_801A8B90(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8B98);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8DFC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8E44);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8EAC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A8EE8);

void func_801A90B0(void) {
    D_801E0468 = 0;
}

void func_801A90BC(void) {
    // The script holds a single byte at this position.
    D_801DF588->unkA2 = ((u8 *)D_801DF5A0)[2];
    D_801DF5A0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A90EC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A915C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A91BC);

void func_801A9234(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801DF5A0++;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9258);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9318);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A93B4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A942C);

void func_801A948C(void) {
    D_801DF5A0 += 2;
}

void func_801A94A4(void) {
    D_801DF5A0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A94BC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9548);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A95BC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A96CC);

void func_801A9748(void) {
}

void func_801A9750(void) {
}

void func_801A9758(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9760);

static void func_801A9870(void) {
    s32 value = D_801DF59C->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801DF5A0[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801DF584->unk4A >> 12) {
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
        D_801DF59C->unk4A = value;
        break;
    default:
        value |= mask;
        D_801DF59C->unk4A = value;
        break;
    jump:
        value = D_801DF5A0[2];
        D_801DF5A0 = (s16 *)((u8 *)D_801DF5A0 + value);
        return;
    skip:
        D_801DF5A0 += 3;
        return;
    set_unk3E:
        D_801DF584->unk3E = D_801DF59C->unkC8;
        return;
    }
    D_801DF5A0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A998C);

void func_801A9A38(void) {
    D_801DF5A0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9A50);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9AA4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9AF8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9B80);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9BEC);

void func_801A9C4C(void) {
}

void func_801A9C54(void) {
    D_801DF5A0++;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9C6C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9CE0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801A9D60);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA1B4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA2AC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA32C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA3CC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA41C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA52C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA63C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA6F8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA7A0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA848);

void func_801AA8DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA8E4);

void func_801AA95C(void) {
}

void func_801AA964(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA96C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AA9B4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AAAAC);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AABA8);

void func_801AAC8C(void) {
}

void func_801AAC94(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AAC9C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AAE70);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB08C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB0D4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB224);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB348);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB428);

void func_801AB4DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB4E4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB69C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB718);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB7C0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB874);

void func_801AB8D0(void) {
    s32 value = D_801DF5A0[1];

    D_801DF5A0++;
    D_801DF59C->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AB8F4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ABB04);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ABB44);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ABBF4);

void func_801ABC3C(void) {
}

void func_801ABC44(void) {
    s32 index = D_801DF580->unkF0;

    D_801DF59C->unkC[index] = 0;
    D_801DF59C->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ABC70);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ABCF0);

void func_801ABDF8(void) {
}

void func_801ABE00(void) {
    func_801A17B8(D_801DF5A0[1]);
    D_801DF59C->unk1E = 1;
    D_801DF5A0 += 2;
}

void func_801ABE54(void) {
    func_801ABE00();
    D_801DF59C->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ABE80);

void func_801ABEC8(void) {
    func_801ABE00();
    D_801DF59C->unk1E = D_801DF584->unk4A >> 12;
}

void func_801ABF00(void) {
    func_801ABE00();
    D_801DF59C->unk1E = 9;
}

void func_801ABF2C(void) {
    func_801ABE00();
    D_801DF59C->unk1C = 5;
}

void func_801ABF58(void) {
    func_801ABE00();
    D_801DF59C->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ABF84);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ABFC4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC024);

void func_801AC068(void) {
    D_801DF59C->unkCA |= D_801DF59C_STRUCT_UNKCA_FLAG_8000;
    D_801DF5A0++;
}

void func_801AC090(void) {
    D_801DF59C->unkCA &= ~D_801DF59C_STRUCT_UNKCA_FLAG_8000;
    D_801DF5A0++;
}

void func_801AC0B8(void) {
    func_801A10EC(D_801DF584->unk42);
    D_801DF5A0++;
}

void func_801AC0F4(void) {
    func_801A10EC(D_801DF584->unk42);
    D_801DF5A0++;
}

void func_801AC130(void) {
    func_801A114C(D_801DF584->unk42);
    D_801DF5A0++;
}

void func_801AC16C(void) {
    D_801DF59C->unkCA = D_801DF5A0[1];
    D_801DF5A0 += 2;
}

void func_801AC190(void) {
}

void func_801AC198(void) {
}

void func_801AC1A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC1A8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC254);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC334);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC3C0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC4E4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC5C0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC654);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC69C);

void func_801AC814(void) {
}

void func_801AC81C(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC824);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC90C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AC9D4);

void func_801ACA60(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ACA68);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ACAD4);

static void func_801ACC20(s32 arg0) {
    func_801ACE8C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ACC40);

void func_801ACCB0(void) {
    D_801DF5A0 += 4;
}

void func_801ACCC8(void) {
    D_801DF5A0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ACCE0);

void func_801ACCF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ACD00);

void func_801ACDA8(void) {
    D_801DF59C->unk92 = D_801DF5A0[1];
    D_801DF59C->unk9A = D_801DF5A0[2];
    D_801DF5A0 += 3;
}

void func_801ACDD8(void) {
}

void func_801ACDE0(void) {
}

void func_801ACDE8(void) {
}

void func_801ACDF0(void) {
}

void func_801ACDF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ACE00);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ACE8C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ACF2C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ACFB0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD084);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD13C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD1F0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD2C4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD3A4);

void func_801AD434(void) {
    D_801DF5A0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD44C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD544);

void func_801AD600(void) {
    s32 value = D_801DF5A0[1];

    D_801DF5A0 += 2;
    D_801DF59C->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD624);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD768);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD844);

void func_801AD910(void) {
}

void func_801AD918(void) {
}

void func_801AD920(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD928);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AD9B0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ADACC);

void func_801ADE3C(void) {
}

void func_801ADE44(void) {
}

void func_801ADE4C(void) {
    D_801DF59C->unkBC = NULL;
    D_801DF59C->unkCC &= 0x2FFFFFF;
    D_801DF59C->unkD8 = func_801A16FC(D_801DF5A0[1]);
    func_801A1188(1);
    D_801DF5A0 += 2;
}

void func_801ADEC8(void) {
    func_801ADE4C();
    D_801DF59C->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ADEF4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ADF3C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801ADFD4);

void func_801AE05C(void) {
    D_801DF59C->unkBC = D_801DF5A0 + 1;
    D_801DF5A0 += 4;
}

void func_801AE080(void) {
}

void func_801AE088(void) {
}

void func_801AE090(void) {
}

void func_801AE098(void) {
    D_801DF59C_Struct *temp;

    D_801DF59C->unkB8 = D_801DF5A0[1];
    func_801A1188(2);
    temp = D_801DF59C;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801DF5A0 += 2;
}

void func_801AE100(void) {
    func_801AE098();
    D_801DF59C->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE12C);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE1A4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE26C);

void func_801AE338(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE340);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE380);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE3E8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE450);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE468);

void func_801AE694(void) {
    D_801DF598->unk0 = 1;
    func_801AE468();
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE6C0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE7D0);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE834);

void func_801AE8A8(void) {
    s32 *unk8 = &D_801DF598->unk8; // a D_801DF598_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801DF598->unk0 = 0;
    D_801DF590->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE8C8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AE9D4);

void func_801AEBCC(void) {
    D_801DF584->unk3E = (D_801DF584->unk4A >> 9) << 7;
    D_801DF5A0++;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AEBF8);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AECF4);

void func_801AED58(void) {
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AED60);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AEDB8);

void func_801AEE10(void) {
    D_801DF5A0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AEE28);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AEE80);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AEEF4);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AEF44);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AEF88);

INCLUDE_ASM("asm/ovl/effect_239/nonmatchings/effect_239", func_801AF178);
