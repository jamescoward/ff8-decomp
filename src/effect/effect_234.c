/**
 * @file effect_234.c
 * @brief Fart
 */
#include "common.h"
#include "effect/effect_234.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801C6708_FLAG_80 0x80

#define D_801C6708_VALUE_FF 0xFF

void func_801AE528(void);

void func_801AE2DC(void);

void func_801AC290(void);

void func_801AE8F8(void);

s32 func_801AD31C(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801C7544;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A008C);

static void func_801A00DC(void) {
    D_801C6664->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF708;
    s32 i;


    for (i = 0; i < D_801AF708_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C6708;

search:
    val = list[i];
    if (val == D_801C6708_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C6708_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C6708_VALUE_FF) {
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
    list = D_801C6708;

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

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801C6664->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C6664->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801C666C_Struct *p = D_801C666C;
    RECT *rect = D_801C72C8;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801C6664->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C6664->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A321C);

void func_801A3410(void) {
    D_801C6678_Struct *temp = D_801C6678;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801C6678_Struct *temp = D_801C6678;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A387C);

void func_801A3978(void) {
    D_801C6678_Struct *temp = D_801C6678;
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

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A39E8);

void func_801A3CD4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A3D50);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A3DD8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A410C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A42C4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A438C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A4708);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A47E0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A4870);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A4954);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A49A0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A49F0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A4A48);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A4AF0);

void func_801A4B2C(void) {
}

void func_801A4B34(void) {
}

void func_801A4B3C(void) {
}

void func_801A4B44(void) {
    D_801C667C += 4;
}

void func_801A4B5C(void) {
}

void func_801A4B64(void) {
}

void func_801A4B6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A4B74);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A4DCC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A4FB4);

void func_801A5110(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A5118);

void func_801A55B8(void) {
}

void func_801A55C0(void) {
}

void func_801A55C8(void) {
}

void func_801A55D0(void) {
}

void func_801A55D8(void) {
}

void func_801A55E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A55E8);

void func_801A564C(void) {
}

void func_801A5654(void) {
}

void func_801A565C(void) {
}

void func_801A5664(void) {
}

void func_801A566C(void) {
}

void func_801A5674(void) {
}

void func_801A567C(void) {
}

void func_801A5684(void) {
}

void func_801A568C(void) {
}

void func_801A5694(void) {
}

void func_801A569C(void) {
}

void func_801A56A4(void) {
}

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

void func_801A56EC(void) {
}

void func_801A56F4(void) {
}

void func_801A56FC(void) {
}

void func_801A5704(void) {
}

void func_801A570C(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A5714);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A5758);

void func_801A5960(void) {
}

void func_801A5968(void) {
}

void func_801A5970(void) {
}

void func_801A5978(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A5980);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A59C8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A5A10);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A5A98);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A5B7C);

void func_801A5C04(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A5C0C);

void func_801A64C8(void) {
}

void func_801A64D0(void) {
}

void func_801A64D8(void) {
}

void func_801A64E0(void) {
}

void func_801A64E8(void) {
}

void func_801A64F0(void) {
}

void func_801A64F8(void) {
}

void func_801A6500(void) {
}

void func_801A6508(void) {
}

void func_801A6510(void) {
}

void func_801A6518(void) {
}

void func_801A6520(void) {
}

void func_801A6528(void) {
}

void func_801A6530(void) {
}

void func_801A6538(void) {
}

void func_801A6540(void) {
}

void func_801A6548(void) {
}

void func_801A6550(void) {
}

void func_801A6558(void) {
}

void func_801A6560(void) {
}

void func_801A6568(void) {
}

void func_801A6570(void) {
}

void func_801A6578(void) {
}

void func_801A6580(void) {
}

void func_801A6588(void) {
}

void func_801A6590(void) {
}

void func_801A6598(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A65A0);

void func_801A6660(void) {
}

void func_801A6668(void) {
}

void func_801A6670(void) {
}

void func_801A6678(void) {
}

void func_801A6680(void) {
}

void func_801A6688(void) {
}

void func_801A6690(void) {
}

void func_801A6698(void) {
}

void func_801A66A0(void) {
}

void func_801A66A8(void) {
}

void func_801A66B0(void) {
}

void func_801A66B8(void) {
}

void func_801A66C0(void) {
}

void func_801A66C8(void) {
}

void func_801A66D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A66D8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A6714);

void func_801A67BC(void) {
}

void func_801A67C4(void) {
}

void func_801A67CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A67D4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A6890);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A6944);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A69FC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A6BD8);

void func_801A6F3C(void) {
}

void func_801A6F44(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A6F4C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A6FF8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A71B0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A765C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A76AC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7770);

void func_801A7924(void) {
    D_801C665C_Struct_Unk44 *unk44;

    unk44 = D_801C665C->unk44;
    unk44->unk0 = 0;
    D_801C667C = NULL;
    D_801C6660->unk3E = D_801C665C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A795C(void) {
    D_801C6660->unk3E = (D_801C6660->unk4A >> 8) << 7;
    D_801C667C++;
}

void func_801A7988(void) {

    D_801C667C = (s16 *)((u8 *)D_801C667C + D_801C667C[1]);
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A79A8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7A0C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7AD0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7C08);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7C84);

void func_801A7D2C(void) {
    D_801C665C->unk44->unk37 = 2;
    D_801C667C++;
}

void func_801A7D5C(void) {
    D_801C665C->unk44->unk37 = 3;
    D_801C6678->unkB6 = D_801C667C[1];
    D_801C667C += 2;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7D94);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7E34);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7E88);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7EDC);

void func_801A7F54(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C667C[1] < value) {
        D_801C667C += 3;
    } else {
        // The offset is in bytes.
        value = D_801C667C[2];
        D_801C667C = (s16 *)((u8 *)D_801C667C + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A7FB0);

void func_801A8044(void) {
    D_801C665C->unk44->unk34 = 0x7F80;
    D_801C667C++;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A806C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A813C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A81BC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A827C);

void func_801A8310(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8318);

void func_801A84D0(void) {
    D_801C667C++;
}

void func_801A84E8(void) {

    D_801C667C = (s16 *)((u8 *)D_801C667C + D_801C667C[1]);
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8508);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8570);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A85CC);

void func_801A860C(void) {
    D_801C667C += 2;
}

void func_801A8624(void) {
    D_801C667C += 2;
}

void func_801A863C(void) {
    s32 value = D_801C667C[2];

    ((D_801C666C_Struct *)((u8 *)D_801C666C + D_801C667C[1]))->unk14 = value;
    D_801C667C += 3;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8670);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A86D0);

void func_801A8730(void) {
    D_801C6678->unk12 = D_801C667C[1];
    D_801C667C += 2;
}

void func_801A8754(void) {
    D_801C6678->unk12 = D_801C667C[1] + D_801C6678->unk1B;
    D_801C667C += 2;
}

void func_801A8780(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C667C[1] < value) {
        D_801C667C += 3;
    } else {
        // The offset is in bytes.
        value = D_801C667C[2];
        D_801C667C = (s16 *)((u8 *)D_801C667C + value);
    }
}

void func_801A87DC(void) {
}

void func_801A87E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A87EC);

void func_801A8894(void) {
    D_801C667C++;
}

void func_801A88AC(void) {
    D_801C6674->unk6 = D_801C667C[1];
    D_801C667C += 2;
}

void func_801A88DC(void) {
    D_801C6678->unk48 = D_801C667C[1];
    D_801C667C += 2;
}

void func_801A8900(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8908);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8970);

void func_801A89D0(void) {
}

void func_801A89D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A89E0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8B20);

void func_801A8C14(void) {
    s16 *p = D_801C667C;
    s32 value = p[1];

    p += 2;
    D_801C667C = p;
    value <<= 16;
    D_801C6664->unk74 = D_801C6664->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8C44);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8D44);

void func_801A8DE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8DF0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A8E6C);

void func_801A9020(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9028);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A928C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A92D4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A933C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9378);

void func_801A9540(void) {
    D_801C7544 = 0;
}

void func_801A954C(void) {
    // The script holds a single byte at this position.
    D_801C6664->unkA2 = ((u8 *)D_801C667C)[2];
    D_801C667C += 2;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A957C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A95EC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A964C);

void func_801A96C4(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C667C++;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A96E8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A97A8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9844);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A98BC);

void func_801A991C(void) {
    D_801C667C += 2;
}

void func_801A9934(void) {
    D_801C667C += 3;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A994C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A99D8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9A4C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9B5C);

void func_801A9BD8(void) {
}

void func_801A9BE0(void) {
}

void func_801A9BE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9BF0);

static void func_801A9D00(void) {
    s32 value = D_801C6678->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C667C[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C6660->unk4A >> 12) {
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
        D_801C6678->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C6678->unk4A = value;
        break;
    jump:
        value = D_801C667C[2];
        D_801C667C = (s16 *)((u8 *)D_801C667C + value);
        return;
    skip:
        D_801C667C += 3;
        return;
    set_unk3E:
        D_801C6660->unk3E = D_801C6678->unkC8;
        return;
    }
    D_801C667C += 2;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9E1C);

void func_801A9EC8(void) {
    D_801C667C += 2;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9EE0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9F34);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801A9F88);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA010);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA07C);

void func_801AA0DC(void) {
}

void func_801AA0E4(void) {
    D_801C667C++;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA0FC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA170);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA1F0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA644);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA73C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA7BC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA85C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA8AC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AA9BC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AAACC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AAB88);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AAC30);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AACD8);

void func_801AAD6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AAD74);

void func_801AADEC(void) {
}

void func_801AADF4(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AADFC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AAE44);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AAF3C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AB038);

void func_801AB11C(void) {
}

void func_801AB124(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AB12C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AB300);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AB51C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AB564);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AB6B4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AB7D8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AB8B8);

void func_801AB96C(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AB974);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ABB2C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ABBA8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ABC50);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ABD04);

void func_801ABD60(void) {
    s32 value = D_801C667C[1];

    D_801C667C++;
    D_801C6678->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ABD84);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ABF94);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ABFD4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC084);

void func_801AC0CC(void) {
}

void func_801AC0D4(void) {
    s32 index = D_801C665C->unkF0;

    D_801C6678->unkC[index] = 0;
    D_801C6678->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC100);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC180);

void func_801AC288(void) {
}

void func_801AC290(void) {
    func_801A17B8(D_801C667C[1]);
    D_801C6678->unk1E = 1;
    D_801C667C += 2;
}

void func_801AC2E4(void) {
    func_801AC290();
    D_801C6678->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC310);

void func_801AC358(void) {
    func_801AC290();
    D_801C6678->unk1E = D_801C6660->unk4A >> 12;
}

void func_801AC390(void) {
    func_801AC290();
    D_801C6678->unk1E = 9;
}

void func_801AC3BC(void) {
    func_801AC290();
    D_801C6678->unk1C = 5;
}

void func_801AC3E8(void) {
    func_801AC290();
    D_801C6678->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC414);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC454);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC4B4);

void func_801AC4F8(void) {
    D_801C6678->unkCA |= D_801C6678_STRUCT_UNKCA_FLAG_8000;
    D_801C667C++;
}

void func_801AC520(void) {
    D_801C6678->unkCA &= ~D_801C6678_STRUCT_UNKCA_FLAG_8000;
    D_801C667C++;
}

void func_801AC548(void) {
    func_801A10EC(D_801C6660->unk42);
    D_801C667C++;
}

void func_801AC584(void) {
    func_801A10EC(D_801C6660->unk42);
    D_801C667C++;
}

void func_801AC5C0(void) {
    func_801A114C(D_801C6660->unk42);
    D_801C667C++;
}

void func_801AC5FC(void) {
    D_801C6678->unkCA = D_801C667C[1];
    D_801C667C += 2;
}

void func_801AC620(void) {
}

void func_801AC628(void) {
}

void func_801AC630(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC638);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC6E4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC7C4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC850);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AC974);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ACA50);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ACAE4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ACB2C);

void func_801ACCA4(void) {
}

void func_801ACCAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ACCB4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ACD9C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ACE64);

void func_801ACEF0(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ACEF8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ACF64);

static void func_801AD0B0(s32 arg0) {
    func_801AD31C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD0D0);

void func_801AD140(void) {
    D_801C667C += 4;
}

void func_801AD158(void) {
    D_801C667C += 3;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD170);

void func_801AD188(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD190);

void func_801AD238(void) {
    D_801C6678->unk92 = D_801C667C[1];
    D_801C6678->unk9A = D_801C667C[2];
    D_801C667C += 3;
}

void func_801AD268(void) {
}

void func_801AD270(void) {
}

void func_801AD278(void) {
}

void func_801AD280(void) {
}

void func_801AD288(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD290);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD31C);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD3BC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD440);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD514);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD5CC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD680);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD754);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD834);

void func_801AD8C4(void) {
    D_801C667C += 2;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD8DC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AD9D4);

void func_801ADA90(void) {
    s32 value = D_801C667C[1];

    D_801C667C += 2;
    D_801C6678->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ADAB4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ADBF8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ADCD4);

void func_801ADDA0(void) {
}

void func_801ADDA8(void) {
}

void func_801ADDB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ADDB8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ADE40);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801ADF5C);

void func_801AE2CC(void) {
}

void func_801AE2D4(void) {
}

void func_801AE2DC(void) {
    D_801C6678->unkBC = NULL;
    D_801C6678->unkCC &= 0x2FFFFFF;
    D_801C6678->unkD8 = func_801A16FC(D_801C667C[1]);
    func_801A1188(1);
    D_801C667C += 2;
}

void func_801AE358(void) {
    func_801AE2DC();
    D_801C6678->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE384);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE3CC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE464);

void func_801AE4EC(void) {
    D_801C6678->unkBC = D_801C667C + 1;
    D_801C667C += 4;
}

void func_801AE510(void) {
}

void func_801AE518(void) {
}

void func_801AE520(void) {
}

void func_801AE528(void) {
    D_801C6678_Struct *temp;

    D_801C6678->unkB8 = D_801C667C[1];
    func_801A1188(2);
    temp = D_801C6678;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C667C += 2;
}

void func_801AE590(void) {
    func_801AE528();
    D_801C6678->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE5BC);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE634);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE6FC);

void func_801AE7C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE7D0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE810);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE878);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE8E0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AE8F8);

void func_801AEB24(void) {
    D_801C6674->unk0 = 1;
    func_801AE8F8();
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AEB50);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AEC60);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AECC4);

void func_801AED38(void) {
    s32 *unk8 = &D_801C6674->unk8; // a D_801C6674_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C6674->unk0 = 0;
    D_801C666C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AED58);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AEE64);

void func_801AF05C(void) {
    D_801C6660->unk3E = (D_801C6660->unk4A >> 9) << 7;
    D_801C667C++;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF088);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF184);

void func_801AF1E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF1F0);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF248);

void func_801AF2A0(void) {
    D_801C667C += 2;
}

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF2B8);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF310);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF384);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF3D4);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF418);

INCLUDE_ASM("asm/ovl/effect_234/nonmatchings/effect_234", func_801AF608);
