#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_068_382C.h"

extern u8 *D_801DE3B8[];

extern s16 D_801DABAE;

extern s16 D_801DABAC;

void func_801A8AC4(EffectEntity *arg0);

void func_801A8A5C(EffectEntity *arg0);

void func_801A8A08(EffectEntity *arg0);

void func_801A899C(EffectEntity *arg0);

void func_801A8950(EffectEntity *entity);

void func_801A87C4(EffectEntity *entity);

void func_801A5FB4(EffectEntity *arg0);

void func_801A5F80(EffectEntity *arg0);

static void func_801A5F30(EffectEntity *entity);

void func_801A5EBC(EffectEntity *arg0);

void func_801A5E14(EffectEntity *entity);

void func_801A5CD8(EffectEntity *entity);

void func_801A6A4C(EffectEntity *entity);

void func_801A6978(EffectEntity *entity);

void func_801A6864(EffectEntity *entity);

void func_801A6744(EffectEntity *entity);

void func_801A6690(EffectEntity *entity);

void func_801A65DC(EffectEntity *entity);

void func_801A64BC(EffectEntity *entity);

void func_801A63F0(EffectEntity *entity);

void func_801A6338(EffectEntity *entity);

void func_801A62D4(EffectEntity *entity);

void func_801A627C(EffectEntity *entity);

void func_801A621C(EffectEntity *entity);

static void func_801A6208(EffectEntity *entity);

void func_801A5B68(EffectEntity *entity);

void func_801A5AB0(EffectEntity *entity);

void func_801A5A1C(EffectEntity *entity);

void func_801A59B4(EffectEntity *entity);

void func_801A59A0(EffectEntity *entity);

void func_801A58E8(EffectEntity *entity);

void func_801A5894(EffectEntity *entity);

void func_801A5820(EffectEntity *entity);

void func_801A57A0(EffectEntity *entity);

void func_801A5690(EffectEntity *entity);

void func_801A871C(EffectEntity *entity);

void func_801A86E0(EffectEntity *entity);

void func_801A8658(EffectEntity *entity);

void func_801A85B0(EffectEntity *entity);

void func_801A855C(EffectEntity *entity);

void func_801A80F4(EffectEntity *entity);

void func_801A55E8(EffectEntity *entity);

void func_801A5594(EffectEntity *entity);

void func_801A54D8(EffectEntity *entity);

s32 func_801A5B70(EffectEntity *entity);

static void func_801A382C(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A385C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3940);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3A50);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3A94);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3C60);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3C9C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3CF8);

void func_801A3D4C(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3D54);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3E0C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A3FA4);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4038);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4268);

void func_801A429C(EffectEntity *entity) {
    if (entity->unk024 >= 3) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A42C8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A43A4);

void func_801A4424(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A442C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4514);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4588);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4630);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A466C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A46D4);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4710);

void func_801A4770(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4778);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A485C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A48A8);

void func_801A48DC(EffectEntity *arg0) {
    if (D_801DABAC == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4910(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4918);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A49CC);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4A14);

void func_801A4A48(EffectEntity *arg0) {
    if (D_801DABAE == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4A7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4A84);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4B58);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4E68);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4EA4);

void func_801A4EF4(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4EFC);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A4FF0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5034);

void func_801A50B8(EffectEntity *arg0) {
    if (D_801DABAE == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A50EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A50F4);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A51A8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A51EC);

void func_801A527C(EffectEntity *arg0) {
    if (D_801DABAE == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A52B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A52B8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A536C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A53B4);

void func_801A53E8(EffectEntity *arg0) {
    if (D_801DABAE == 1) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A541C(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5424);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A54D8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5594);

void func_801A55E8(EffectEntity *entity) {
}

static s32 func_801A55F0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A54D8, func_801A5594, func_801A55E8 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5690);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A57A0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5820);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5894);

void func_801A58E8(EffectEntity *entity) {
}

static s32 func_801A58F0(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A5690, func_801A57A0, func_801A5820,
                                  func_801A5894, func_801A58E8 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A59A0(EffectEntity *entity) {
    entity->pc++;
    entity->unk066 = 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A59B4);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5A1C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5AB0);

void func_801A5B68(EffectEntity *entity) {
}

s32 func_801A5B70(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A59A0, func_801A59B4, func_801A5A1C,
                                  func_801A5AB0, func_801A5B68 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5C20);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5CD8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5E14);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5EBC);

static void func_801A5F30(EffectEntity *entity) {
    effectSpawnTask(&D_801DB7F8, func_801A5B70, 0x78, entity);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A5F80);

void func_801A5FB4(EffectEntity *arg0) {
}

static s32 func_801A5FBC(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A5CD8, func_801A5E14, func_801A5EBC, func_801A5F30,
        func_801A5F80, func_801A5FB4
    };

    handlers[arg0->pc](arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6074);

static void func_801A6208(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A621C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A627C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A62D4);

void func_801A6338(EffectEntity *entity) {
}

static s32 func_801A6340(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A6208, func_801A621C, func_801A627C,
                                  func_801A62D4, func_801A6338 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A63F0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A64BC);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A65DC);

void func_801A6690(EffectEntity *entity) {
}

static s32 func_801A6698(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A63F0, func_801A64BC, func_801A65DC,
                                  func_801A6690 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6744);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6864);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6978);

void func_801A6A4C(EffectEntity *entity) {
}

static s32 func_801A6A54(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A6744, func_801A6864, func_801A6978,
                                  func_801A6A4C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6B00);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6B4C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6BEC);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6C84);

void func_801A6CE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6CE8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6DB8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6E04);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6EA4);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6F74);

void func_801A6FD0(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A6FD8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A70A8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A752C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A764C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A76A0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A7DDC);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A7E44);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A7FE8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A80F4);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A855C);

void func_801A85B0(EffectEntity *entity) {
}

static s32 func_801A85B8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A80F4, func_801A855C, func_801A85B0 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8658);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A86E0);

void func_801A871C(EffectEntity *entity) {
}

static s32 func_801A8724(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8658, func_801A86E0, func_801A871C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A87C4);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8950);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A899C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8A08);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8A5C);

void func_801A8AC4(EffectEntity *arg0) {
}

static s32 func_801A8ACC(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A87C4, func_801A8950, func_801A899C, func_801A8A08,
        func_801A8A5C, func_801A8AC4
    };

    handlers[arg0->pc](arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8B84);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8C3C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8CA8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8D14);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8D4C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8DA8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8E50);

void func_801A8F64(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A8F94(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A8F9C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9064);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9120);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A918C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9210);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A92F4);

void func_801A93EC(EffectEntity *arg0) {
    if (arg0->wait == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A941C(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9424);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A94E8);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9554);

void func_801A95D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A95DC);

static void func_801A96C4(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A96D8);

static void func_801A9740(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9790);

void func_801A97E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A97EC);

static s32 func_801A9938(s32 arg0, s32 arg1) {
    return (arg0 & 0xFFFF) + arg1;
}

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9944);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9AD0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9C3C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9D44);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9EDC);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9F58);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801A9FD0);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801AA00C);

INCLUDE_ASM("asm/ovl/effect_068/nonmatchings/effect_068_382C", func_801AA040);

static u8 func_801AA054(s32 arg0) {
    return D_800ED148.entities[arg0 & 0xFF].comFileId;
}

u8 *func_801AA084(s32 arg0, s32 arg1) {
    return D_801DE3B8[arg1 & 0xFF];
}
