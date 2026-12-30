#define STAGE_D_800EF7F0 0
#define STAGE_OWN_FUNC_8013E000
#define STAGE_OWN_FUNC_8013E540

#include "stage/stage_code_decl.h"
#include "stage/stage_137.h"
#include "psxsdk/libc.h"

#define D_8013EF24_COUNT 10

static void func_8013E550(s32 *arg0, s32 arg1);
static void func_8013E688(s32 arg0);
static void func_8013E880(void);

extern CVECTOR *D_8013EEAC[D_8013EF24_COUNT];
extern CVECTOR *D_8013EED4[D_8013EF24_COUNT];
extern u16 *D_8013EEFC[D_8013EF24_COUNT];
extern u16 D_8013EF24[D_8013EF24_COUNT];
extern u8 *D_8013EF38[D_8013EF24_COUNT];
extern s32 D_8013EF68;
extern s32 D_8013EF6C;
extern s32 D_8013EF70;
extern s32 D_8013EF98;
extern s32 D_8013EF9C;
extern s32 D_8013EFA0;
extern s32 D_8013EFA4;
extern s32 D_8013EFA8;
extern s32 D_8013EFAC;
extern s32 D_8013EFB0;
extern s32 D_8013EFB4;
extern s32 D_8013EFD8;

void *func_8013E000(s32 arg0) {
    func_8013E540_arg0 *node;

    switch (arg0) {
    case 0:
        func_8013E0BC(&D_8013F37C);
        func_800B91B4((s32)((u8 *)&D_8013F37C + 0x8000));
        D_8013EFD8 = 0;
        return NULL;
    case 1:
        func_8013E2BC(&D_8013F37C);
        return NULL;
    case 2:
        func_800B2A00(&D_8013E5C8, &D_8013E5B8, sizeof(D_8013E5B8), 1);
        node = func_800B2A84(&D_8013E5C8, func_8013E540);
        node->unkC = 0;
        func_8013E270(D_8013E5D8);
        return &D_8013E5C8;
    }
    // Any other value returns whatever $v0 holds; the caller that passes 3 ignores it.
}

#include "stage/stage_code.h"

static void func_8013E550(s32 *arg0, s32 arg1) {
    s32 *offsets;
    s16 *data;
    s32 count;
    s32 groups;
    s32 points;
    s32 i;
    s32 j;
    s32 k;

    offsets = arg0;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0 + *offsets++);
        groups = *data++;
        for (j = 0; j < groups; j++) {
            data++;
            points = *data++;
            for (k = 0; k < points; k++) {
                if (data[1] > 0) {
                    data[1] -= (rsin(arg1 + (ratan2(data[0], data[2]) << 10)) + ONE) * 4 >> 12;
                }
                data += 3;
            }
        }
    }
}

static void func_8013E688(s32 arg0) {
    s32 level;

    D_800EF7F0 = 0;
    if (arg0 != 0 || D_8013EF9C == 0) {
        D_8013EF98 = (u32)func_80023D04() % 30 + 30;
        D_8013EF9C = (u32)func_80023D04() % 30 + 90;
        D_8013EFA0 = D_8013EF9C - 60;
        D_8013EFA4 = (u32)func_80023D04() % 768 + 256;
        if (rand() < 16384) {
            D_8013EFA4 = -D_8013EFA4;
        }
    } else if (D_8013EF98 != 0) {
        D_8013EF98--;
    } else {
        if (D_8013EF9C > 60) {
            level = ((D_8013EF9C - 60) << 12) / D_8013EFA0;
            level = ONE - rsin(rsin(level / 4) / 4);
        } else if (D_8013EF9C > 30) {
            level = ONE;
        } else {
            level = (D_8013EF9C << 12) / 30;
            level = ONE - rsin(level / 4 + 1024);
        }
        D_800EF7F0 = (D_8013EFA4 * level) >> 12;
        D_8013EF9C--;
    }
}

static void func_8013E880(void) {
    if (D_800F02F4.hw == 0 && !(D_800EF724 & D_800EF724_FLAG_8000)) {
        D_800E3D70.vx = D_800E3D80.vx + (rsin(D_8013EFA8 * 8) * 2000 >> 12);
        D_800E3D70.vy = D_800E3D80.vy + (-(rsin(D_8013EFA8 * 8) * 500) >> 12);
        D_8013EFA8++;
    } else {
        D_8013EFA8 = 0;
    }
}

static s32 func_8013E540(func_8013E540_arg0 *arg0) {
    func_8013E0BC_entry *entries;

    switch (arg0->unkC) {
    case 0:
        D_8013EFB4 = (u32)func_80023D04() % 30 + 30;
        arg0->unkC++;
        return 0;
    case 1:
        func_8013E2E0();
        if (!(D_800EF734 & D_800EF734_FLAG_8)) {
            if (D_8013EF6C != 0) {
                entries = FUNC_8013E0BC_ENTRIES;
                func_8013E550((s32 *)entries[2].mesh.parts, D_8013EFAC / 2);
                func_8013E550((s32 *)entries[3].mesh.parts, D_8013EFAC / 2);
                func_8013E550((s32 *)entries[1].mesh.parts, D_8013EFAC);
                D_8013EFAC++;
            } else {
                func_8013E688(0);
                func_8013E880();
            }
            D_8013EFB0++;
            if ((D_8013EFB0 & 1) && D_8013EFD8 != 0 && D_800FA504[1] == 0) {
                D_8013EFB4--;
                if (D_8013EFB4 <= 0) {
                    D_800FA504[1] = D_8013EFD8 * 2;
                    D_8013EFB4 = (u32)func_80023D04() % 30 + 30;
                } else {
                    D_800FA504[1] = D_8013EFD8;
                }
            }
        }
        if (!(D_800EF734 & D_800EF734_FLAG_2) && D_800EF7EC != NULL) {
            func_800C599C(D_800EF7EC, 0);
        }
        return 0;
    }
    return 0;
}

void func_8013EB7C(void *arg0) {
    func_800C5304(D_8013EF24[D_8013EF68], arg0);
}

void func_8013EBBC(u8 *arg0) {
    func_8013E0BC_arg0 *model;
    func_8013E0BC_part *part;
    s32 i;

    // arg0 holds another stage's file, whose model D_8013EF38 points to at the address the file is made for.
    model = (func_8013E0BC_arg0 *)(arg0 - (u8 *)func_8013E000 + (u32)D_8013EF38[D_8013EF68]);
    // Adding and subtracting model is needed for the match, here and below.
    func_800B3574(&D_8013F37C, model, (u8 *)model + model->tim - (u8 *)model);
    for (i = 0; i < STAGE_PART_COUNT; i++) {
        // Reading the array through pointers is needed for the match, here and below.
        part = (func_8013E0BC_part *)(*(D_8013F37C.parts + i) + (u8 *)&D_8013F37C);
        FUNC_8013E0BC_ENTRIES[i].mesh.skeleton = (void *)((u8 *)part + part->skeleton);
        FUNC_8013E0BC_ENTRIES[i].mesh.parts = (void *)((u8 *)part + part->parts);
        FUNC_8013E0BC_ENTRIES[i].mesh.unk008 = (void *)((u8 *)part + part->unkC);
        func_800B9174(FUNC_8013E0BC_ENTRIES[i].mesh.unk008);
        func_800BCF6C(FUNC_8013E0BC_ATTACHMENT(i), &FUNC_8013E0BC_ENTRIES[i].unk20, 0);
    }
    D_800EF7EC = (u16 *)((u8 *)&D_8013F37C + *&D_8013F37C.unk14);
    if (D_8013F37C.tim == *&D_8013F37C.unk14) {
        D_800EF7EC = NULL;
    }
    func_800BB084((u8 *)model + ((u8 *)model + model->tim - (u8 *)model));
    D_800E3D10 = *D_8013EEAC[D_8013EF68];
    D_800E3E80 = *D_8013EED4[D_8013EF68];
    D_800E3E80.cd = 50;
    D_800EF7F0 = *D_8013EEFC[D_8013EF68];
    D_8013EF68 = (D_8013EF68 + 1) % D_8013EF24_COUNT;
    if (D_8013EF68 == 0) {
        D_8013EF6C = 0;
        func_8013E688(1);
    }
    D_8013EF70 = 200;
}

s32 func_8013EE04(void) {
    return D_8013EF68 / 8 * 16 + D_8013EF68 % 8;
}
