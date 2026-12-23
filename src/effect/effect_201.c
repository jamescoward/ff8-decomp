/**
 * @file effect_201.c
 * @brief Ifrit Summon (Hell Fire)
 */
#include "common.h"
#include "effect/effect_201.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801916FC(s16 arg0);

void func_80191188(u8 arg0);

void func_801917B8(s16 arg0);

#define D_801B1904_FLAG_80 0x80

#define D_801B1904_VALUE_FF 0xFF

void func_8019E34C(void);

void func_8019E100(void);

void func_8019C0B4(void);

void func_8019E9C0(void);

s32 func_8019D140(s32 arg0);

s32 func_80191674(s32 arg0);

void func_8019114C(s32 arg0);

void func_80191938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_80190214(void);

extern u8 D_801B2740;

void func_801910EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190000);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019008C);

static void func_801900DC(void) {
    D_801B1860->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190120);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190184);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190214);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190234);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190500);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190600);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190608);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190850);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190868);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801908D8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019098C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801909DC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190A20);

void func_80190A64(void) {
}

void func_80190A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190A74);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190AD8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190B44);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190BAC);

s32 func_80190E50(void) {
    return func_80190214();
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190E70);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190EF4);

static void func_80190F3C(void) {
    s32 *ptr = D_8019F9E0;
    s32 i;


    for (i = 0; i < D_8019F9E0_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_80190F60(void) {
}

void func_80190F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190F70);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80190FB4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191030);

void func_801910EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801B1904;

search:
    val = list[i];
    if (val == D_801B1904_VALUE_FF) {
        return;
    }
    if ((val & ~D_801B1904_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801B1904_VALUE_FF) {
        list[i] = next;
        return;
    }
    list[i] = next;
    i = j;
    j++;
    goto shift;
}

void func_8019114C(s32 arg0) {
    s32 i;
    u8 val;
    u8 *list;

    i = 0;
    list = D_801B1904;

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

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191188);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801911DC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191324);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801913B4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191440);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801915C0);

static s32 func_80191604(s32 arg0) {
    s32 ret;

    ret = D_801B1860->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801B1860->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191638);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191674);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801916CC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801916FC);

void func_80191748(void) {
}

void func_80191750(void) {
}

void func_80191758(void) {
}

void func_80191760(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191768);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801917B8);

RECT *func_801918C4(void) {
    D_801B1868_Struct *p = D_801B1868;
    RECT *rect = D_801B24C4;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801918F0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191938);

void func_801919C4(s32 arg0, s32 arg1) {
    func_80191938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801919E4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191AA8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191B14);

static s32 func_80191B8C(s32 arg0) {
    return ((D_801B1860->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801B1860->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191BC4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191C64);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191DC4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80191EE4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192040);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801920C4);

void func_8019218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192194);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801921F8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801922E8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019247C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192628);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801926E8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192818);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192894);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192910);

void func_80192994(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019299C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192A48);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192BB4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192CE8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192E54);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192F20);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80192FF4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801930A0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193184);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019321C);

void func_80193410(void) {
    D_801B1874_Struct *temp = D_801B1874;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_80193438(void) {
    D_801B1874_Struct *temp = D_801B1874;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193460);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801934C4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193540);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193688);

void func_80193758(void) {
}

void func_80193760(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193768);

void func_80193874(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019387C);

void func_80193978(void) {
    D_801B1874_Struct *temp = D_801B1874;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801939A0(void) {
}

void func_801939A8(void) {
}

void func_801939B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801939B8);

void func_80193B18(void) {
}

void func_80193B20(void) {
}

void func_80193B28(void) {
}

void func_80193B30(void) {
}

void func_80193B38(void) {
}

void func_80193B40(void) {
}

void func_80193B48(void) {
}

void func_80193B50(void) {
}

void func_80193B58(void) {
}

void func_80193B60(void) {
}

void func_80193B68(void) {
}

void func_80193B70(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193B78);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193C50);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193CE0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193DC4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193E10);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193E60);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193EB8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193F60);

void func_80193F9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80193FA4);

void func_8019402C(void) {
}

void func_80194034(void) {
    D_801B1878 += 4;
}

void func_8019404C(void) {
}

void func_80194054(void) {
}

void func_8019405C(void) {
}

void func_80194064(void) {
}

void func_8019406C(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80194074);

void func_80194514(void) {
}

void func_8019451C(void) {
}

void func_80194524(void) {
}

void func_8019452C(void) {
}

void func_80194534(void) {
}

void func_8019453C(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80194544);

void func_801945A8(void) {
}

void func_801945B0(void) {
}

void func_801945B8(void) {
}

void func_801945C0(void) {
}

void func_801945C8(void) {
}

void func_801945D0(void) {
}

void func_801945D8(void) {
}

void func_801945E0(void) {
}

void func_801945E8(void) {
}

void func_801945F0(void) {
}

void func_801945F8(void) {
}

void func_80194600(void) {
}

void func_80194608(void) {
}

void func_80194610(void) {
}

void func_80194618(void) {
}

void func_80194620(void) {
}

void func_80194628(void) {
}

void func_80194630(void) {
}

void func_80194638(void) {
}

void func_80194640(void) {
}

void func_80194648(void) {
}

void func_80194650(void) {
}

void func_80194658(void) {
}

void func_80194660(void) {
}

void func_80194668(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80194670);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801946B4);

void func_801948BC(void) {
}

void func_801948C4(void) {
}

void func_801948CC(void) {
}

void func_801948D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801948DC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80194924);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019496C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801949F4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80194AD8);

void func_80194B60(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80194B68);

void func_80195424(void) {
}

void func_8019542C(void) {
}

void func_80195434(void) {
}

void func_8019543C(void) {
}

void func_80195444(void) {
}

void func_8019544C(void) {
}

void func_80195454(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019545C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80195620);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801957F4);

void func_801959E8(void) {
}

void func_801959F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801959F8);

void func_80195C34(void) {
}

void func_80195C3C(void) {
}

void func_80195C44(void) {
}

void func_80195C4C(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80195C54);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80195E34);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80196018);

void func_80196244(void) {
}

void func_8019624C(void) {
}

void func_80196254(void) {
}

void func_8019625C(void) {
}

void func_80196264(void) {
}

void func_8019626C(void) {
}

void func_80196274(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019627C);

void func_8019633C(void) {
}

void func_80196344(void) {
}

void func_8019634C(void) {
}

void func_80196354(void) {
}

void func_8019635C(void) {
}

void func_80196364(void) {
}

void func_8019636C(void) {
}

void func_80196374(void) {
}

void func_8019637C(void) {
}

void func_80196384(void) {
}

void func_8019638C(void) {
}

void func_80196394(void) {
}

void func_8019639C(void) {
}

void func_801963A4(void) {
}

void func_801963AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801963B4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801963F0);

void func_80196498(void) {
}

void func_801964A0(void) {
}

void func_801964A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801964B0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019656C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80196620);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801966D8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801968B4);

void func_80196C18(void) {
}

void func_80196C20(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80196C28);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80196CD4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80196E8C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197338);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197388);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019744C);

void func_80197600(void) {
    D_801B1858_Struct_Unk44 *unk44;

    unk44 = D_801B1858->unk44;
    unk44->unk0 = 0;
    D_801B1878 = NULL;
    D_801B185C->unk3E = D_801B1858->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_80197638(void) {
    D_801B185C->unk3E = (D_801B185C->unk4A >> 8) << 7;
    D_801B1878++;
}

void func_80197664(void) {

    D_801B1878 = (s16 *)((u8 *)D_801B1878 + D_801B1878[1]);
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197684);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801976E8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801977AC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801978E4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197960);

void func_80197A08(void) {
    D_801B1858->unk44->unk37 = 2;
    D_801B1878++;
}

void func_80197A38(void) {
    D_801B1858->unk44->unk37 = 3;
    D_801B1874->unkB6 = D_801B1878[1];
    D_801B1878 += 2;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197A70);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197B10);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197B64);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197BB8);

void func_80197C30(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B1878[1] < value) {
        D_801B1878 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B1878[2];
        D_801B1878 = (s16 *)((u8 *)D_801B1878 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197C8C);

void func_80197D20(void) {
    D_801B1858->unk44->unk34 = 0x7F80;
    D_801B1878++;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197D48);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197E18);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197E98);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197F58);

void func_80197FEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80197FF4);

void func_801982EC(void) {
    D_801B1878++;
}

void func_80198304(void) {

    D_801B1878 = (s16 *)((u8 *)D_801B1878 + D_801B1878[1]);
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80198324);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019838C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801983E8);

void func_80198428(void) {
    D_801B1878 += 2;
}

void func_80198440(void) {
    D_801B1878 += 2;
}

void func_80198458(void) {
    s32 value = D_801B1878[2];

    ((D_801B1868_Struct *)((u8 *)D_801B1868 + D_801B1878[1]))->unk14 = value;
    D_801B1878 += 3;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019848C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801984EC);

void func_8019854C(void) {
    D_801B1874->unk12 = D_801B1878[1];
    D_801B1878 += 2;
}

void func_80198570(void) {
    D_801B1874->unk12 = D_801B1878[1] + D_801B1874->unk1B;
    D_801B1878 += 2;
}

void func_8019859C(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B1878[1] < value) {
        D_801B1878 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B1878[2];
        D_801B1878 = (s16 *)((u8 *)D_801B1878 + value);
    }
}

void func_801985F8(void) {
}

void func_80198600(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80198608);

void func_801986B0(void) {
    D_801B1878++;
}

void func_801986C8(void) {
    D_801B1870->unk6 = D_801B1878[1];
    D_801B1878 += 2;
}

void func_801986F8(void) {
    D_801B1874->unk48 = D_801B1878[1];
    D_801B1878 += 2;
}

void func_8019871C(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80198724);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019878C);

void func_801987EC(void) {
}

void func_801987F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801987FC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019893C);

void func_80198A30(void) {
    s16 *p = D_801B1878;
    s32 value = p[1];

    p += 2;
    D_801B1878 = p;
    value <<= 16;
    D_801B1860->unk74 = D_801B1860->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80198A60);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80198B60);

void func_80198C04(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80198C0C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80198C88);

void func_80198E3C(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80198E44);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801990A8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801990F0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199158);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199194);

void func_8019935C(void) {
    D_801B2740 = 0;
}

void func_80199368(void) {
    // The script holds a single byte at this position.
    D_801B1860->unkA2 = ((u8 *)D_801B1878)[2];
    D_801B1878 += 2;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199398);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199408);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199468);

void func_801994E0(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801B1878++;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199504);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801995C4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199660);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801996D8);

void func_80199738(void) {
    D_801B1878 += 2;
}

void func_80199750(void) {
    D_801B1878 += 3;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199768);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_801997F4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199868);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199978);

void func_801999F4(void) {
}

void func_801999FC(void) {
}

void func_80199A04(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199A0C);

static void func_80199B1C(void) {
    s32 value = D_801B1874->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801B1878[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801B185C->unk4A >> 12) {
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
        D_801B1874->unk4A = value;
        break;
    default:
        value |= mask;
        D_801B1874->unk4A = value;
        break;
    jump:
        value = D_801B1878[2];
        D_801B1878 = (s16 *)((u8 *)D_801B1878 + value);
        return;
    skip:
        D_801B1878 += 3;
        return;
    set_unk3E:
        D_801B185C->unk3E = D_801B1874->unkC8;
        return;
    }
    D_801B1878 += 2;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199C38);

void func_80199CE4(void) {
    D_801B1878 += 2;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199CFC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199D50);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199DA4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199E2C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199E98);

void func_80199EF8(void) {
}

void func_80199F00(void) {
    D_801B1878++;
}

void func_80199F18(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199F20);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_80199F94);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019A014);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019A468);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019A560);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019A5E0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019A680);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019A6D0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019A7E0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019A8F0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019A9AC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019AA54);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019AAFC);

void func_8019AB90(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019AB98);

void func_8019AC10(void) {
}

void func_8019AC18(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019AC20);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019AC68);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019AD60);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019AE5C);

void func_8019AF40(void) {
}

void func_8019AF48(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019AF50);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019B124);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019B340);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019B388);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019B4D8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019B5FC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019B6DC);

void func_8019B790(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019B798);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019B950);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019B9CC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019BA74);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019BB28);

void func_8019BB84(void) {
    s32 value = D_801B1878[1];

    D_801B1878++;
    D_801B1874->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019BBA8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019BDB8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019BDF8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019BEA8);

void func_8019BEF0(void) {
}

void func_8019BEF8(void) {
    s32 index = D_801B1858->unkF0;

    D_801B1874->unkC[index] = 0;
    D_801B1874->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019BF24);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019BFA4);

void func_8019C0AC(void) {
}

void func_8019C0B4(void) {
    func_801917B8(D_801B1878[1]);
    D_801B1874->unk1E = 1;
    D_801B1878 += 2;
}

void func_8019C108(void) {
    func_8019C0B4();
    D_801B1874->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C134);

void func_8019C17C(void) {
    func_8019C0B4();
    D_801B1874->unk1E = D_801B185C->unk4A >> 12;
}

void func_8019C1B4(void) {
    func_8019C0B4();
    D_801B1874->unk1E = 9;
}

void func_8019C1E0(void) {
    func_8019C0B4();
    D_801B1874->unk1C = 5;
}

void func_8019C20C(void) {
    func_8019C0B4();
    D_801B1874->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C238);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C278);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C2D8);

void func_8019C31C(void) {
    D_801B1874->unkCA |= D_801B1874_STRUCT_UNKCA_FLAG_8000;
    D_801B1878++;
}

void func_8019C344(void) {
    D_801B1874->unkCA &= ~D_801B1874_STRUCT_UNKCA_FLAG_8000;
    D_801B1878++;
}

void func_8019C36C(void) {
    func_801910EC(D_801B185C->unk42);
    D_801B1878++;
}

void func_8019C3A8(void) {
    func_801910EC(D_801B185C->unk42);
    D_801B1878++;
}

void func_8019C3E4(void) {
    func_8019114C(D_801B185C->unk42);
    D_801B1878++;
}

void func_8019C420(void) {
    D_801B1874->unkCA = D_801B1878[1];
    D_801B1878 += 2;
}

void func_8019C444(void) {
}

void func_8019C44C(void) {
}

void func_8019C454(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C45C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C508);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C5E8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C674);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C798);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C874);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C908);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019C950);

void func_8019CAC8(void) {
}

void func_8019CAD0(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019CAD8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019CBC0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019CC88);

void func_8019CD14(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019CD1C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019CD88);

static void func_8019CED4(s32 arg0) {
    func_8019D140(arg0);
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019CEF4);

void func_8019CF64(void) {
    D_801B1878 += 4;
}

void func_8019CF7C(void) {
    D_801B1878 += 3;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019CF94);

void func_8019CFAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019CFB4);

void func_8019D05C(void) {
    D_801B1874->unk92 = D_801B1878[1];
    D_801B1874->unk9A = D_801B1878[2];
    D_801B1878 += 3;
}

void func_8019D08C(void) {
}

void func_8019D094(void) {
}

void func_8019D09C(void) {
}

void func_8019D0A4(void) {
}

void func_8019D0AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D0B4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D140);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D1E0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D264);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D338);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D3F0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D4A4);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D578);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D658);

void func_8019D6E8(void) {
    D_801B1878 += 2;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D700);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D7F8);

void func_8019D8B4(void) {
    s32 value = D_801B1878[1];

    D_801B1878 += 2;
    D_801B1874->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019D8D8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019DA1C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019DAF8);

void func_8019DBC4(void) {
}

void func_8019DBCC(void) {
}

void func_8019DBD4(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019DBDC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019DC64);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019DD80);

void func_8019E0F0(void) {
}

void func_8019E0F8(void) {
}

void func_8019E100(void) {
    D_801B1874->unkBC = NULL;
    D_801B1874->unkCC &= 0x2FFFFFF;
    D_801B1874->unkD8 = func_801916FC(D_801B1878[1]);
    func_80191188(1);
    D_801B1878 += 2;
}

void func_8019E17C(void) {
    func_8019E100();
    D_801B1874->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E1A8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E1F0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E288);

void func_8019E310(void) {
    D_801B1874->unkBC = D_801B1878 + 1;
    D_801B1878 += 4;
}

void func_8019E334(void) {
}

void func_8019E33C(void) {
}

void func_8019E344(void) {
}

void func_8019E34C(void) {
    D_801B1874_Struct *temp;

    D_801B1874->unkB8 = D_801B1878[1];
    func_80191188(2);
    temp = D_801B1874;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801B1878 += 2;
}

void func_8019E3B4(void) {
    func_8019E34C();
    D_801B1874->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E3E0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E458);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E520);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E5EC);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E898);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E8D8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E940);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E9A8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019E9C0);

void func_8019EBEC(void) {
    D_801B1870->unk0 = 1;
    func_8019E9C0();
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019EC18);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019ED28);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019ED8C);

void func_8019EE00(void) {
    s32 *unk8 = &D_801B1870->unk8; // a D_801B1870_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801B1870->unk0 = 0;
    D_801B1868->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019EE20);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019EF2C);

void func_8019F124(void) {
    D_801B185C->unk3E = (D_801B185C->unk4A >> 9) << 7;
    D_801B1878++;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F150);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F24C);

void func_8019F2B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F2B8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F310);

void func_8019F368(void) {
    D_801B1878 += 2;
}

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F380);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F3D8);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F44C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F49C);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F4E0);

INCLUDE_ASM("asm/ovl/effect_201/nonmatchings/effect_201", func_8019F6D0);
