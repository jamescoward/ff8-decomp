/**
 * @file effect_208.c
 * @brief Final "Sorceress" Death
 */
#include "common.h"
#include "effect/effect_208.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801E9484_FLAG_80 0x80

#define D_801E9484_VALUE_FF 0xFF

void func_801B0A40(void);

void func_801B07F4(void);

void func_801AE6EC(void);

void func_801B0E10(void);

s32 func_801AF834(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801EA2C0;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A008C);

static void func_801A00DC(void) {
    D_801E93E0->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B1CD0;
    s32 i;


    for (i = 0; i < D_801B1CD0_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801E9484;

search:
    val = list[i];
    if (val == D_801E9484_VALUE_FF) {
        return;
    }
    if ((val & ~D_801E9484_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801E9484_VALUE_FF) {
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
    list = D_801E9484;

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

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801E93E0->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801E93E0->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801E93E8_Struct *p = D_801E93E8;
    RECT *rect = D_801EA044;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801E93E0->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801E93E0->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A2910);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A2994);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A2D74);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A2F60);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A3234);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A33D4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A3698);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A3744);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A38B0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A39E4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A3B50);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A3C1C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A3CF0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A3D9C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A3E80);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A3F18);

void func_801A410C(void) {
    D_801E93F4_Struct *temp = D_801E93F4;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A4134(void) {
    D_801E93F4_Struct *temp = D_801E93F4;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A415C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A41C0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A423C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A4384);

void func_801A4454(void) {
}

void func_801A445C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A4464);

void func_801A4570(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A4578);

void func_801A4674(void) {
    D_801E93F4_Struct *temp = D_801E93F4;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A469C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A46A4);

void func_801A48A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A48A8);

void func_801A4A08(void) {
}

void func_801A4A10(void) {
}

void func_801A4A18(void) {
}

void func_801A4A20(void) {
}

void func_801A4A28(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A4A30);

void func_801A4D1C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A4D98);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A4E20);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A5154);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A530C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A53D4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A5750);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A5828);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A58B8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A599C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A59E8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A5A38);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A5A90);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A5B38);

void func_801A5B74(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A5B7C);

void func_801A5CF4(void) {
}

void func_801A5CFC(void) {
    D_801E93F8 += 4;
}

void func_801A5D14(void) {
}

void func_801A5D1C(void) {
}

void func_801A5D24(void) {
}

void func_801A5D2C(void) {
}

void func_801A5D34(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A5D3C);

void func_801A61DC(void) {
}

void func_801A61E4(void) {
}

void func_801A61EC(void) {
}

void func_801A61F4(void) {
}

void func_801A61FC(void) {
}

void func_801A6204(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A620C);

void func_801A6270(void) {
}

void func_801A6278(void) {
}

void func_801A6280(void) {
}

void func_801A6288(void) {
}

void func_801A6290(void) {
}

void func_801A6298(void) {
}

void func_801A62A0(void) {
}

void func_801A62A8(void) {
}

void func_801A62B0(void) {
}

void func_801A62B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A62C0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A655C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A690C);

void func_801A6D40(void) {
}

void func_801A6D48(void) {
}

void func_801A6D50(void) {
}

void func_801A6D58(void) {
}

void func_801A6D60(void) {
}

void func_801A6D68(void) {
}

void func_801A6D70(void) {
}

void func_801A6D78(void) {
}

void func_801A6D80(void) {
}

void func_801A6D88(void) {
}

void func_801A6D90(void) {
}

void func_801A6D98(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A6DA0);

void func_801A6E8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A6E94);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A6ED8);

void func_801A70E0(void) {
}

void func_801A70E8(void) {
}

void func_801A70F0(void) {
}

void func_801A70F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A7100);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A7148);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A7190);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A7218);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A72FC);

void func_801A7384(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A738C);

void func_801A7C48(void) {
}

void func_801A7C50(void) {
}

void func_801A7C58(void) {
}

void func_801A7C60(void) {
}

void func_801A7C68(void) {
}

void func_801A7C70(void) {
}

void func_801A7C78(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A7C80);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A7E44);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A8018);

void func_801A820C(void) {
}

void func_801A8214(void) {
}

void func_801A821C(void) {
}

void func_801A8224(void) {
}

void func_801A822C(void) {
}

void func_801A8234(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A823C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A83D4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A85B4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A8798);

void func_801A89C4(void) {
}

void func_801A89CC(void) {
}

void func_801A89D4(void) {
}

void func_801A89DC(void) {
}

void func_801A89E4(void) {
}

void func_801A89EC(void) {
}

void func_801A89F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A89FC);

void func_801A8ABC(void) {
}

void func_801A8AC4(void) {
}

void func_801A8ACC(void) {
}

void func_801A8AD4(void) {
}

void func_801A8ADC(void) {
}

void func_801A8AE4(void) {
}

void func_801A8AEC(void) {
}

void func_801A8AF4(void) {
}

void func_801A8AFC(void) {
}

void func_801A8B04(void) {
}

void func_801A8B0C(void) {
}

void func_801A8B14(void) {
}

void func_801A8B1C(void) {
}

void func_801A8B24(void) {
}

void func_801A8B2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A8B34);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A8B70);

void func_801A8C18(void) {
}

void func_801A8C20(void) {
}

void func_801A8C28(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A8C30);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A8CEC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A8DA0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A8E58);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A9034);

void func_801A9398(void) {
}

void func_801A93A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A93A8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A9454);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A960C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A9AB8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A9B08);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A9BCC);

void func_801A9D80(void) {
    D_801E93D8_Struct_Unk44 *unk44;

    unk44 = D_801E93D8->unk44;
    unk44->unk0 = 0;
    D_801E93F8 = NULL;
    D_801E93DC->unk3E = D_801E93D8->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A9DB8(void) {
    D_801E93DC->unk3E = (D_801E93DC->unk4A >> 8) << 7;
    D_801E93F8++;
}

void func_801A9DE4(void) {

    D_801E93F8 = (s16 *)((u8 *)D_801E93F8 + D_801E93F8[1]);
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A9E04);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A9E68);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801A9F2C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA064);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA0E0);

void func_801AA188(void) {
    D_801E93D8->unk44->unk37 = 2;
    D_801E93F8++;
}

void func_801AA1B8(void) {
    D_801E93D8->unk44->unk37 = 3;
    D_801E93F4->unkB6 = D_801E93F8[1];
    D_801E93F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA1F0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA290);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA2E4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA338);

void func_801AA3B0(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E93F8[1] < value) {
        D_801E93F8 += 3;
    } else {
        // The offset is in bytes.
        value = D_801E93F8[2];
        D_801E93F8 = (s16 *)((u8 *)D_801E93F8 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA40C);

void func_801AA4A0(void) {
    D_801E93D8->unk44->unk34 = 0x7F80;
    D_801E93F8++;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA4C8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA598);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA618);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA6D8);

void func_801AA76C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA774);

void func_801AA92C(void) {
    D_801E93F8++;
}

void func_801AA944(void) {

    D_801E93F8 = (s16 *)((u8 *)D_801E93F8 + D_801E93F8[1]);
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA964);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AA9CC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AAA28);

void func_801AAA68(void) {
    D_801E93F8 += 2;
}

void func_801AAA80(void) {
    D_801E93F8 += 2;
}

void func_801AAA98(void) {
    s32 value = D_801E93F8[2];

    ((D_801E93E8_Struct *)((u8 *)D_801E93E8 + D_801E93F8[1]))->unk14 = value;
    D_801E93F8 += 3;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AAACC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AAB2C);

void func_801AAB8C(void) {
    D_801E93F4->unk12 = D_801E93F8[1];
    D_801E93F8 += 2;
}

void func_801AABB0(void) {
    D_801E93F4->unk12 = D_801E93F8[1] + D_801E93F4->unk1B;
    D_801E93F8 += 2;
}

void func_801AABDC(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E93F8[1] < value) {
        D_801E93F8 += 3;
    } else {
        // The offset is in bytes.
        value = D_801E93F8[2];
        D_801E93F8 = (s16 *)((u8 *)D_801E93F8 + value);
    }
}

void func_801AAC38(void) {
}

void func_801AAC40(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AAC48);

void func_801AACF0(void) {
    D_801E93F8++;
}

void func_801AAD08(void) {
    D_801E93F0->unk6 = D_801E93F8[1];
    D_801E93F8 += 2;
}

void func_801AAD38(void) {
    D_801E93F4->unk48 = D_801E93F8[1];
    D_801E93F8 += 2;
}

void func_801AAD5C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AAD64);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AADCC);

void func_801AAE2C(void) {
}

void func_801AAE34(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AAE3C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AAF7C);

void func_801AB070(void) {
    s16 *p = D_801E93F8;
    s32 value = p[1];

    p += 2;
    D_801E93F8 = p;
    value <<= 16;
    D_801E93E0->unk74 = D_801E93E0->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB0A0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB1A0);

void func_801AB244(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB24C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB2C8);

void func_801AB47C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB484);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB6E8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB730);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB798);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB7D4);

void func_801AB99C(void) {
    D_801EA2C0 = 0;
}

void func_801AB9A8(void) {
    // The script holds a single byte at this position.
    D_801E93E0->unkA2 = ((u8 *)D_801E93F8)[2];
    D_801E93F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AB9D8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABA48);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABAA8);

void func_801ABB20(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801E93F8++;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABB44);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABC04);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABCA0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABD18);

void func_801ABD78(void) {
    D_801E93F8 += 2;
}

void func_801ABD90(void) {
    D_801E93F8 += 3;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABDA8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABE34);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABEA8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ABFB8);

void func_801AC034(void) {
}

void func_801AC03C(void) {
}

void func_801AC044(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC04C);

static void func_801AC15C(void) {
    s32 value = D_801E93F4->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801E93F8[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801E93DC->unk4A >> 12) {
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
        D_801E93F4->unk4A = value;
        break;
    default:
        value |= mask;
        D_801E93F4->unk4A = value;
        break;
    jump:
        value = D_801E93F8[2];
        D_801E93F8 = (s16 *)((u8 *)D_801E93F8 + value);
        return;
    skip:
        D_801E93F8 += 3;
        return;
    set_unk3E:
        D_801E93DC->unk3E = D_801E93F4->unkC8;
        return;
    }
    D_801E93F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC278);

void func_801AC324(void) {
    D_801E93F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC33C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC390);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC3E4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC46C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC4D8);

void func_801AC538(void) {
}

void func_801AC540(void) {
    D_801E93F8++;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC558);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC5CC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AC64C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ACAA0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ACB98);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ACC18);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ACCB8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ACD08);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ACE18);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ACF28);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ACFE4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD08C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD134);

void func_801AD1C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD1D0);

void func_801AD248(void) {
}

void func_801AD250(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD258);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD2A0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD398);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD494);

void func_801AD578(void) {
}

void func_801AD580(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD588);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD75C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD978);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AD9C0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ADB10);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ADC34);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ADD14);

void func_801ADDC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ADDD0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801ADF88);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE004);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE0AC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE160);

void func_801AE1BC(void) {
    s32 value = D_801E93F8[1];

    D_801E93F8++;
    D_801E93F4->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE1E0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE3F0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE430);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE4E0);

void func_801AE528(void) {
}

void func_801AE530(void) {
    s32 index = D_801E93D8->unkF0;

    D_801E93F4->unkC[index] = 0;
    D_801E93F4->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE55C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE5DC);

void func_801AE6E4(void) {
}

void func_801AE6EC(void) {
    func_801A17B8(D_801E93F8[1]);
    D_801E93F4->unk1E = 1;
    D_801E93F8 += 2;
}

void func_801AE740(void) {
    func_801AE6EC();
    D_801E93F4->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE76C);

void func_801AE7B4(void) {
    func_801AE6EC();
    D_801E93F4->unk1E = D_801E93DC->unk4A >> 12;
}

void func_801AE7EC(void) {
    func_801AE6EC();
    D_801E93F4->unk1E = 9;
}

void func_801AE818(void) {
    func_801AE6EC();
    D_801E93F4->unk1C = 5;
}

void func_801AE844(void) {
    func_801AE6EC();
    D_801E93F4->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE870);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE8B0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AE910);

void func_801AE954(void) {
    D_801E93F4->unkCA |= D_801E93F4_STRUCT_UNKCA_FLAG_8000;
    D_801E93F8++;
}

void func_801AE97C(void) {
    D_801E93F4->unkCA &= ~D_801E93F4_STRUCT_UNKCA_FLAG_8000;
    D_801E93F8++;
}

void func_801AE9A4(void) {
    func_801A10EC(D_801E93DC->unk42);
    D_801E93F8++;
}

void func_801AE9E0(void) {
    func_801A10EC(D_801E93DC->unk42);
    D_801E93F8++;
}

void func_801AEA1C(void) {
    func_801A114C(D_801E93DC->unk42);
    D_801E93F8++;
}

void func_801AEA58(void) {
    D_801E93F4->unkCA = D_801E93F8[1];
    D_801E93F8 += 2;
}

void func_801AEA7C(void) {
}

void func_801AEA84(void) {
}

void func_801AEA8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AEA94);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AEB40);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AEC20);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AECAC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AEDD0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AEEAC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AEF40);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AEF88);

void func_801AF100(void) {
}

void func_801AF108(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF110);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF1F8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF2C0);

void func_801AF34C(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF354);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF3C0);

static void func_801AF50C(s32 arg0) {
    func_801AF834(arg0);
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF52C);

void func_801AF59C(void) {
    D_801E93F8 += 4;
}

void func_801AF5B4(void) {
    D_801E93F8 += 3;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF5CC);

void func_801AF5E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF5EC);

void func_801AF694(void) {
    D_801E93F4->unk92 = D_801E93F8[1];
    D_801E93F4->unk9A = D_801E93F8[2];
    D_801E93F8 += 3;
}

void func_801AF6C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF6CC);

void func_801AF790(void) {
}

void func_801AF798(void) {
}

void func_801AF7A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF7A8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF834);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF8D4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AF958);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AFA2C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AFAE4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AFB98);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AFC6C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AFD4C);

void func_801AFDDC(void) {
    D_801E93F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AFDF4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AFEEC);

void func_801AFFA8(void) {
    s32 value = D_801E93F8[1];

    D_801E93F8 += 2;
    D_801E93F4->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801AFFCC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0110);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B01EC);

void func_801B02B8(void) {
}

void func_801B02C0(void) {
}

void func_801B02C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B02D0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0358);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0474);

void func_801B07E4(void) {
}

void func_801B07EC(void) {
}

void func_801B07F4(void) {
    D_801E93F4->unkBC = NULL;
    D_801E93F4->unkCC &= 0x2FFFFFF;
    D_801E93F4->unkD8 = func_801A16FC(D_801E93F8[1]);
    func_801A1188(1);
    D_801E93F8 += 2;
}

void func_801B0870(void) {
    func_801B07F4();
    D_801E93F4->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B089C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B08E4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B097C);

void func_801B0A04(void) {
    D_801E93F4->unkBC = D_801E93F8 + 1;
    D_801E93F8 += 4;
}

void func_801B0A28(void) {
}

void func_801B0A30(void) {
}

void func_801B0A38(void) {
}

void func_801B0A40(void) {
    D_801E93F4_Struct *temp;

    D_801E93F4->unkB8 = D_801E93F8[1];
    func_801A1188(2);
    temp = D_801E93F4;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801E93F8 += 2;
}

void func_801B0AA8(void) {
    func_801B0A40();
    D_801E93F4->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0AD4);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0B4C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0C14);

void func_801B0CE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0CE8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0D28);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0D90);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0DF8);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B0E10);

void func_801B103C(void) {
    D_801E93F0->unk0 = 1;
    func_801B0E10();
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B1068);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B1178);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B11DC);

void func_801B1250(void) {
    s32 *unk8 = &D_801E93F0->unk8; // a D_801E93F0_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801E93F0->unk0 = 0;
    D_801E93E8->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B1270);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B137C);

void func_801B1574(void) {
    D_801E93DC->unk3E = (D_801E93DC->unk4A >> 9) << 7;
    D_801E93F8++;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B15A0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B169C);

void func_801B1700(void) {
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B1708);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B1760);

void func_801B17B8(void) {
    D_801E93F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B17D0);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B1828);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B189C);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B18EC);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B1930);

INCLUDE_ASM("asm/ovl/effect_208/nonmatchings/effect_208", func_801B1B20);
