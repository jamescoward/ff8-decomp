/**
 * @file effect_018.c
 * @brief Elvoret Death
 */
#include "common.h"
#include "effect/effect_018.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801DE4C4_FLAG_80 0x80

#define D_801DE4C4_VALUE_FF 0xFF

void func_801B2344(void);

void func_801B2010(void);

void func_801AFFC4(void);

void func_801B29B8(void);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

CdReadStatus func_801A0214(void);

extern u8 D_801DF300;

void func_801A10EC(s32 arg0);

s32 func_801B1050(s32 arg0);

void func_801A1938(u16 *arg0, s32 arg1, s32 arg2);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A008C);

static void func_801A00DC(void) {
    D_801DE420->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B3880;
    s32 i;


    for (i = 0; i < D_801B3880_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801DE4C4;

search:
    val = list[i];
    if (val == D_801DE4C4_VALUE_FF) {
        return;
    }
    if ((val & ~D_801DE4C4_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801DE4C4_VALUE_FF) {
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
    list = D_801DE4C4;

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

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801DE420->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801DE420->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801DE428_Struct *p = D_801DE428;
    RECT *rect = D_801DF084;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1938);

static void func_801A19C4(u16 *arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 0x100);
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801DE420->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801DE420->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A321C);

void func_801A3410(void) {
    D_801DE434_Struct *temp = D_801DE434;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801DE434_Struct *temp = D_801DE434;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A387C);

void func_801A3978(void) {
    D_801DE434_Struct *temp = D_801DE434;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A39A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A39A8);

void func_801A3BA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A3BAC);

void func_801A3D0C(void) {
}

void func_801A3D14(void) {
}

void func_801A3D1C(void) {
}

void func_801A3D24(void) {
}

void func_801A3D2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A3D34);

void func_801A4020(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A409C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4124);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4458);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4610);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A46D8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4A54);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4B2C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4BBC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4CA0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4CEC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4D3C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4D94);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4E3C);

void func_801A4E78(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4E80);

void func_801A4F08(void) {
}

void func_801A4F10(void) {
    D_801DE438 += 4;
}

void func_801A4F28(void) {
}

void func_801A4F30(void) {
}

void func_801A4F38(void) {
}

void func_801A4F40(void) {
}

void func_801A4F48(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A4F50);

void func_801A53F0(void) {
}

void func_801A53F8(void) {
}

void func_801A5400(void) {
}

void func_801A5408(void) {
}

void func_801A5410(void) {
}

void func_801A5418(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A5420);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A5484);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A58D4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A591C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A62A8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A62FC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A6368);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A661C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A6950);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A6A24);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A6AD8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A6C98);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A6DF0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A71C8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A74B4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A77E0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A79D4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A7CFC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A814C);

void func_801A84D8(void) {
}

void func_801A84E0(void) {
}

void func_801A84E8(void) {
}

void func_801A84F0(void) {
}

void func_801A84F8(void) {
}

void func_801A8500(void) {
}

void func_801A8508(void) {
}

void func_801A8510(void) {
}

void func_801A8518(void) {
}

void func_801A8520(void) {
}

void func_801A8528(void) {
}

void func_801A8530(void) {
}

void func_801A8538(void) {
}

void func_801A8540(void) {
}

void func_801A8548(void) {
}

void func_801A8550(void) {
}

void func_801A8558(void) {
}

void func_801A8560(void) {
}

void func_801A8568(void) {
}

void func_801A8570(void) {
}

void func_801A8578(void) {
}

void func_801A8580(void) {
}

void func_801A8588(void) {
}

void func_801A8590(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A8598);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A85DC);

void func_801A87E4(void) {
}

void func_801A87EC(void) {
}

void func_801A87F4(void) {
}

void func_801A87FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A8804);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A884C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A8894);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A891C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A8A00);

void func_801A8A88(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A8A90);

void func_801A934C(void) {
}

void func_801A9354(void) {
}

void func_801A935C(void) {
}

void func_801A9364(void) {
}

void func_801A936C(void) {
}

void func_801A9374(void) {
}

void func_801A937C(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A9384);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A9548);

void func_801A971C(void) {
}

void func_801A9724(void) {
}

void func_801A972C(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A9734);

void func_801A9970(void) {
}

void func_801A9978(void) {
}

void func_801A9980(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A9988);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A9B20);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A9D00);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801A9EE4);

void func_801AA110(void) {
}

void func_801AA118(void) {
}

void func_801AA120(void) {
}

void func_801AA128(void) {
}

void func_801AA130(void) {
}

void func_801AA138(void) {
}

void func_801AA140(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AA148);

void func_801AA208(void) {
}

void func_801AA210(void) {
}

void func_801AA218(void) {
}

void func_801AA220(void) {
}

void func_801AA228(void) {
}

void func_801AA230(void) {
}

void func_801AA238(void) {
}

void func_801AA240(void) {
}

void func_801AA248(void) {
}

void func_801AA250(void) {
}

void func_801AA258(void) {
}

void func_801AA260(void) {
}

void func_801AA268(void) {
}

void func_801AA270(void) {
}

void func_801AA278(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AA280);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AA2BC);

void func_801AA364(void) {
}

void func_801AA36C(void) {
}

void func_801AA374(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AA37C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AA438);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AA4EC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AA5A4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AA780);

void func_801AAAE4(void) {
}

void func_801AAAEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AAAF4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AABA0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AAD58);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB204);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB254);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB318);

void func_801AB4CC(void) {
    D_801DE418_Struct_Unk44 *unk44;

    unk44 = D_801DE418->unk44;
    unk44->unk0 = 0;
    D_801DE438 = NULL;
    D_801DE41C->unk3E = D_801DE418->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801AB504(void) {
    D_801DE41C->unk3E = (D_801DE41C->unk4A >> 8) << 7;
    D_801DE438++;
}

void func_801AB530(void) {

    D_801DE438 = (s16 *)((u8 *)D_801DE438 + D_801DE438[1]);
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB550);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB5B4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB678);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB7B0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB82C);

void func_801AB8D4(void) {
    D_801DE418->unk44->unk37 = 2;
    D_801DE438++;
}

void func_801AB904(void) {
    D_801DE418->unk44->unk37 = 3;
    D_801DE434->unkB6 = D_801DE438[1];
    D_801DE438 += 2;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB93C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AB9DC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ABA30);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ABA84);

void func_801ABAFC(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DE438[1] < value) {
        D_801DE438 += 3;
    } else {
        // The offset is in bytes.
        value = D_801DE438[2];
        D_801DE438 = (s16 *)((u8 *)D_801DE438 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ABB58);

void func_801ABBEC(void) {
    D_801DE418->unk44->unk34 = 0x7F80;
    D_801DE438++;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ABC14);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ABCE4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ABD64);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ABE24);

void func_801ABEB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ABEC0);

void func_801AC1B8(void) {
    D_801DE438++;
}

void func_801AC1D0(void) {

    D_801DE438 = (s16 *)((u8 *)D_801DE438 + D_801DE438[1]);
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC1F0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC258);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC2B4);

void func_801AC2F4(void) {
    D_801DE438 += 2;
}

void func_801AC30C(void) {
    D_801DE438 += 2;
}

void func_801AC324(void) {
    s32 value = D_801DE438[2];

    ((D_801DE428_Struct *)((u8 *)D_801DE428 + D_801DE438[1]))->unk14 = value;
    D_801DE438 += 3;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC358);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC3B8);

void func_801AC418(void) {
    D_801DE434->unk12 = D_801DE438[1];
    D_801DE438 += 2;
}

void func_801AC43C(void) {
    D_801DE434->unk12 = D_801DE438[1] + D_801DE434->unk1B;
    D_801DE438 += 2;
}

void func_801AC468(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DE438[1] < value) {
        D_801DE438 += 3;
    } else {
        // The offset is in bytes.
        value = D_801DE438[2];
        D_801DE438 = (s16 *)((u8 *)D_801DE438 + value);
    }
}

void func_801AC4C4(void) {
}

void func_801AC4CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC4D4);

void func_801AC57C(void) {
    D_801DE438++;
}

void func_801AC594(void) {
    D_801DE430->unk6 = D_801DE438[1];
    D_801DE438 += 2;
}

void func_801AC5C4(void) {
    D_801DE434->unk48 = D_801DE438[1];
    D_801DE438 += 2;
}

void func_801AC5E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC5F0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC658);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC6B8);

void func_801AC70C(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC714);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC854);

void func_801AC948(void) {
    s16 *p = D_801DE438;
    s32 value = p[1];

    p += 2;
    D_801DE438 = p;
    value <<= 16;
    D_801DE420->unk74 = D_801DE420->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AC978);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ACA78);

void func_801ACB1C(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ACB24);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ACBA0);

void func_801ACD54(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ACD5C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ACFC0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD008);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD070);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD0AC);

void func_801AD274(void) {
    D_801DF300 = 0;
}

void func_801AD280(void) {
    // The script holds a single byte at this position.
    D_801DE420->unkA2 = ((u8 *)D_801DE438)[2];
    D_801DE438 += 2;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD2B0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD320);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD380);

void func_801AD3F8(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801DE438++;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD41C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD4DC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD578);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD5F0);

void func_801AD650(void) {
    D_801DE438 += 2;
}

void func_801AD668(void) {
    D_801DE438 += 3;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD680);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD70C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD780);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD890);

void func_801AD90C(void) {
}

void func_801AD914(void) {
}

void func_801AD91C(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AD924);

static void func_801ADA34(void) {
    s32 value = D_801DE434->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801DE438[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801DE41C->unk4A >> 12) {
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
        D_801DE434->unk4A = value;
        break;
    default:
        value |= mask;
        D_801DE434->unk4A = value;
        break;
    jump:
        value = D_801DE438[2];
        D_801DE438 = (s16 *)((u8 *)D_801DE438 + value);
        return;
    skip:
        D_801DE438 += 3;
        return;
    set_unk3E:
        D_801DE41C->unk3E = D_801DE434->unkC8;
        return;
    }
    D_801DE438 += 2;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ADB50);

void func_801ADBFC(void) {
    D_801DE438 += 2;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ADC14);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ADC68);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ADCBC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ADD44);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ADDB0);

void func_801ADE10(void) {
}

void func_801ADE18(void) {
    D_801DE438++;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ADE30);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ADEA4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801ADF24);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AE378);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AE470);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AE4F0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AE590);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AE5E0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AE6F0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AE800);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AE8BC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AE964);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AEA0C);

void func_801AEAA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AEAA8);

void func_801AEB20(void) {
}

void func_801AEB28(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AEB30);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AEB78);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AEC70);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AED6C);

void func_801AEE50(void) {
}

void func_801AEE58(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AEE60);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF034);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF250);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF298);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF3E8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF50C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF5EC);

void func_801AF6A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF6A8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF860);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF8DC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AF984);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AFA38);

void func_801AFA94(void) {
    s32 value = D_801DE438[1];

    D_801DE438++;
    D_801DE434->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AFAB8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AFCC8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AFD08);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AFDB8);

void func_801AFE00(void) {
}

void func_801AFE08(void) {
    s32 index = D_801DE418->unkF0;

    D_801DE434->unkC[index] = 0;
    D_801DE434->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AFE34);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801AFEB4);

void func_801AFFBC(void) {
}

void func_801AFFC4(void) {
    func_801A17B8(D_801DE438[1]);
    D_801DE434->unk1E = 1;
    D_801DE438 += 2;
}

void func_801B0018(void) {
    func_801AFFC4();
    D_801DE434->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0044);

void func_801B008C(void) {
    func_801AFFC4();
    D_801DE434->unk1E = D_801DE41C->unk4A >> 12;
}

void func_801B00C4(void) {
    func_801AFFC4();
    D_801DE434->unk1E = 9;
}

void func_801B00F0(void) {
    func_801AFFC4();
    D_801DE434->unk1C = 5;
}

void func_801B011C(void) {
    func_801AFFC4();
    D_801DE434->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0148);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0188);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B01E8);

void func_801B022C(void) {
    D_801DE434->unkCA |= D_801DE434_STRUCT_UNKCA_FLAG_8000;
    D_801DE438++;
}

void func_801B0254(void) {
    D_801DE434->unkCA &= ~D_801DE434_STRUCT_UNKCA_FLAG_8000;
    D_801DE438++;
}

void func_801B027C(void) {
    func_801A10EC(D_801DE41C->unk42);
    D_801DE438++;
}

void func_801B02B8(void) {
    func_801A10EC(D_801DE41C->unk42);
    D_801DE438++;
}

void func_801B02F4(void) {
    func_801A114C(D_801DE41C->unk42);
    D_801DE438++;
}

void func_801B0330(void) {
    D_801DE434->unkCA = D_801DE438[1];
    D_801DE438 += 2;
}

void func_801B0354(void) {
}

void func_801B035C(void) {
}

void func_801B0364(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B036C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0418);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B04F8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0584);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B06A8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0784);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0818);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0860);

void func_801B09D8(void) {
}

void func_801B09E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B09E8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0AD0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0B98);

void func_801B0C24(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0C2C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0C98);

static void func_801B0DE4(s32 arg0) {
    func_801B1050(arg0);
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0E04);

void func_801B0E74(void) {
    D_801DE438 += 4;
}

void func_801B0E8C(void) {
    D_801DE438 += 3;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0EA4);

void func_801B0EBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0EC4);

void func_801B0F6C(void) {
    D_801DE434->unk92 = D_801DE438[1];
    D_801DE434->unk9A = D_801DE438[2];
    D_801DE438 += 3;
}

void func_801B0F9C(void) {
}

void func_801B0FA4(void) {
}

void func_801B0FAC(void) {
}

void func_801B0FB4(void) {
}

void func_801B0FBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B0FC4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1050);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B10F0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1174);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1248);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1300);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B13B4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1488);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1568);

void func_801B15F8(void) {
    D_801DE438 += 2;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1610);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1708);

void func_801B17C4(void) {
    s32 value = D_801DE438[1];

    D_801DE438 += 2;
    D_801DE434->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B17E8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B192C);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1A08);

void func_801B1AD4(void) {
}

void func_801B1ADC(void) {
}

void func_801B1AE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1AEC);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1B74);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B1C90);

void func_801B2000(void) {
}

void func_801B2008(void) {
}

void func_801B2010(void) {
    D_801DE434->unkBC = NULL;
    D_801DE434->unkCC &= 0x2FFFFFF;
    D_801DE434->unkD8 = func_801A16FC(D_801DE438[1]);
    func_801A1188(1);
    D_801DE438 += 2;
}

void func_801B208C(void) {
    func_801B2010();
    D_801DE434->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B20B8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2100);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2198);

void func_801B2220(void) {
    D_801DE434->unkBC = D_801DE438 + 1;
    D_801DE438 += 4;
}

void func_801B2244(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B224C);

void func_801B233C(void) {
}

void func_801B2344(void) {
    D_801DE434_Struct *temp;

    D_801DE434->unkB8 = D_801DE438[1];
    func_801A1188(2);
    temp = D_801DE434;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801DE438 += 2;
}

void func_801B23AC(void) {
    func_801B2344();
    D_801DE434->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B23D8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2450);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2518);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B25E4);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2890);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B28D0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2938);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B29A0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B29B8);

void func_801B2BE4(void) {
    D_801DE430->unk0 = 1;
    func_801B29B8();
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2C10);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2D20);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2D84);

void func_801B2DF8(void) {
    s32 *unk8 = &D_801DE430->unk8; // a D_801DE430_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801DE430->unk0 = 0;
    D_801DE428->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2E18);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B2F24);

void func_801B311C(void) {
    D_801DE41C->unk3E = (D_801DE41C->unk4A >> 9) << 7;
    D_801DE438++;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B3148);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B3244);

void func_801B32A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B32B0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B3308);

void func_801B3360(void) {
    D_801DE438 += 2;
}

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B3378);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B33D0);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B3444);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B3494);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B34D8);

INCLUDE_ASM("asm/ovl/effect_018/nonmatchings/effect_018", func_801B36C8);
