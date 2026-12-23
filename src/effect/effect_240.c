/**
 * @file effect_240.c
 * @brief Earthquake
 */
#include "common.h"
#include "effect/effect_240.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801D7510_FLAG_80 0x80

#define D_801D7510_VALUE_FF 0xFF

void func_801AF284(void);

void func_801AF038(void);

void func_801ACFEC(void);

void func_801AF654(void);

s32 func_801AE078(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801D834C;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A008C);

static void func_801A00DC(void) {
    D_801D746C->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B0468;
    s32 i;


    for (i = 0; i < D_801B0468_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801D7510;

search:
    val = list[i];
    if (val == D_801D7510_VALUE_FF) {
        return;
    }
    if ((val & ~D_801D7510_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801D7510_VALUE_FF) {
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
    list = D_801D7510;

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

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801D746C->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801D746C->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801D7474_Struct *p = D_801D7474;
    RECT *rect = D_801D80D0;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801D746C->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801D746C->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A321C);

void func_801A3410(void) {
    D_801D7480_Struct *temp = D_801D7480;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801D7480_Struct *temp = D_801D7480;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A387C);

void func_801A3978(void) {
    D_801D7480_Struct *temp = D_801D7480;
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

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A39E8);

void func_801A3CD4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A3D50);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A3DD8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A410C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A42C4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A438C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A4708);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A47E0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A4870);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A4954);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A49A0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A49F0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A4A48);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A4AF0);

void func_801A4B2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A4B34);

void func_801A4BBC(void) {
}

void func_801A4BC4(void) {
    D_801D7484 += 4;
}

void func_801A4BDC(void) {
}

void func_801A4BE4(void) {
}

void func_801A4BEC(void) {
}

void func_801A4BF4(void) {
}

void func_801A4BFC(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A4C04);

void func_801A50A4(void) {
}

void func_801A50AC(void) {
}

void func_801A50B4(void) {
}

void func_801A50BC(void) {
}

void func_801A50C4(void) {
}

void func_801A50CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A50D4);

void func_801A5138(void) {
}

void func_801A5140(void) {
}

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

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A5200);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A5244);

void func_801A544C(void) {
}

void func_801A5454(void) {
}

void func_801A545C(void) {
}

void func_801A5464(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A546C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A54B4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A54FC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A5584);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A5668);

void func_801A56F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A56F8);

void func_801A5FB4(void) {
}

void func_801A5FBC(void) {
}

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

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A5FF4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A61C8);

void func_801A63BC(void) {
}

void func_801A63C4(void) {
}

void func_801A63CC(void) {
}

void func_801A63D4(void) {
}

void func_801A63DC(void) {
}

void func_801A63E4(void) {
}

void func_801A63EC(void) {
}

void func_801A63F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A63FC);

void func_801A65E0(void) {
}

void func_801A65E8(void) {
}

void func_801A65F0(void) {
}

void func_801A65F8(void) {
}

void func_801A6600(void) {
}

void func_801A6608(void) {
}

void func_801A6610(void) {
}

void func_801A6618(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A6620);

void func_801A66E0(void) {
}

void func_801A66E8(void) {
}

void func_801A66F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A66F8);

void func_801A6AEC(void) {
}

void func_801A6AF4(void) {
}

void func_801A6AFC(void) {
}

void func_801A6B04(void) {
}

void func_801A6B0C(void) {
}

void func_801A6B14(void) {
}

void func_801A6B1C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A6B24);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A6E70);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A7324);

void func_801A741C(void) {
}

void func_801A7424(void) {
}

void func_801A742C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A7434);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A7470);

void func_801A7518(void) {
}

void func_801A7520(void) {
}

void func_801A7528(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A7530);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A75EC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A76A0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A7758);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A7934);

void func_801A7C98(void) {
}

void func_801A7CA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A7CA8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A7D54);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A7F0C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A83B8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8408);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A84CC);

void func_801A8680(void) {
    D_801D7464_Struct_Unk44 *unk44;

    unk44 = D_801D7464->unk44;
    unk44->unk0 = 0;
    D_801D7484 = NULL;
    D_801D7468->unk3E = D_801D7464->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A86B8(void) {
    D_801D7468->unk3E = (D_801D7468->unk4A >> 8) << 7;
    D_801D7484++;
}

void func_801A86E4(void) {

    D_801D7484 = (s16 *)((u8 *)D_801D7484 + D_801D7484[1]);
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8704);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8768);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A882C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8964);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A89E0);

void func_801A8A88(void) {
    D_801D7464->unk44->unk37 = 2;
    D_801D7484++;
}

void func_801A8AB8(void) {
    D_801D7464->unk44->unk37 = 3;
    D_801D7480->unkB6 = D_801D7484[1];
    D_801D7484 += 2;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8AF0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8B90);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8BE4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8C38);

void func_801A8CB0(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D7484[1] < value) {
        D_801D7484 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D7484[2];
        D_801D7484 = (s16 *)((u8 *)D_801D7484 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8D0C);

void func_801A8DA0(void) {
    D_801D7464->unk44->unk34 = 0x7F80;
    D_801D7484++;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8DC8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8E98);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8F18);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A8FD8);

void func_801A906C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9074);

void func_801A922C(void) {
    D_801D7484++;
}

void func_801A9244(void) {

    D_801D7484 = (s16 *)((u8 *)D_801D7484 + D_801D7484[1]);
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9264);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A92CC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9328);

void func_801A9368(void) {
    D_801D7484 += 2;
}

void func_801A9380(void) {
    D_801D7484 += 2;
}

void func_801A9398(void) {
    s32 value = D_801D7484[2];

    ((D_801D7474_Struct *)((u8 *)D_801D7474 + D_801D7484[1]))->unk14 = value;
    D_801D7484 += 3;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A93CC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A942C);

void func_801A948C(void) {
    D_801D7480->unk12 = D_801D7484[1];
    D_801D7484 += 2;
}

void func_801A94B0(void) {
    D_801D7480->unk12 = D_801D7484[1] + D_801D7480->unk1B;
    D_801D7484 += 2;
}

void func_801A94DC(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D7484[1] < value) {
        D_801D7484 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D7484[2];
        D_801D7484 = (s16 *)((u8 *)D_801D7484 + value);
    }
}

void func_801A9538(void) {
}

void func_801A9540(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9548);

void func_801A95F0(void) {
    D_801D7484++;
}

void func_801A9608(void) {
    D_801D747C->unk6 = D_801D7484[1];
    D_801D7484 += 2;
}

void func_801A9638(void) {
    D_801D7480->unk48 = D_801D7484[1];
    D_801D7484 += 2;
}

void func_801A965C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9664);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A96CC);

void func_801A972C(void) {
}

void func_801A9734(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A973C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A987C);

void func_801A9970(void) {
    s16 *p = D_801D7484;
    s32 value = p[1];

    p += 2;
    D_801D7484 = p;
    value <<= 16;
    D_801D746C->unk74 = D_801D746C->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A99A0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9AA0);

void func_801A9B44(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9B4C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9BC8);

void func_801A9D7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9D84);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801A9FE8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA030);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA098);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA0D4);

void func_801AA29C(void) {
    D_801D834C = 0;
}

void func_801AA2A8(void) {
    // The script holds a single byte at this position.
    D_801D746C->unkA2 = ((u8 *)D_801D7484)[2];
    D_801D7484 += 2;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA2D8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA348);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA3A8);

void func_801AA420(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801D7484++;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA444);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA504);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA5A0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA618);

void func_801AA678(void) {
    D_801D7484 += 2;
}

void func_801AA690(void) {
    D_801D7484 += 3;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA6A8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA734);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA7A8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA8B8);

void func_801AA934(void) {
}

void func_801AA93C(void) {
}

void func_801AA944(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AA94C);

static void func_801AAA5C(void) {
    s32 value = D_801D7480->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801D7484[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801D7468->unk4A >> 12) {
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
        D_801D7480->unk4A = value;
        break;
    default:
        value |= mask;
        D_801D7480->unk4A = value;
        break;
    jump:
        value = D_801D7484[2];
        D_801D7484 = (s16 *)((u8 *)D_801D7484 + value);
        return;
    skip:
        D_801D7484 += 3;
        return;
    set_unk3E:
        D_801D7468->unk3E = D_801D7480->unkC8;
        return;
    }
    D_801D7484 += 2;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AAB78);

void func_801AAC24(void) {
    D_801D7484 += 2;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AAC3C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AAC90);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AACE4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AAD6C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AADD8);

void func_801AAE38(void) {
}

void func_801AAE40(void) {
    D_801D7484++;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AAE58);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AAECC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AAF4C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AB3A0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AB498);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AB518);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AB5B8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AB608);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AB718);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AB828);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AB8E4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AB98C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ABA34);

void func_801ABAC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ABAD0);

void func_801ABB48(void) {
}

void func_801ABB50(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ABB58);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ABBA0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ABC98);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ABD94);

void func_801ABE78(void) {
}

void func_801ABE80(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ABE88);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC05C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC278);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC2C0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC410);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC534);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC614);

void func_801AC6C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC6D0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC888);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC904);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AC9AC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ACA60);

void func_801ACABC(void) {
    s32 value = D_801D7484[1];

    D_801D7484++;
    D_801D7480->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ACAE0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ACCF0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ACD30);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ACDE0);

void func_801ACE28(void) {
}

void func_801ACE30(void) {
    s32 index = D_801D7464->unkF0;

    D_801D7480->unkC[index] = 0;
    D_801D7480->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ACE5C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ACEDC);

void func_801ACFE4(void) {
}

void func_801ACFEC(void) {
    func_801A17B8(D_801D7484[1]);
    D_801D7480->unk1E = 1;
    D_801D7484 += 2;
}

void func_801AD040(void) {
    func_801ACFEC();
    D_801D7480->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD06C);

void func_801AD0B4(void) {
    func_801ACFEC();
    D_801D7480->unk1E = D_801D7468->unk4A >> 12;
}

void func_801AD0EC(void) {
    func_801ACFEC();
    D_801D7480->unk1E = 9;
}

void func_801AD118(void) {
    func_801ACFEC();
    D_801D7480->unk1C = 5;
}

void func_801AD144(void) {
    func_801ACFEC();
    D_801D7480->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD170);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD1B0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD210);

void func_801AD254(void) {
    D_801D7480->unkCA |= D_801D7480_STRUCT_UNKCA_FLAG_8000;
    D_801D7484++;
}

void func_801AD27C(void) {
    D_801D7480->unkCA &= ~D_801D7480_STRUCT_UNKCA_FLAG_8000;
    D_801D7484++;
}

void func_801AD2A4(void) {
    func_801A10EC(D_801D7468->unk42);
    D_801D7484++;
}

void func_801AD2E0(void) {
    func_801A10EC(D_801D7468->unk42);
    D_801D7484++;
}

void func_801AD31C(void) {
    func_801A114C(D_801D7468->unk42);
    D_801D7484++;
}

void func_801AD358(void) {
    D_801D7480->unkCA = D_801D7484[1];
    D_801D7484 += 2;
}

void func_801AD37C(void) {
}

void func_801AD384(void) {
}

void func_801AD38C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD394);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD440);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD520);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD5AC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD6D0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD7AC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD840);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AD888);

void func_801ADA00(void) {
}

void func_801ADA08(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ADA10);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ADAF8);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ADBC0);

void func_801ADC4C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ADC54);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ADCC0);

static void func_801ADE0C(s32 arg0) {
    func_801AE078(arg0);
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ADE2C);

void func_801ADE9C(void) {
    D_801D7484 += 4;
}

void func_801ADEB4(void) {
    D_801D7484 += 3;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ADECC);

void func_801ADEE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ADEEC);

void func_801ADF94(void) {
    D_801D7480->unk92 = D_801D7484[1];
    D_801D7480->unk9A = D_801D7484[2];
    D_801D7484 += 3;
}

void func_801ADFC4(void) {
}

void func_801ADFCC(void) {
}

void func_801ADFD4(void) {
}

void func_801ADFDC(void) {
}

void func_801ADFE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801ADFEC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE078);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE118);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE19C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE270);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE328);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE3DC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE4B0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE590);

void func_801AE620(void) {
    D_801D7484 += 2;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE638);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE730);

void func_801AE7EC(void) {
    s32 value = D_801D7484[1];

    D_801D7484 += 2;
    D_801D7480->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE810);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AE954);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AEA30);

void func_801AEAFC(void) {
}

void func_801AEB04(void) {
}

void func_801AEB0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AEB14);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AEB9C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AECB8);

void func_801AF028(void) {
}

void func_801AF030(void) {
}

void func_801AF038(void) {
    D_801D7480->unkBC = NULL;
    D_801D7480->unkCC &= 0x2FFFFFF;
    D_801D7480->unkD8 = func_801A16FC(D_801D7484[1]);
    func_801A1188(1);
    D_801D7484 += 2;
}

void func_801AF0B4(void) {
    func_801AF038();
    D_801D7480->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF0E0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF128);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF1C0);

void func_801AF248(void) {
    D_801D7480->unkBC = D_801D7484 + 1;
    D_801D7484 += 4;
}

void func_801AF26C(void) {
}

void func_801AF274(void) {
}

void func_801AF27C(void) {
}

void func_801AF284(void) {
    D_801D7480_Struct *temp;

    D_801D7480->unkB8 = D_801D7484[1];
    func_801A1188(2);
    temp = D_801D7480;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801D7484 += 2;
}

void func_801AF2EC(void) {
    func_801AF284();
    D_801D7480->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF318);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF390);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF458);

void func_801AF524(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF52C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF56C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF5D4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF63C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF654);

void func_801AF880(void) {
    D_801D747C->unk0 = 1;
    func_801AF654();
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF8AC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AF9BC);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AFA20);

void func_801AFA94(void) {
    s32 *unk8 = &D_801D747C->unk8; // a D_801D747C_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801D747C->unk0 = 0;
    D_801D7474->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AFAB4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AFBC0);

void func_801AFDB8(void) {
    D_801D7468->unk3E = (D_801D7468->unk4A >> 9) << 7;
    D_801D7484++;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AFDE4);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AFEE0);

void func_801AFF44(void) {
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AFF4C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801AFFA4);

void func_801AFFFC(void) {
    D_801D7484 += 2;
}

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801B0014);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801B006C);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801B00E0);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801B0130);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801B0174);

INCLUDE_ASM("asm/ovl/effect_240/nonmatchings/effect_240", func_801B0364);
