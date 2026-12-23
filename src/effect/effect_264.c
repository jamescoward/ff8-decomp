#include "common.h"
#include "effect/effect_264.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801DBDC8_FLAG_80 0x80

#define D_801DBDC8_VALUE_FF 0xFF

void func_801B2214(void);

void func_801B1FC8(void);

void func_801AFF7C(void);

void func_801B2888(void);

s32 func_801B1008(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801DCC04;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A008C);

static void func_801A00DC(void) {
    D_801DBD24->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B3788;
    s32 i;


    for (i = 0; i < D_801B3788_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801DBDC8;

search:
    val = list[i];
    if (val == D_801DBDC8_VALUE_FF) {
        return;
    }
    if ((val & ~D_801DBDC8_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801DBDC8_VALUE_FF) {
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
    list = D_801DBDC8;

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

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801DBD24->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801DBD24->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801DBD2C_Struct *p = D_801DBD2C;
    RECT *rect = D_801DC988;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801DBD24->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801DBD24->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A321C);

void func_801A3410(void) {
    D_801DBD38_Struct *temp = D_801DBD38;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801DBD38_Struct *temp = D_801DBD38;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A387C);

void func_801A3978(void) {
    D_801DBD38_Struct *temp = D_801DBD38;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A39A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A39A8);

void func_801A3BA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A3BAC);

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

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A3D34);

void func_801A4020(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A409C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4124);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4458);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4610);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A46D8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4A54);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4B2C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4BBC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4CA0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4CEC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4D3C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4D94);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4E3C);

void func_801A4E78(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4E80);

void func_801A4F08(void) {
}

void func_801A4F10(void) {
    D_801DBD3C += 4;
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

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A4F50);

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

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A5420);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A5484);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A58D4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A591C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A62A8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A62FC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A6368);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A661C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A6950);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A6A24);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A6AD8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A6C98);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A6DF0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A71C8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A74B4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A77E0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A79D4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A7CFC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A814C);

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

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A8598);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A85DC);

void func_801A87E4(void) {
}

void func_801A87EC(void) {
}

void func_801A87F4(void) {
}

void func_801A87FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A8804);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A884C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A8894);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A891C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A8A00);

void func_801A8A88(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A8A90);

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

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A9384);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A9548);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A971C);

void func_801A9910(void) {
}

void func_801A9918(void) {
}

void func_801A9920(void) {
}

void func_801A9928(void) {
}

void func_801A9930(void) {
}

void func_801A9938(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A9940);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A9AD8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A9CB8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801A9E9C);

void func_801AA0C8(void) {
}

void func_801AA0D0(void) {
}

void func_801AA0D8(void) {
}

void func_801AA0E0(void) {
}

void func_801AA0E8(void) {
}

void func_801AA0F0(void) {
}

void func_801AA0F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AA100);

void func_801AA1C0(void) {
}

void func_801AA1C8(void) {
}

void func_801AA1D0(void) {
}

void func_801AA1D8(void) {
}

void func_801AA1E0(void) {
}

void func_801AA1E8(void) {
}

void func_801AA1F0(void) {
}

void func_801AA1F8(void) {
}

void func_801AA200(void) {
}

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

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AA238);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AA274);

void func_801AA31C(void) {
}

void func_801AA324(void) {
}

void func_801AA32C(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AA334);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AA3F0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AA4A4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AA55C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AA738);

void func_801AAA9C(void) {
}

void func_801AAAA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AAAAC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AAB58);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AAD10);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB1BC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB20C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB2D0);

void func_801AB484(void) {
    D_801DBD1C_Struct_Unk44 *unk44;

    unk44 = D_801DBD1C->unk44;
    unk44->unk0 = 0;
    D_801DBD3C = NULL;
    D_801DBD20->unk3E = D_801DBD1C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801AB4BC(void) {
    D_801DBD20->unk3E = (D_801DBD20->unk4A >> 8) << 7;
    D_801DBD3C++;
}

void func_801AB4E8(void) {

    D_801DBD3C = (s16 *)((u8 *)D_801DBD3C + D_801DBD3C[1]);
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB508);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB56C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB630);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB768);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB7E4);

void func_801AB88C(void) {
    D_801DBD1C->unk44->unk37 = 2;
    D_801DBD3C++;
}

void func_801AB8BC(void) {
    D_801DBD1C->unk44->unk37 = 3;
    D_801DBD38->unkB6 = D_801DBD3C[1];
    D_801DBD3C += 2;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB8F4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB994);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AB9E8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ABA3C);

void func_801ABAB4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DBD3C[1] < value) {
        D_801DBD3C += 3;
    } else {
        // The offset is in bytes.
        value = D_801DBD3C[2];
        D_801DBD3C = (s16 *)((u8 *)D_801DBD3C + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ABB10);

void func_801ABBA4(void) {
    D_801DBD1C->unk44->unk34 = 0x7F80;
    D_801DBD3C++;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ABBCC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ABC9C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ABD1C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ABDDC);

void func_801ABE70(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ABE78);

void func_801AC170(void) {
    D_801DBD3C++;
}

void func_801AC188(void) {

    D_801DBD3C = (s16 *)((u8 *)D_801DBD3C + D_801DBD3C[1]);
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC1A8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC210);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC26C);

void func_801AC2AC(void) {
    D_801DBD3C += 2;
}

void func_801AC2C4(void) {
    D_801DBD3C += 2;
}

void func_801AC2DC(void) {
    s32 value = D_801DBD3C[2];

    ((D_801DBD2C_Struct *)((u8 *)D_801DBD2C + D_801DBD3C[1]))->unk14 = value;
    D_801DBD3C += 3;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC310);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC370);

void func_801AC3D0(void) {
    D_801DBD38->unk12 = D_801DBD3C[1];
    D_801DBD3C += 2;
}

void func_801AC3F4(void) {
    D_801DBD38->unk12 = D_801DBD3C[1] + D_801DBD38->unk1B;
    D_801DBD3C += 2;
}

void func_801AC420(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DBD3C[1] < value) {
        D_801DBD3C += 3;
    } else {
        // The offset is in bytes.
        value = D_801DBD3C[2];
        D_801DBD3C = (s16 *)((u8 *)D_801DBD3C + value);
    }
}

void func_801AC47C(void) {
}

void func_801AC484(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC48C);

void func_801AC534(void) {
    D_801DBD3C++;
}

void func_801AC54C(void) {
    D_801DBD34->unk6 = D_801DBD3C[1];
    D_801DBD3C += 2;
}

void func_801AC57C(void) {
    D_801DBD38->unk48 = D_801DBD3C[1];
    D_801DBD3C += 2;
}

void func_801AC5A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC5A8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC610);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC670);

void func_801AC6C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC6CC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC80C);

void func_801AC900(void) {
    s16 *p = D_801DBD3C;
    s32 value = p[1];

    p += 2;
    D_801DBD3C = p;
    value <<= 16;
    D_801DBD24->unk74 = D_801DBD24->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AC930);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ACA30);

void func_801ACAD4(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ACADC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ACB58);

void func_801ACD0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ACD14);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ACF78);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ACFC0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD028);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD064);

void func_801AD22C(void) {
    D_801DCC04 = 0;
}

void func_801AD238(void) {
    // The script holds a single byte at this position.
    D_801DBD24->unkA2 = ((u8 *)D_801DBD3C)[2];
    D_801DBD3C += 2;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD268);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD2D8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD338);

void func_801AD3B0(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801DBD3C++;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD3D4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD494);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD530);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD5A8);

void func_801AD608(void) {
    D_801DBD3C += 2;
}

void func_801AD620(void) {
    D_801DBD3C += 3;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD638);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD6C4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD738);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD848);

void func_801AD8C4(void) {
}

void func_801AD8CC(void) {
}

void func_801AD8D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AD8DC);

static void func_801AD9EC(void) {
    s32 value = D_801DBD38->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801DBD3C[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801DBD20->unk4A >> 12) {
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
        D_801DBD38->unk4A = value;
        break;
    default:
        value |= mask;
        D_801DBD38->unk4A = value;
        break;
    jump:
        value = D_801DBD3C[2];
        D_801DBD3C = (s16 *)((u8 *)D_801DBD3C + value);
        return;
    skip:
        D_801DBD3C += 3;
        return;
    set_unk3E:
        D_801DBD20->unk3E = D_801DBD38->unkC8;
        return;
    }
    D_801DBD3C += 2;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ADB08);

void func_801ADBB4(void) {
    D_801DBD3C += 2;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ADBCC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ADC20);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ADC74);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ADCFC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ADD68);

void func_801ADDC8(void) {
}

void func_801ADDD0(void) {
    D_801DBD3C++;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ADDE8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ADE5C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801ADEDC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE330);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE428);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE4A8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE548);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE598);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE6A8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE7B8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE874);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE91C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AE9C4);

void func_801AEA58(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AEA60);

void func_801AEAD8(void) {
}

void func_801AEAE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AEAE8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AEB30);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AEC28);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AED24);

void func_801AEE08(void) {
}

void func_801AEE10(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AEE18);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AEFEC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF208);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF250);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF3A0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF4C4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF5A4);

void func_801AF658(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF660);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF818);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF894);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF93C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AF9F0);

void func_801AFA4C(void) {
    s32 value = D_801DBD3C[1];

    D_801DBD3C++;
    D_801DBD38->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AFA70);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AFC80);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AFCC0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AFD70);

void func_801AFDB8(void) {
}

void func_801AFDC0(void) {
    s32 index = D_801DBD1C->unkF0;

    D_801DBD38->unkC[index] = 0;
    D_801DBD38->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AFDEC);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AFE6C);

void func_801AFF74(void) {
}

void func_801AFF7C(void) {
    func_801A17B8(D_801DBD3C[1]);
    D_801DBD38->unk1E = 1;
    D_801DBD3C += 2;
}

void func_801AFFD0(void) {
    func_801AFF7C();
    D_801DBD38->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801AFFFC);

void func_801B0044(void) {
    func_801AFF7C();
    D_801DBD38->unk1E = D_801DBD20->unk4A >> 12;
}

void func_801B007C(void) {
    func_801AFF7C();
    D_801DBD38->unk1E = 9;
}

void func_801B00A8(void) {
    func_801AFF7C();
    D_801DBD38->unk1C = 5;
}

void func_801B00D4(void) {
    func_801AFF7C();
    D_801DBD38->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0100);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0140);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B01A0);

void func_801B01E4(void) {
    D_801DBD38->unkCA |= D_801DBD38_STRUCT_UNKCA_FLAG_8000;
    D_801DBD3C++;
}

void func_801B020C(void) {
    D_801DBD38->unkCA &= ~D_801DBD38_STRUCT_UNKCA_FLAG_8000;
    D_801DBD3C++;
}

void func_801B0234(void) {
    func_801A10EC(D_801DBD20->unk42);
    D_801DBD3C++;
}

void func_801B0270(void) {
    func_801A10EC(D_801DBD20->unk42);
    D_801DBD3C++;
}

void func_801B02AC(void) {
    func_801A114C(D_801DBD20->unk42);
    D_801DBD3C++;
}

void func_801B02E8(void) {
    D_801DBD38->unkCA = D_801DBD3C[1];
    D_801DBD3C += 2;
}

void func_801B030C(void) {
}

void func_801B0314(void) {
}

void func_801B031C(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0324);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B03D0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B04B0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B053C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0660);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B073C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B07D0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0818);

void func_801B0990(void) {
}

void func_801B0998(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B09A0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0A88);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0B50);

void func_801B0BDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0BE4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0C50);

static void func_801B0D9C(s32 arg0) {
    func_801B1008(arg0);
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0DBC);

void func_801B0E2C(void) {
    D_801DBD3C += 4;
}

void func_801B0E44(void) {
    D_801DBD3C += 3;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0E5C);

void func_801B0E74(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0E7C);

void func_801B0F24(void) {
    D_801DBD38->unk92 = D_801DBD3C[1];
    D_801DBD38->unk9A = D_801DBD3C[2];
    D_801DBD3C += 3;
}

void func_801B0F54(void) {
}

void func_801B0F5C(void) {
}

void func_801B0F64(void) {
}

void func_801B0F6C(void) {
}

void func_801B0F74(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B0F7C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B1008);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B10A8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B112C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B1200);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B12B8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B136C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B1440);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B1520);

void func_801B15B0(void) {
    D_801DBD3C += 2;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B15C8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B16C0);

void func_801B177C(void) {
    s32 value = D_801DBD3C[1];

    D_801DBD3C += 2;
    D_801DBD38->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B17A0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B18E4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B19C0);

void func_801B1A8C(void) {
}

void func_801B1A94(void) {
}

void func_801B1A9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B1AA4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B1B2C);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B1C48);

void func_801B1FB8(void) {
}

void func_801B1FC0(void) {
}

void func_801B1FC8(void) {
    D_801DBD38->unkBC = NULL;
    D_801DBD38->unkCC &= 0x2FFFFFF;
    D_801DBD38->unkD8 = func_801A16FC(D_801DBD3C[1]);
    func_801A1188(1);
    D_801DBD3C += 2;
}

void func_801B2044(void) {
    func_801B1FC8();
    D_801DBD38->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2070);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B20B8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2150);

void func_801B21D8(void) {
    D_801DBD38->unkBC = D_801DBD3C + 1;
    D_801DBD3C += 4;
}

void func_801B21FC(void) {
}

void func_801B2204(void) {
}

void func_801B220C(void) {
}

void func_801B2214(void) {
    D_801DBD38_Struct *temp;

    D_801DBD38->unkB8 = D_801DBD3C[1];
    func_801A1188(2);
    temp = D_801DBD38;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801DBD3C += 2;
}

void func_801B227C(void) {
    func_801B2214();
    D_801DBD38->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B22A8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2320);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B23E8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B24B4);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2760);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B27A0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2808);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2870);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2888);

void func_801B2AB4(void) {
    D_801DBD34->unk0 = 1;
    func_801B2888();
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2AE0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2BF0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2C54);

void func_801B2CC8(void) {
    s32 *unk8 = &D_801DBD34->unk8; // a D_801DBD34_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801DBD34->unk0 = 0;
    D_801DBD2C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2CE8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B2DF4);

void func_801B2FEC(void) {
    D_801DBD20->unk3E = (D_801DBD20->unk4A >> 9) << 7;
    D_801DBD3C++;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B3018);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B3114);

void func_801B3178(void) {
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B3180);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B31D8);

void func_801B3230(void) {
    D_801DBD3C += 2;
}

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B3248);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B32A0);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B3314);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B3364);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B33A8);

INCLUDE_ASM("asm/ovl/effect_264/nonmatchings/effect_264", func_801B3598);
