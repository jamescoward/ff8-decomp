#include "common.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A199C.h"

void func_801A199C(s32 *arg0, s32 arg1) {
    u32 keep[3];
    u32 ch[4];
    u32 uv23;
    s32 count;
    s32 i;

    arg0 += *arg0 / 4;
    arg1 <<= 8;
    count = *arg0;
    arg0++;
    arg0 += count * (sizeof(EffectEmitTri) / sizeof(s32));
    count = *arg0;
    arg0++;
    arg0 += count * (sizeof(EffectEmitQuad) / sizeof(s32));
    count = *arg0;
    arg0++;
    for (i = 0; i < count; i++) {
        EffectEmitTexTri *e = (EffectEmitTexTri *)arg0;

        ch[0] = e->uv0;
        keep[0] = ch[0] & 0xFFFF00FF;
        ch[0] &= 0xFF00;
        ch[1] = e->uv1;
        keep[1] = ch[1] & 0xFFFF00FF;
        ch[1] &= 0xFF00;
        ch[2] = e->idx2uv2;
        keep[2] = ch[2] & 0x00FFFFFF;
        ch[2] = (ch[2] >> 16) & 0xFF00;
        ch[0] += arg1;
        ch[1] += arg1;
        ch[2] += arg1;
        if (ch[0] > 0xFF00 || ch[1] > 0xFF00 || ch[2] > 0xFF00) {
            ch[0] -= 0x8000;
            ch[1] -= 0x8000;
            ch[2] -= 0x8000;
        }
        ch[0] &= 0xFF00;
        ch[1] &= 0xFF00;
        ch[2] = (ch[2] & 0xFF00) << 16;
        e->uv0 = keep[0] | ch[0];
        e->uv1 = keep[1] | ch[1];
        e->idx2uv2 = keep[2] | ch[2];
        arg0 += sizeof(EffectEmitTexTri) / sizeof(s32);
    }
    count = *arg0;
    arg0++;
    for (i = 0; i < count; i++) {
        EffectEmitTexQuad *e = (EffectEmitTexQuad *)arg0;

        ch[0] = e->uv0;
        keep[0] = ch[0] & 0xFFFF00FF;
        ch[0] &= 0xFF00;
        ch[1] = e->uv1;
        keep[1] = ch[1] & 0xFFFF00FF;
        ch[1] &= 0xFF00;
        uv23 = e->uv23;
        ch[3] = uv23;
        ch[2] = uv23;
        keep[2] = uv23 & 0x00FF00FF;
        ch[2] &= 0xFF00;
        ch[3] = (ch[3] >> 16) & 0xFF00;
        ch[0] += arg1;
        ch[1] += arg1;
        ch[2] += arg1;
        ch[3] += arg1;
        if (ch[0] > 0xFF00 || ch[1] > 0xFF00 || ch[2] > 0xFF00 || ch[3] > 0xFF00) {
            ch[0] -= 0x8000;
            ch[1] -= 0x8000;
            ch[2] -= 0x8000;
            ch[3] -= 0x8000;
        }
        ch[0] &= 0xFF00;
        ch[1] &= 0xFF00;
        ch[2] &= 0xFF00;
        ch[3] = (ch[3] & 0xFF00) << 16;
        e->uv0 = keep[0] | ch[0];
        e->uv1 = keep[1] | ch[1];
        e->uv23 = keep[2] | ch[2] | ch[3];
        arg0 += sizeof(EffectEmitTexQuad) / sizeof(s32);
    }
    count = *arg0;
    arg0++;
    arg0 += count * (sizeof(EffectEmitGouraudTri) / sizeof(s32));
    count = *arg0;
    arg0++;
    arg0 += count * (sizeof(EffectEmitGouraudQuad) / sizeof(s32));
    count = *arg0;
    arg0++;
    for (i = 0; i < count; i++) {
        EffectEmitGouraudTexTri *e = (EffectEmitGouraudTexTri *)arg0;

        ch[0] = e->uv0;
        keep[0] = ch[0] & 0xFFFF00FF;
        ch[0] &= 0xFF00;
        ch[1] = e->uv1;
        keep[1] = ch[1] & 0xFFFF00FF;
        ch[1] &= 0xFF00;
        ch[2] = e->idx2uv2;
        keep[2] = ch[2] & 0x00FFFFFF;
        ch[2] = (ch[2] >> 16) & 0xFF00;
        ch[0] += arg1;
        ch[1] += arg1;
        ch[2] += arg1;
        if (ch[0] > 0xFF00 || ch[1] > 0xFF00 || ch[2] > 0xFF00) {
            ch[0] -= 0x8000;
            ch[1] -= 0x8000;
            ch[2] -= 0x8000;
        }
        ch[0] &= 0xFF00;
        ch[1] &= 0xFF00;
        ch[2] = (ch[2] & 0xFF00) << 16;
        e->uv0 = keep[0] | ch[0];
        e->uv1 = keep[1] | ch[1];
        e->idx2uv2 = keep[2] | ch[2];
        arg0 += sizeof(EffectEmitGouraudTexTri) / sizeof(s32);
    }
    count = *arg0;
    arg0++;
    for (i = 0; i < count; i++) {
        EffectEmitGouraudTexQuad *e = (EffectEmitGouraudTexQuad *)arg0;

        ch[0] = e->uv0;
        keep[0] = ch[0] & 0xFFFF00FF;
        ch[0] &= 0xFF00;
        ch[1] = e->uv1;
        keep[1] = ch[1] & 0xFFFF00FF;
        ch[1] &= 0xFF00;
        uv23 = e->uv23;
        ch[3] = uv23;
        ch[2] = uv23;
        keep[2] = uv23 & 0x00FF00FF;
        ch[2] &= 0xFF00;
        ch[3] = (ch[3] >> 16) & 0xFF00;
        ch[0] += arg1;
        ch[1] += arg1;
        ch[2] += arg1;
        ch[3] += arg1;
        if (ch[0] > 0xFF00 || ch[1] > 0xFF00 || ch[2] > 0xFF00 || ch[3] > 0xFF00) {
            ch[0] -= 0x8000;
            ch[1] -= 0x8000;
            ch[2] -= 0x8000;
            ch[3] -= 0x8000;
        }
        ch[0] &= 0xFF00;
        ch[1] &= 0xFF00;
        ch[2] &= 0xFF00;
        ch[3] = (ch[3] & 0xFF00) << 16;
        e->uv0 = keep[0] | ch[0];
        e->uv1 = keep[1] | ch[1];
        e->uv23 = keep[2] | ch[2] | ch[3];
        arg0 += sizeof(EffectEmitGouraudTexQuad) / sizeof(s32);
    }
}
