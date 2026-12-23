/**
 * @file effect_203.c
 * @brief Cerberus Summon (Counter Rockets)
 */
#include "common.h"
#include "effect/effect_203.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801916FC(s16 arg0);

void func_80191188(u8 arg0);

void func_801917B8(s16 arg0);

#define D_801C3C80_FLAG_80 0x80

#define D_801C3C80_VALUE_FF 0xFF

void func_801A03D8(void);

void func_801A018C(void);

void func_8019E0F0(void);

void func_801A07A8(void);

s32 func_8019F1CC(s32 arg0);

s32 func_80191674(s32 arg0);

void func_8019114C(s32 arg0);

void func_80191938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_80190214(void);

extern u8 D_801C4ABC;

void func_801910EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190000);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019008C);

static void func_801900DC(void) {
    D_801C3BDC->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190120);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190184);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190214);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190234);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190500);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190600);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190608);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190850);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190868);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801908D8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019098C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801909DC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190A20);

void func_80190A64(void) {
}

void func_80190A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190A74);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190AD8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190B44);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190BAC);

s32 func_80190E50(void) {
    return func_80190214();
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190E70);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190EF4);

static void func_80190F3C(void) {
    s32 *ptr = D_801A177C;
    s32 i;


    for (i = 0; i < D_801A177C_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_80190F60(void) {
}

void func_80190F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190F70);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80190FB4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191030);

void func_801910EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C3C80;

search:
    val = list[i];
    if (val == D_801C3C80_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C3C80_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C3C80_VALUE_FF) {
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
    list = D_801C3C80;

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

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191188);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801911DC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191324);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801913B4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191440);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801915C0);

static s32 func_80191604(s32 arg0) {
    s32 ret;

    ret = D_801C3BDC->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C3BDC->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191638);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191674);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801916CC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801916FC);

void func_80191748(void) {
}

void func_80191750(void) {
}

void func_80191758(void) {
}

void func_80191760(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191768);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801917B8);

RECT *func_801918C4(void) {
    D_801C3BE4_Struct *p = D_801C3BE4;
    RECT *rect = D_801C4840;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801918F0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191938);

void func_801919C4(s32 arg0, s32 arg1) {
    func_80191938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801919E4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191AA8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191B14);

static s32 func_80191B8C(s32 arg0) {
    return ((D_801C3BDC->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C3BDC->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191BC4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191C64);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191DC4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80191EE4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192040);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801920C4);

void func_8019218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192194);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801921F8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801922E8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019247C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192628);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801926E8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192818);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192894);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192910);

void func_80192994(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019299C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192A48);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192BB4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192CE8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192E54);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192F20);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80192FF4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801930A0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193184);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019321C);

void func_80193410(void) {
    D_801C3BF0_Struct *temp = D_801C3BF0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_80193438(void) {
    D_801C3BF0_Struct *temp = D_801C3BF0;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193460);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801934C4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193540);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193688);

void func_80193758(void) {
}

void func_80193760(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193768);

void func_80193874(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019387C);

void func_80193978(void) {
    D_801C3BF0_Struct *temp = D_801C3BF0;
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

void func_801939B8(void) {
}

void func_801939C0(void) {
}

void func_801939C8(void) {
}

void func_801939D0(void) {
}

void func_801939D8(void) {
}

void func_801939E0(void) {
}

void func_801939E8(void) {
}

void func_801939F0(void) {
}

void func_801939F8(void) {
}

void func_80193A00(void) {
}

void func_80193A08(void) {
}

void func_80193A10(void) {
}

void func_80193A18(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193A20);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193AF8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193B88);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193C6C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193CB8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193D08);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193D60);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193E08);

void func_80193E44(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193E4C);

void func_80193ED4(void) {
}

void func_80193EDC(void) {
    D_801C3BF4 += 4;
}

void func_80193EF4(void) {
}

void func_80193EFC(void) {
}

void func_80193F04(void) {
}

void func_80193F0C(void) {
}

void func_80193F14(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80193F1C);

void func_801943BC(void) {
}

void func_801943C4(void) {
}

void func_801943CC(void) {
}

void func_801943D4(void) {
}

void func_801943DC(void) {
}

void func_801943E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801943EC);

void func_80194450(void) {
}

void func_80194458(void) {
}

void func_80194460(void) {
}

void func_80194468(void) {
}

void func_80194470(void) {
}

void func_80194478(void) {
}

void func_80194480(void) {
}

void func_80194488(void) {
}

void func_80194490(void) {
}

void func_80194498(void) {
}

void func_801944A0(void) {
}

void func_801944A8(void) {
}

void func_801944B0(void) {
}

void func_801944B8(void) {
}

void func_801944C0(void) {
}

void func_801944C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801944D0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80195360);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801953C4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80195504);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80195594);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80195628);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801957E4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80195A8C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80195BF4);

void func_80195DE4(void) {
}

void func_80195DEC(void) {
}

void func_80195DF4(void) {
}

void func_80195DFC(void) {
}

void func_80195E04(void) {
}

void func_80195E0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80195E14);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80195E58);

void func_80196060(void) {
}

void func_80196068(void) {
}

void func_80196070(void) {
}

void func_80196078(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80196080);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801960C8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80196110);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80196198);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019627C);

void func_80196304(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019630C);

void func_80196BC8(void) {
}

void func_80196BD0(void) {
}

void func_80196BD8(void) {
}

void func_80196BE0(void) {
}

void func_80196BE8(void) {
}

void func_80196BF0(void) {
}

void func_80196BF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80196C00);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80196DC4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80196F98);

void func_8019718C(void) {
}

void func_80197194(void) {
}

void func_8019719C(void) {
}

void func_801971A4(void) {
}

void func_801971AC(void) {
}

void func_801971B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801971BC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80197354);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80197534);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80197718);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80197944);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80197AB8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80197C3C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80197DC8);

void func_80197F64(void) {
}

void func_80197F6C(void) {
}

void func_80197F74(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80197F7C);

void func_8019803C(void) {
}

void func_80198044(void) {
}

void func_8019804C(void) {
}

void func_80198054(void) {
}

void func_8019805C(void) {
}

void func_80198064(void) {
}

void func_8019806C(void) {
}

void func_80198074(void) {
}

void func_8019807C(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80198084);

void func_80198510(void) {
}

void func_80198518(void) {
}

void func_80198520(void) {
}

void func_80198528(void) {
}

void func_80198530(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80198538);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80198574);

void func_8019861C(void) {
}

void func_80198624(void) {
}

void func_8019862C(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80198634);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801986F0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801987A4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019885C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80198A38);

void func_80198D9C(void) {
}

void func_80198DA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80198DAC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80198E58);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199010);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801994BC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019950C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801995D0);

void func_80199784(void) {
    D_801C3BD4_Struct_Unk44 *unk44;

    unk44 = D_801C3BD4->unk44;
    unk44->unk0 = 0;
    D_801C3BF4 = NULL;
    D_801C3BD8->unk3E = D_801C3BD4->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801997BC(void) {
    D_801C3BD8->unk3E = (D_801C3BD8->unk4A >> 8) << 7;
    D_801C3BF4++;
}

void func_801997E8(void) {

    D_801C3BF4 = (s16 *)((u8 *)D_801C3BF4 + D_801C3BF4[1]);
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199808);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019986C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199930);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199A68);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199AE4);

void func_80199B8C(void) {
    D_801C3BD4->unk44->unk37 = 2;
    D_801C3BF4++;
}

void func_80199BBC(void) {
    D_801C3BD4->unk44->unk37 = 3;
    D_801C3BF0->unkB6 = D_801C3BF4[1];
    D_801C3BF4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199BF4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199C94);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199CE8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199D3C);

void func_80199DB4(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C3BF4[1] < value) {
        D_801C3BF4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C3BF4[2];
        D_801C3BF4 = (s16 *)((u8 *)D_801C3BF4 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199E10);

void func_80199EA4(void) {
    D_801C3BD4->unk44->unk34 = 0x7F80;
    D_801C3BF4++;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199ECC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_80199F9C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A01C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A0DC);

void func_8019A170(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A178);

void func_8019A330(void) {
    D_801C3BF4++;
}

void func_8019A348(void) {

    D_801C3BF4 = (s16 *)((u8 *)D_801C3BF4 + D_801C3BF4[1]);
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A368);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A3D0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A42C);

void func_8019A46C(void) {
    D_801C3BF4 += 2;
}

void func_8019A484(void) {
    D_801C3BF4 += 2;
}

void func_8019A49C(void) {
    s32 value = D_801C3BF4[2];

    ((D_801C3BE4_Struct *)((u8 *)D_801C3BE4 + D_801C3BF4[1]))->unk14 = value;
    D_801C3BF4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A4D0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A530);

void func_8019A590(void) {
    D_801C3BF0->unk12 = D_801C3BF4[1];
    D_801C3BF4 += 2;
}

void func_8019A5B4(void) {
    D_801C3BF0->unk12 = D_801C3BF4[1] + D_801C3BF0->unk1B;
    D_801C3BF4 += 2;
}

void func_8019A5E0(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C3BF4[1] < value) {
        D_801C3BF4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C3BF4[2];
        D_801C3BF4 = (s16 *)((u8 *)D_801C3BF4 + value);
    }
}

void func_8019A63C(void) {
}

void func_8019A644(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A64C);

void func_8019A6F4(void) {
    D_801C3BF4++;
}

void func_8019A70C(void) {
    D_801C3BEC->unk6 = D_801C3BF4[1];
    D_801C3BF4 += 2;
}

void func_8019A73C(void) {
    D_801C3BF0->unk48 = D_801C3BF4[1];
    D_801C3BF4 += 2;
}

void func_8019A760(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A768);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A7D0);

void func_8019A830(void) {
}

void func_8019A838(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A840);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019A980);

void func_8019AA74(void) {
    s16 *p = D_801C3BF4;
    s32 value = p[1];

    p += 2;
    D_801C3BF4 = p;
    value <<= 16;
    D_801C3BDC->unk74 = D_801C3BDC->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019AAA4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019ABA4);

void func_8019AC48(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019AC50);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019ACCC);

void func_8019AE80(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019AE88);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B0EC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B134);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B19C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B1D8);

void func_8019B3A0(void) {
    D_801C4ABC = 0;
}

void func_8019B3AC(void) {
    // The script holds a single byte at this position.
    D_801C3BDC->unkA2 = ((u8 *)D_801C3BF4)[2];
    D_801C3BF4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B3DC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B44C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B4AC);

void func_8019B524(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C3BF4++;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B548);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B608);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B6A4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B71C);

void func_8019B77C(void) {
    D_801C3BF4 += 2;
}

void func_8019B794(void) {
    D_801C3BF4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B7AC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B838);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B8AC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019B9BC);

void func_8019BA38(void) {
}

void func_8019BA40(void) {
}

void func_8019BA48(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019BA50);

static void func_8019BB60(void) {
    s32 value = D_801C3BF0->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C3BF4[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C3BD8->unk4A >> 12) {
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
        D_801C3BF0->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C3BF0->unk4A = value;
        break;
    jump:
        value = D_801C3BF4[2];
        D_801C3BF4 = (s16 *)((u8 *)D_801C3BF4 + value);
        return;
    skip:
        D_801C3BF4 += 3;
        return;
    set_unk3E:
        D_801C3BD8->unk3E = D_801C3BF0->unkC8;
        return;
    }
    D_801C3BF4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019BC7C);

void func_8019BD28(void) {
    D_801C3BF4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019BD40);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019BD94);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019BDE8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019BE70);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019BEDC);

void func_8019BF3C(void) {
}

void func_8019BF44(void) {
    D_801C3BF4++;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019BF5C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019BFD0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019C050);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019C4A4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019C59C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019C61C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019C6BC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019C70C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019C81C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019C92C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019C9E8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019CA90);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019CB38);

void func_8019CBCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019CBD4);

void func_8019CC4C(void) {
}

void func_8019CC54(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019CC5C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019CCA4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019CD9C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019CE98);

void func_8019CF7C(void) {
}

void func_8019CF84(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019CF8C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019D160);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019D37C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019D3C4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019D514);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019D638);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019D718);

void func_8019D7CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019D7D4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019D98C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019DA08);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019DAB0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019DB64);

void func_8019DBC0(void) {
    s32 value = D_801C3BF4[1];

    D_801C3BF4++;
    D_801C3BF0->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019DBE4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019DDF4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019DE34);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019DEE4);

void func_8019DF2C(void) {
}

void func_8019DF34(void) {
    s32 index = D_801C3BD4->unkF0;

    D_801C3BF0->unkC[index] = 0;
    D_801C3BF0->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019DF60);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019DFE0);

void func_8019E0E8(void) {
}

void func_8019E0F0(void) {
    func_801917B8(D_801C3BF4[1]);
    D_801C3BF0->unk1E = 1;
    D_801C3BF4 += 2;
}

void func_8019E144(void) {
    func_8019E0F0();
    D_801C3BF0->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E170);

void func_8019E1B8(void) {
    func_8019E0F0();
    D_801C3BF0->unk1E = D_801C3BD8->unk4A >> 12;
}

void func_8019E1F0(void) {
    func_8019E0F0();
    D_801C3BF0->unk1E = 9;
}

void func_8019E21C(void) {
    func_8019E0F0();
    D_801C3BF0->unk1C = 5;
}

void func_8019E248(void) {
    func_8019E0F0();
    D_801C3BF0->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E274);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E2B4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E314);

void func_8019E358(void) {
    D_801C3BF0->unkCA |= D_801C3BF0_STRUCT_UNKCA_FLAG_8000;
    D_801C3BF4++;
}

void func_8019E380(void) {
    D_801C3BF0->unkCA &= ~D_801C3BF0_STRUCT_UNKCA_FLAG_8000;
    D_801C3BF4++;
}

void func_8019E3A8(void) {
    func_801910EC(D_801C3BD8->unk42);
    D_801C3BF4++;
}

void func_8019E3E4(void) {
    func_801910EC(D_801C3BD8->unk42);
    D_801C3BF4++;
}

void func_8019E420(void) {
    func_8019114C(D_801C3BD8->unk42);
    D_801C3BF4++;
}

void func_8019E45C(void) {
    D_801C3BF0->unkCA = D_801C3BF4[1];
    D_801C3BF4 += 2;
}

void func_8019E480(void) {
}

void func_8019E488(void) {
}

void func_8019E490(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E498);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E544);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E624);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E6B0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E7D4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E8B0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E944);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019E98C);

void func_8019EB04(void) {
}

void func_8019EB0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019EB14);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019EBFC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019ECC4);

void func_8019ED50(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019ED58);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019EDC4);

static void func_8019EF10(s32 arg0) {
    func_8019F1CC(arg0);
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019EF30);

void func_8019EFA0(void) {
    D_801C3BF4 += 4;
}

void func_8019EFB8(void) {
    D_801C3BF4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019EFD0);

void func_8019EFE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019EFF0);

void func_8019F098(void) {
    D_801C3BF0->unk92 = D_801C3BF4[1];
    D_801C3BF0->unk9A = D_801C3BF4[2];
    D_801C3BF4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F0C8);

void func_8019F120(void) {
}

void func_8019F128(void) {
}

void func_8019F130(void) {
}

void func_8019F138(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F140);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F1CC);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F26C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F2F0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F3C4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F47C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F530);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F604);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F6E4);

void func_8019F774(void) {
    D_801C3BF4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F78C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F884);

void func_8019F940(void) {
    s32 value = D_801C3BF4[1];

    D_801C3BF4 += 2;
    D_801C3BF0->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019F964);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019FAA8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019FB84);

void func_8019FC50(void) {
}

void func_8019FC58(void) {
}

void func_8019FC60(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019FC68);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019FCF0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_8019FE0C);

void func_801A017C(void) {
}

void func_801A0184(void) {
}

void func_801A018C(void) {
    D_801C3BF0->unkBC = NULL;
    D_801C3BF0->unkCC &= 0x2FFFFFF;
    D_801C3BF0->unkD8 = func_801916FC(D_801C3BF4[1]);
    func_80191188(1);
    D_801C3BF4 += 2;
}

void func_801A0208(void) {
    func_801A018C();
    D_801C3BF0->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A027C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0314);

void func_801A039C(void) {
    D_801C3BF0->unkBC = D_801C3BF4 + 1;
    D_801C3BF4 += 4;
}

void func_801A03C0(void) {
}

void func_801A03C8(void) {
}

void func_801A03D0(void) {
}

void func_801A03D8(void) {
    D_801C3BF0_Struct *temp;

    D_801C3BF0->unkB8 = D_801C3BF4[1];
    func_80191188(2);
    temp = D_801C3BF0;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C3BF4 += 2;
}

void func_801A0440(void) {
    func_801A03D8();
    D_801C3BF0->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A046C);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A04E4);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A05AC);

void func_801A0678(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0680);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A06C0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0728);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0790);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A07A8);

void func_801A09D4(void) {
    D_801C3BEC->unk0 = 1;
    func_801A07A8();
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0A00);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0B10);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0B74);

void func_801A0BE8(void) {
    s32 *unk8 = &D_801C3BEC->unk8; // a D_801C3BEC_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C3BEC->unk0 = 0;
    D_801C3BE4->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0C08);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0D14);

void func_801A0F0C(void) {
    D_801C3BD8->unk3E = (D_801C3BD8->unk4A >> 9) << 7;
    D_801C3BF4++;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A0F38);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A1034);

void func_801A1098(void) {
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A10A0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A10F8);

void func_801A1150(void) {
    D_801C3BF4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A1168);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A11C0);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A1234);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A1284);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A12C8);

INCLUDE_ASM("asm/ovl/effect_203/nonmatchings/effect_203", func_801A14B8);
