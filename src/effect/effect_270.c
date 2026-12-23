/**
 * @file effect_270.c
 * @brief Ultima Weapon Death
 */
#include "common.h"
#include "effect/effect_270.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801DC790_FLAG_80 0x80

#define D_801DC790_VALUE_FF 0xFF

void func_801B20D4(void);

void func_801B1E88(void);

void func_801AFE3C(void);

void func_801B24A4(void);

s32 func_801B0EC8(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801DD5CC;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A008C);

static void func_801A00DC(void) {
    D_801DC6EC->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B33AC;
    s32 i;


    for (i = 0; i < D_801B33AC_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801DC790;

search:
    val = list[i];
    if (val == D_801DC790_VALUE_FF) {
        return;
    }
    if ((val & ~D_801DC790_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801DC790_VALUE_FF) {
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
    list = D_801DC790;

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

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801DC6EC->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801DC6EC->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801DC6F4_Struct *p = D_801DC6F4;
    RECT *rect = D_801DD350;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801DC6EC->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801DC6EC->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A321C);

void func_801A3410(void) {
    D_801DC700_Struct *temp = D_801DC700;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801DC700_Struct *temp = D_801DC700;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A387C);

void func_801A3978(void) {
    D_801DC700_Struct *temp = D_801DC700;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A39A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A39A8);

void func_801A3BA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A3BAC);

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

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A3D34);

void func_801A4020(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A409C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4124);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4458);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4610);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A46D8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4A54);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4B2C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4BBC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4CA0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4CEC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4D3C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4D94);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4E3C);

void func_801A4E78(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4E80);

void func_801A4F08(void) {
}

void func_801A4F10(void) {
    D_801DC704 += 4;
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

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A4F50);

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

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A5420);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A5484);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A58D4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A591C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A62A8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A62FC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A6368);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A661C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A6950);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A6A24);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A6AD8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A6C98);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A6DF0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A71C8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A74B4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A77E0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A79D4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A7CFC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A814C);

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

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A8598);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A85DC);

void func_801A87E4(void) {
}

void func_801A87EC(void) {
}

void func_801A87F4(void) {
}

void func_801A87FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A8804);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A884C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A8894);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A891C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A8A00);

void func_801A8A88(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A8A90);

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

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A9384);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A9548);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A971C);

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

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A9940);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A9AD8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A9CB8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801A9E9C);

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

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AA100);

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

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AA238);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AA274);

void func_801AA31C(void) {
}

void func_801AA324(void) {
}

void func_801AA32C(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AA334);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AA3F0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AA4A4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AA55C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AA738);

void func_801AAA9C(void) {
}

void func_801AAAA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AAAAC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AAB58);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AAD10);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB1BC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB20C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB2D0);

void func_801AB484(void) {
    D_801DC6E4_Struct_Unk44 *unk44;

    unk44 = D_801DC6E4->unk44;
    unk44->unk0 = 0;
    D_801DC704 = NULL;
    D_801DC6E8->unk3E = D_801DC6E4->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801AB4BC(void) {
    D_801DC6E8->unk3E = (D_801DC6E8->unk4A >> 8) << 7;
    D_801DC704++;
}

void func_801AB4E8(void) {

    D_801DC704 = (s16 *)((u8 *)D_801DC704 + D_801DC704[1]);
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB508);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB56C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB630);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB768);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB7E4);

void func_801AB88C(void) {
    D_801DC6E4->unk44->unk37 = 2;
    D_801DC704++;
}

void func_801AB8BC(void) {
    D_801DC6E4->unk44->unk37 = 3;
    D_801DC700->unkB6 = D_801DC704[1];
    D_801DC704 += 2;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB8F4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB994);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AB9E8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ABA3C);

void func_801ABAB4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DC704[1] < value) {
        D_801DC704 += 3;
    } else {
        // The offset is in bytes.
        value = D_801DC704[2];
        D_801DC704 = (s16 *)((u8 *)D_801DC704 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ABB10);

void func_801ABBA4(void) {
    D_801DC6E4->unk44->unk34 = 0x7F80;
    D_801DC704++;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ABBCC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ABC9C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ABD1C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ABDDC);

void func_801ABE70(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ABE78);

void func_801AC030(void) {
    D_801DC704++;
}

void func_801AC048(void) {

    D_801DC704 = (s16 *)((u8 *)D_801DC704 + D_801DC704[1]);
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC068);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC0D0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC12C);

void func_801AC16C(void) {
    D_801DC704 += 2;
}

void func_801AC184(void) {
    D_801DC704 += 2;
}

void func_801AC19C(void) {
    s32 value = D_801DC704[2];

    ((D_801DC6F4_Struct *)((u8 *)D_801DC6F4 + D_801DC704[1]))->unk14 = value;
    D_801DC704 += 3;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC1D0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC230);

void func_801AC290(void) {
    D_801DC700->unk12 = D_801DC704[1];
    D_801DC704 += 2;
}

void func_801AC2B4(void) {
    D_801DC700->unk12 = D_801DC704[1] + D_801DC700->unk1B;
    D_801DC704 += 2;
}

void func_801AC2E0(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801DC704[1] < value) {
        D_801DC704 += 3;
    } else {
        // The offset is in bytes.
        value = D_801DC704[2];
        D_801DC704 = (s16 *)((u8 *)D_801DC704 + value);
    }
}

void func_801AC33C(void) {
}

void func_801AC344(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC34C);

void func_801AC3F4(void) {
    D_801DC704++;
}

void func_801AC40C(void) {
    D_801DC6FC->unk6 = D_801DC704[1];
    D_801DC704 += 2;
}

void func_801AC43C(void) {
    D_801DC700->unk48 = D_801DC704[1];
    D_801DC704 += 2;
}

void func_801AC460(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC468);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC4D0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC530);

void func_801AC584(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC58C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC6CC);

void func_801AC7C0(void) {
    s16 *p = D_801DC704;
    s32 value = p[1];

    p += 2;
    D_801DC704 = p;
    value <<= 16;
    D_801DC6EC->unk74 = D_801DC6EC->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC7F0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC8F0);

void func_801AC994(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AC99C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ACA18);

void func_801ACBCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ACBD4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ACE38);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ACE80);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ACEE8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ACF24);

void func_801AD0EC(void) {
    D_801DD5CC = 0;
}

void func_801AD0F8(void) {
    // The script holds a single byte at this position.
    D_801DC6EC->unkA2 = ((u8 *)D_801DC704)[2];
    D_801DC704 += 2;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD128);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD198);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD1F8);

void func_801AD270(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801DC704++;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD294);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD354);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD3F0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD468);

void func_801AD4C8(void) {
    D_801DC704 += 2;
}

void func_801AD4E0(void) {
    D_801DC704 += 3;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD4F8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD584);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD5F8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD708);

void func_801AD784(void) {
}

void func_801AD78C(void) {
}

void func_801AD794(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD79C);

static void func_801AD8AC(void) {
    s32 value = D_801DC700->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801DC704[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801DC6E8->unk4A >> 12) {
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
        D_801DC700->unk4A = value;
        break;
    default:
        value |= mask;
        D_801DC700->unk4A = value;
        break;
    jump:
        value = D_801DC704[2];
        D_801DC704 = (s16 *)((u8 *)D_801DC704 + value);
        return;
    skip:
        D_801DC704 += 3;
        return;
    set_unk3E:
        D_801DC6E8->unk3E = D_801DC700->unkC8;
        return;
    }
    D_801DC704 += 2;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AD9C8);

void func_801ADA74(void) {
    D_801DC704 += 2;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ADA8C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ADAE0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ADB34);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ADBBC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ADC28);

void func_801ADC88(void) {
}

void func_801ADC90(void) {
    D_801DC704++;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ADCA8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ADD1C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801ADD9C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE1F0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE2E8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE368);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE408);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE458);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE568);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE678);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE734);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE7DC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE884);

void func_801AE918(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE920);

void func_801AE998(void) {
}

void func_801AE9A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE9A8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AE9F0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AEAE8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AEBE4);

void func_801AECC8(void) {
}

void func_801AECD0(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AECD8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AEEAC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF0C8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF110);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF260);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF384);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF464);

void func_801AF518(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF520);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF6D8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF754);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF7FC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF8B0);

void func_801AF90C(void) {
    s32 value = D_801DC704[1];

    D_801DC704++;
    D_801DC700->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AF930);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AFB40);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AFB80);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AFC30);

void func_801AFC78(void) {
}

void func_801AFC80(void) {
    s32 index = D_801DC6E4->unkF0;

    D_801DC700->unkC[index] = 0;
    D_801DC700->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AFCAC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AFD2C);

void func_801AFE34(void) {
}

void func_801AFE3C(void) {
    func_801A17B8(D_801DC704[1]);
    D_801DC700->unk1E = 1;
    D_801DC704 += 2;
}

void func_801AFE90(void) {
    func_801AFE3C();
    D_801DC700->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AFEBC);

void func_801AFF04(void) {
    func_801AFE3C();
    D_801DC700->unk1E = D_801DC6E8->unk4A >> 12;
}

void func_801AFF3C(void) {
    func_801AFE3C();
    D_801DC700->unk1E = 9;
}

void func_801AFF68(void) {
    func_801AFE3C();
    D_801DC700->unk1C = 5;
}

void func_801AFF94(void) {
    func_801AFE3C();
    D_801DC700->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801AFFC0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0000);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0060);

void func_801B00A4(void) {
    D_801DC700->unkCA |= D_801DC700_STRUCT_UNKCA_FLAG_8000;
    D_801DC704++;
}

void func_801B00CC(void) {
    D_801DC700->unkCA &= ~D_801DC700_STRUCT_UNKCA_FLAG_8000;
    D_801DC704++;
}

void func_801B00F4(void) {
    func_801A10EC(D_801DC6E8->unk42);
    D_801DC704++;
}

void func_801B0130(void) {
    func_801A10EC(D_801DC6E8->unk42);
    D_801DC704++;
}

void func_801B016C(void) {
    func_801A114C(D_801DC6E8->unk42);
    D_801DC704++;
}

void func_801B01A8(void) {
    D_801DC700->unkCA = D_801DC704[1];
    D_801DC704 += 2;
}

void func_801B01CC(void) {
}

void func_801B01D4(void) {
}

void func_801B01DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B01E4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0290);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0370);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B03FC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0520);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B05FC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0690);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B06D8);

void func_801B0850(void) {
}

void func_801B0858(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0860);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0948);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0A10);

void func_801B0A9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0AA4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0B10);

static void func_801B0C5C(s32 arg0) {
    func_801B0EC8(arg0);
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0C7C);

void func_801B0CEC(void) {
    D_801DC704 += 4;
}

void func_801B0D04(void) {
    D_801DC704 += 3;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0D1C);

void func_801B0D34(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0D3C);

void func_801B0DE4(void) {
    D_801DC700->unk92 = D_801DC704[1];
    D_801DC700->unk9A = D_801DC704[2];
    D_801DC704 += 3;
}

void func_801B0E14(void) {
}

void func_801B0E1C(void) {
}

void func_801B0E24(void) {
}

void func_801B0E2C(void) {
}

void func_801B0E34(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0E3C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0EC8);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0F68);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B0FEC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B10C0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1178);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B122C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1300);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B13E0);

void func_801B1470(void) {
    D_801DC704 += 2;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1488);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1580);

void func_801B163C(void) {
    s32 value = D_801DC704[1];

    D_801DC704 += 2;
    D_801DC700->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1660);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B17A4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1880);

void func_801B194C(void) {
}

void func_801B1954(void) {
}

void func_801B195C(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1964);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B19EC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1B08);

void func_801B1E78(void) {
}

void func_801B1E80(void) {
}

void func_801B1E88(void) {
    D_801DC700->unkBC = NULL;
    D_801DC700->unkCC &= 0x2FFFFFF;
    D_801DC700->unkD8 = func_801A16FC(D_801DC704[1]);
    func_801A1188(1);
    D_801DC704 += 2;
}

void func_801B1F04(void) {
    func_801B1E88();
    D_801DC700->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1F30);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B1F78);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2010);

void func_801B2098(void) {
    D_801DC700->unkBC = D_801DC704 + 1;
    D_801DC704 += 4;
}

void func_801B20BC(void) {
}

void func_801B20C4(void) {
}

void func_801B20CC(void) {
}

void func_801B20D4(void) {
    D_801DC700_Struct *temp;

    D_801DC700->unkB8 = D_801DC704[1];
    func_801A1188(2);
    temp = D_801DC700;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801DC704 += 2;
}

void func_801B213C(void) {
    func_801B20D4();
    D_801DC700->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2168);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B21E0);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B22A8);

void func_801B2374(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B237C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B23BC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2424);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B248C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B24A4);

void func_801B26D0(void) {
    D_801DC6FC->unk0 = 1;
    func_801B24A4();
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B26FC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B280C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2870);

void func_801B28E4(void) {
    s32 *unk8 = &D_801DC6FC->unk8; // a D_801DC6FC_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801DC6FC->unk0 = 0;
    D_801DC6F4->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2904);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2A10);

void func_801B2C08(void) {
    D_801DC6E8->unk3E = (D_801DC6E8->unk4A >> 9) << 7;
    D_801DC704++;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2C34);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2D30);

void func_801B2D94(void) {
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2D9C);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2DF4);

void func_801B2E4C(void) {
    D_801DC704 += 2;
}

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2E64);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2EBC);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2F30);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2F80);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B2FC4);

INCLUDE_ASM("asm/ovl/effect_270/nonmatchings/effect_270", func_801B31B4);
