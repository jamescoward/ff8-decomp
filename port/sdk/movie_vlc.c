/* SPDX-License-Identifier: GPL-3.0-or-later
 *
 * From ff9-3ds port/psx/movie_vlc.c (https://github.com/maurizi/ff9-3ds, commit c38de6b). Changed for the
 * FF8 port: the run/level pairs are the MPEG-1 ones, in this file, where FF9's come from its disc, the
 * tables are made once by movie_vlc_init, and the names have lost their ff9_.
 *
 * Normal C interface for FF9's BS v2 expansion. Prefix groups and table
 * indices follow ovl_64 mbg_vlcDecode / mbg_vlcDecodeBlock, including escapes.
 * Unlike the original register-ABI routine, every input/output is bounded. */
#include "movie_vlc.h"

/* (at, w: the three halfwords from byte `at` on, kept: peek's window moves to the next only every 16 bits, about every
 * third code, and building it took three bounded reads for every code) */
typedef struct { const uint8_t *data; unsigned bytes, bit, at; uint64_t w; uint32_t hi; } Bits; /* (hi: w's first 32 bits) */
static unsigned le16(const uint8_t *p) {return p[0]|((unsigned)p[1]<<8);}
static uint32_t halfword(const Bits *b, unsigned offset) {
    return offset+1<b->bytes ? le16(b->data+offset) : 0;
}
static uint32_t peek(Bits *b) {
    unsigned offset=(b->bit/16)*2, shift=b->bit&15;
    if (offset!=b->at) {
        b->at=offset;
        b->w=(uint64_t)halfword(b,offset)<<32|(uint64_t)halfword(b,offset+2)<<16|halfword(b,offset+4);
        b->hi=(uint32_t)(b->w>>16);
    }
    return (uint32_t)((b->w<<shift)>>16);
}
static int consume(Bits *b, unsigned n) {
    if (n>b->bytes*8-b->bit) return 0;
    b->bit+=n;return 1;
}

/* The run and level of each code of MPEG-1's coefficient table (ISO 11172-2 table B.14), but for the shortest,
 * which ac() has in its code: by the number of zeros the code starts with (3, 4, 6 to 11), then the ones that
 * start with two, the order FF9's table has. */
static const uint8_t pairs[216]={
    7,1, 6,1, 1,2, 5,1, 2,2, 9,1, 0,4, 8,1, 16,1, 5,2, 0,7, 2,3,
    1,4, 15,1, 14,1, 4,2, 0,11, 8,2, 4,3, 0,10, 2,4, 7,2, 21,1, 20,1,
    0,9, 19,1, 18,1, 1,5, 3,3, 0,8, 6,2, 17,1, 10,2, 9,2, 5,3, 3,4,
    2,5, 1,7, 1,6, 0,15, 0,14, 0,13, 0,12, 26,1, 25,1, 24,1, 23,1, 22,1,
    0,31, 0,30, 0,29, 0,28, 0,27, 0,26, 0,25, 0,24, 0,23, 0,22, 0,21, 0,20,
    0,19, 0,18, 0,17, 0,16, 0,40, 0,39, 0,38, 0,37, 0,36, 0,35, 0,34, 0,33,
    0,32, 1,14, 1,13, 1,12, 1,11, 1,10, 1,9, 1,8, 1,18, 1,17, 1,16, 1,15,
    6,3, 16,2, 15,2, 14,2, 13,2, 12,2, 11,2, 31,1, 30,1, 29,1, 28,1, 27,1,
    13,1, 0,6, 12,1, 11,1, 3,2, 1,3, 0,5, 10,1, 0,3, 4,1, 3,1, 0,0,
};

static int ac(Bits *b, uint16_t *value, int *eob) {
    *eob=0;
    uint32_t v=peek(b);
    unsigned bits,offset=0;
    int table=0;
    if (v&0x80000000u) {
        if (!(v&0x40000000u)) {*value=0xfe00;bits=2;*eob=1;}
        else {*value=(v&0x20000000u) ? 0x3ff : 1;bits=3;}
    } else if (v&0x40000000u) {
        if (v&0x20000000u) {*value=(v&0x10000000u) ? 0x7ff : 0x401;bits=4;}
        else {
            unsigned run=(v&0x10000000u) ? 2 : 0, level=run ? 1 : 2;
            *value=(run<<10)|((v&0x08000000u) ? (1024-level) : level);bits=5;
        }
    } else if (v&0x20000000u) {
        table=1;
        if (v&0x18000000u) {offset=0x19c+((v>>25)&14);bits=6;}
        else {offset=0x180+((v>>22)&30);bits=9;}
    } else if ((v>>26)==1) {
        *value=(v>>10)&0xffff;bits=22;
    } else {
        unsigned zeros=v ? (unsigned)__builtin_clz(v) : 32;
        if (zeros<3 || zeros==5 || zeros>11)
            return b->bytes*8-b->bit<17 ? VLC_TRUNCATED : VLC_CODE;
        table=1;
        uint32_t shifted=v<<zeros;
        if (zeros<5) {offset=(zeros-3)*16+((shifted>>27)&14);bits=zeros+4;}
        else if (zeros==6) {offset=0x20+((shifted>>26)&30);bits=11;}
        else {offset=(zeros-6)*64+((shifted>>25)&62);bits=zeros+6;}
    }
    if (!consume(b,bits)) return VLC_TRUNCATED;
    if (table) {
        unsigned index=offset/4;
        if (index>=108) return VLC_CODE;
        unsigned run=pairs[index*2],level=pairs[index*2+1];
        if (run>63 || !level) return VLC_CODE;
        *value=(run<<10)|((offset&2) ? ((1024-level)&1023) : level);
    }
    return VLC_OK;
}

/* The codes of up to 12 bits by their first 12 bits: each entry is ac's own answer for its prefix, taken where ac gives
 * the same code (OK, at most 12 bits) whether the prefix is followed by zeros or by ones: so it depends on the prefix
 * alone. Anything else (longer codes, escapes, errors, too few bits left) is ac's as before. (ac's tests, every code, were most of the movies' VLC) */
#define SHORT_BITS 12
static struct { uint16_t value; uint8_t bits, eob; } short_codes[1u<<SHORT_BITS];
/* (and the codes of up to 8 bits by their first 8: 1 KB, where the 12-bit table is 16 KB, an Old 3DS's whole data
 * cache: a code's entry there is picked by the bits that follow it. A busy movie frame's expansion 7.8 -> 7.1 ms
 * there (field 2752's movie); the output the same on 200,000 random streams) */
static struct { uint16_t value; uint8_t bits, eob; } short8[256];
void movie_vlc_init(void) {
    for (unsigned p=0;p<(1u<<SHORT_BITS);p++) {
        uint8_t z[8],o[8];
        uint16_t vz=0,vo=0;
        int ez=0,eo=0;
        const uint32_t hi=p<<(32-SHORT_BITS);
        for (int k=0;k<4;k++) { /* (the stream's halfwords little-endian: the prefix, then all zeros or all ones) */
            uint32_t wz=hi, wo=hi|((1u<<(32-SHORT_BITS))-1);
            uint16_t hz=(uint16_t)(k==0 ? wz>>16 : k==1 ? wz : 0), ho=(uint16_t)(k==0 ? wo>>16 : k==1 ? wo : 0xFFFF);
            z[k*2]=(uint8_t)hz,z[k*2+1]=(uint8_t)(hz>>8),o[k*2]=(uint8_t)ho,o[k*2+1]=(uint8_t)(ho>>8);
        }
        Bits bz={z,8,0,~0u,0,0},bo={o,8,0,~0u,0,0};
        const int rz=ac(&bz,&vz,&ez),ro=ac(&bo,&vo,&eo);
        short_codes[p].bits=0;
        if (rz==VLC_OK && ro==VLC_OK && bz.bit==bo.bit && bz.bit<=SHORT_BITS && vz==vo && ez==eo)
            short_codes[p].value=vz,short_codes[p].bits=(uint8_t)bz.bit,short_codes[p].eob=(uint8_t)ez;
    }
    for (unsigned p=0;p<256;p++) {
        short8[p].bits=0;
        if (short_codes[p<<4].bits && short_codes[p<<4].bits<=8) {
            short8[p].value=short_codes[p<<4].value,short8[p].bits=short_codes[p<<4].bits,short8[p].eob=short_codes[p<<4].eob;
        }
    }
}

int movie_vlc_v2(const uint8_t *bs, size_t bytes,
                     uint16_t *out, size_t capacity, MovieVlcInfo *info) {
    *info=(MovieVlcInfo){0};
    if (bytes<8 || bytes>18336 || (bytes&1) || le16(bs+2)!=0x3800 ||
        le16(bs+6)!=2 || le16(bs+4)>63 || !le16(bs) || le16(bs)>0x4000)
        return VLC_HEADER;
    unsigned total=le16(bs)*2+2, used=2, blocks=0;
    if (capacity<total) return VLC_CAPACITY;
    out[0]=le16(bs);out[1]=le16(bs+2);
    /* The codes read through a 32-bit window (its top `have` bits the stream's next ones, filled a halfword at a time)
     * where they are short: the DC's 10 bits and the two tables' codes of up to 12. peek() made its three-halfword
     * window again every 16 bits and shifted 64 bits for every code: a third of the expansion's time. Anything else
     * (longer codes, escapes, errors, the stream's end) goes to ac() at the same bit as before, and the window is made
     * again after it. */
    const uint8_t *const d=bs+8;
    const unsigned nbytes=(unsigned)bytes-8,limit=nbytes*8;
    unsigned bit=0,off=0;
    uint32_t win=0;
    int have=0;
#define FILL() while (have<=16) { win|=(off+1<nbytes ? le16(d+off) : 0u)<<(16-have); off+=2; have+=16; }
    for (;;) {
        FILL();
        unsigned dc=win>>22;
        if (10>limit-bit) return VLC_TRUNCATED;
        win<<=10,have-=10,bit+=10;
        if (dc==0x1ff) break;
        if (used>=total) return VLC_CAPACITY;
        out[used++]=(le16(bs+4)<<10)|dc;
        for (;;) {
            uint16_t coefficient;
            int end;
            FILL();
            const unsigned k=win>>(32-SHORT_BITS),n8=short8[k>>4].bits,n=n8 ? n8 : short_codes[k].bits;
            if (n8 && n8<=limit-bit) win<<=n8,have-=(int)n8,bit+=n8,coefficient=short8[k>>4].value,end=short8[k>>4].eob;
            else if (n && n<=limit-bit) win<<=n,have-=(int)n,bit+=n,coefficient=short_codes[k].value,end=short_codes[k].eob;
            else {
                Bits b={d,nbytes,bit,~0u,0,0};
                int result=ac(&b,&coefficient,&end);
                if (result) return result;
                bit=b.bit,off=(bit/16)*2,win=0,have=0;
                FILL();
                win<<=bit&15,have-=(int)(bit&15);
            }
            if (used>=total) return VLC_CAPACITY;
            out[used++]=coefficient;
            if (end) break;
        }
        blocks++;
    }
#undef FILL
    while (used<total) out[used++]=0xfe00;
    *info=(MovieVlcInfo){total,blocks,bit};
    return VLC_OK;
}
