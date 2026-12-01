// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "lo.h"
#include "saa.h"
#include "cm.h"
#include "sw.h"
#include "vifs.h"
#include "ps2inline.h"
#include "vu0inline.h"

// One entry of a render tree node, 0x20 bytes (src/new_1d54b8/InitRenderNodeStack_file.cpp RTE): a bounding sphere and a packed word.
// bits: 32..35 the entry's kind (-1 none, 0 part, 1 child node, 3 packet, 4 deferred object), 36..43 the passes it draws in,
// 44..49 the record kind, 50 hidden, 51..63 the part's index.
struct RTE {
    float x, y, z, radius;
    s64 bits;
    u32 child;   // the child node, the deferred object or the packet
    u32 next;    // in the last entry of a node: the next node
};

struct RTN {
    RTE arte[4];
};

// A part's skin: bone matrices at 0x6F0 of pbBones, raw matrices at 0x7F0.
struct SKIN {
    u8 unknown_0x0[0xC];
    u8 *pbBones;          // 0xC
    s32 cbone;            // 0x10
    s32 fBoneMatrix;      // 0x14
    s32 fRawMatrix;       // 0x18
    u8 unknown_0x1C[4];
    u32 uVifAddress;      // 0x20
};

// globset.h GLOBENTRY (0x28 bytes) with the fields this function reads.
struct GLOBENTRY {
    s32 oid;              // 0x0
    XF *pxf;              // 0x4
    MATRIX4 *pmatLocal;   // 0x8
    s32 grf;              // 0xC
    s32 nExtra;           // 0x10
    u8 unknown_0x14[8];
    SKIN *pskin;          // 0x1C
    u8 unknown_0x20[8];
};

// globset.h GLOBREC (0x14 bytes).
struct GLOBREC {
    u8 unknown_0x0[4];
    float zSort;          // 0x4
    u8 unknown_0x8[0xC];
};

// globset.h GLOBSET with uAlpha (0x50), which the header lacks.
struct GLOBSET {
    u8 unknown_0x0[0x24];
    s32 cpsaa;            // 0x24
    SAA **apsaa;          // 0x28
    u8 unknown_0x2C[0x10];
    GLOBREC *aglob;       // 0x3C
    GLOBENTRY *aglobi;    // 0x40
    u8 unknown_0x44[4];
    RTN *abndnode;        // 0x48
    s32 field_0x4C;       // 0x4C
    float uAlpha;         // 0x50
};

struct RENDERREC {
    s32 kind;
    float zSort;
    u32 *pqwPacket;
    s32 nExtra;
};

int FUpdatableSaa(SAA *psaa);
extern "C" void func_001681F8(GLOBSET *pglobset);
extern "C" void PushRenderNode(void *pstack, u32 node);
extern "C" RTN *PopRenderNode(void *pstack);
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);
extern "C" MATRIX4 InvertMatrix4Affine(const MATRIX4 &);
extern "C" VIFS g_2dea28;
extern "C" SW B_003DD490;
extern "C" RENDERREC *B_003D4A50;
extern "C" RENDERREC B_003B3980[0x2000];

union VU_SCALE { QW q; VECTOR v; };

static inline QW QuadFromWord(u32 word)
{
    VU_SCALE scale;
    scale.q = word;
    return scale.q;
}

// A DMA cnt tag: cqw quadwords of data follow in the stream.
static inline void AddDmaCnt(VIFS *pvifs, int cqw)
{
    *pvifs->pdwCur = 0x10000000 | cqw;
    pvifs->pwCur += 4;
}

// A DMA refs tag: cqw quadwords read from pv.
static inline void AddDmaRefs(VIFS *pvifs, const void *pv, int cqw)
{
    *pvifs->pdwCur = ((u64)(u32)pv << 32) | 0x40000000 | cqw;
    pvifs->pwCur += 4;
}

// A DMA ret tag: the end of a packet.
static inline void AddDmaRet(VIFS *pvifs)
{
    *pvifs->pdwCur = 0x60000000;
    pvifs->pwCur += 4;
}

// A VIF UNPACK V4-32 of cqw quadwords to VU address uVifAddress (flags 0xC000), then the data.
static inline void AddVifUnpackV4(VIFS *pvifs, const void *pv, int cqw, u32 uVifAddress)
{
    const u32 *pwSrc = (const u32 *)pv;
    *pvifs->pwCur = ((0x6C00 | cqw) << 16 | 0xC000) | uVifAddress;
    pvifs->pwCur++;
    u32 *pwDst = pvifs->pwCur;
    for (int iw = 0; iw < cqw * 4; iw += 4) {
        u32 w0 = pwSrc[0];
        u32 w1 = pwSrc[1];
        u32 w2 = pwSrc[2];
        u32 w3 = pwSrc[3];
        pwDst[0] = w0;
        pwDst[1] = w1;
        pwDst[2] = w2;
        pwDst[3] = w3;
        pwSrc += 4;
        pwDst += 4;
    }
    pvifs->pwCur += cqw * 4;
}

// A VIF UNPACK S-32 of cw words to VU address uVifAddress, then the data.
static inline void AddVifUnpackS32(VIFS *pvifs, const void *pv, int cw, u32 uVifAddress)
{
    const u32 *pwSrc = (const u32 *)pv;
    *pvifs->pwCur = 0x6000C000 | (cw << 16) | uVifAddress;
    pvifs->pwCur++;
    u32 *pwDst = pvifs->pwCur;
    for (int iw = 0; iw < cw; iw++) {
        *pwDst++ = *pwSrc++;
    }
    pvifs->pwCur += cw;
}

// Pads the stream with zero words to a quadword boundary.
static inline void AlignVifs(VIFS *pvifs)
{
    while (((u32)pvifs->pwCur & 0xF) != 0) {
        *pvifs->pwCur = 0;
        pvifs->pwCur++;
    }
}

static inline int RteKind(s64 bits) { return (int)((bits << 28) >> 60); }
static inline int RtePasses(s64 bits) { return (int)((bits << 20) >> 56); }
static inline int RteRecordKind(s64 bits) { return (int)((bits << 14) >> 58); }

void RenderGlobsetTree(void *pstack, GLOBSET *pglobset)
{
    LO *aploDeferred[0x200];
    int cploDeferred;

    for (int isaa = 0; isaa < pglobset->cpsaa; isaa++) {
        SAA *psaa = pglobset->apsaa[isaa];
        if (FUpdatableSaa(psaa)) {
            psaa->Update();
        }
    }
    if (pglobset->field_0x4C != B_003DD490.frame) {
        func_001681F8(pglobset);
    }
    cploDeferred = 0;
    PushRenderNode(pstack, (u32)pglobset->abndnode);
    int grfPass = B_002DDF40.field_0x14;
    RTN *prtn;
    while ((prtn = PopRenderNode(pstack)) != 0) {
        for (u32 irte = 0; irte < 4; irte++) {
            RTE *prte = &prtn->arte[irte];
            if (RteKind(prte->bits) == -1) {
                continue;
            }
            {
                register QW vf14 asm("vf14") = QuadFromWord(*(u32 *)&B_002DDF40.rMrd);            // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
                register QW vf16 asm("vf16") = QuadFromWord(*(u32 *)&prte->radius);                // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
                register QW vf15 asm("vf15") = *(QW *)prte;                                         // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
                register QW vf17 asm("vf17") = QuadFromWord(*(u32 *)&prte->bits);                  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
                register QW vf10 asm("vf10") = *(QW *)&B_002DDF40.anormalFrustrumTranspose[0];     // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
                register QW vf11 asm("vf11") = *(QW *)&B_002DDF40.anormalFrustrumTranspose[1];     // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
                register QW vf12 asm("vf12") = *(QW *)&B_002DDF40.anormalFrustrumTranspose[2];     // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
                register QW vf13 asm("vf13") = B_002DDF40.mat.row[3];                               // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
                asm volatile("vcallms 0x1c0" : : "j"(vf10), "j"(vf11), "j"(vf12), "j"(vf13), "j"(vf14), "j"(vf15), "j"(vf16), "j"(vf17));  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 call
            }
            s64 bits = prte->bits;
            if ((RtePasses(bits) & grfPass) == 0) {
                continue;
            }
            register QW vf18 asm("vf18"); // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 result
            register QW vf19 asm("vf19"); // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 result
            asm volatile("cfc2.i $0, $vi0" : "=j"(vf18), "=j"(vf19));  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 result read
            QW posView = vf18;
            float uVisible = LaneX(vf19);
            if (uVisible == 0.0f) {
                continue;
            }
            switch (RteKind(bits)) {
            case 1:
                PushRenderNode(pstack, prte->child);
                break;
            case 4:
                if (cploDeferred < sizeof(aploDeferred) / sizeof(aploDeferred[0])) {
                    aploDeferred[cploDeferred++] = (LO *)prte->child;
                }
                break;
            case 3: {
                if ((bits & (1L << 50)) != 0) {
                    break;
                }
                if (B_003D4A50 - B_003B3980 >= sizeof(B_003B3980) / sizeof(B_003B3980[0])) {
                    break;
                }
                RENDERREC *prr = B_003D4A50++;
                int kind = RteRecordKind(bits);
                prr->kind = kind;
                *(u32 *)&prr->zSort = VectorWordX(SquaredLength(posView));
                if (uVisible < 1.0f) {
                    switch (kind) {
                    case 3:
                        prr->kind = 5;
                        break;
                    case 4:
                        prr->kind = 6;
                        break;
                    }
                }
                if (1.0f <= uVisible) {
                    prr->pqwPacket = (u32 *)prte->child;
                    prr->nExtra = 0;
                } else {
                    VECTOR vecFade;
                    prr->pqwPacket = g_2dea28.pwCur;
                    prr->nExtra = prte->child + 0x70;
                    AddDmaRefs(&g_2dea28, (const void *)(prte->child + 0x10), 6);
                    vecFade.x = uVisible;
                    vecFade.y = 1.0f;
                    vecFade.z = pglobset->uAlpha;
                    vecFade.w = 0.0f;
                    AddDmaCnt(&g_2dea28, 2);
                    AddVifUnpackV4(&g_2dea28, &vecFade, 1, 8);
                    AlignVifs(&g_2dea28);
                    AddDmaRet(&g_2dea28);
                }
                break;
            }
            case 0: {
                u32 iglob = (u64)bits >> 51;
                GLOBENTRY *pglobi = &pglobset->aglobi[iglob];
                GLOBREC *pglob = &pglobset->aglob[iglob];
                if ((bits & (1L << 50)) != 0) {
                    break;
                }
                if (B_003D4A50 - B_003B3980 >= sizeof(B_003B3980) / sizeof(B_003B3980[0])) {
                    break;
                }
                RENDERREC *prr = B_003D4A50++;
                prr->kind = RteRecordKind(bits);
                if (uVisible < 1.0f) {
                    switch (RteRecordKind(prte->bits)) {
                    case 3:
                        prr->kind = 5;
                        break;
                    case 4:
                        prr->kind = 6;
                        break;
                    }
                }
                if ((pglobi->grf & 0x400) != 0) {
                    prr->zSort = pglob->zSort;
                } else {
                    prr->zSort = LaneX(SquaredLength(posView));
                }
                u32 *ptag = g_2dea28.pwCur;
                AddDmaCnt(&g_2dea28, 0);
                if (pglobi->pmatLocal != 0) {
                    MATRIX4 matWorld;
                    matWorld = *pglobi->pmatLocal * pglobi->pxf->matWorld;
                    AddVifUnpackV4(&g_2dea28, &matWorld, 4, 0);
                } else {
                    AddVifUnpackV4(&g_2dea28, &pglobi->pxf->matWorld, 4, 0);
                }
                SKIN *pskin = pglobi->pskin;
                if (pskin != 0) {
                    MATRIX4 matInverse;
                    if (pglobi->pmatLocal != 0) {
                        matInverse = InvertMatrix4Affine(*pglobi->pmatLocal * pglobi->pxf->matWorld);
                    } else {
                        matInverse = InvertMatrix4Affine(pglobi->pxf->matWorld);
                    }
                    u32 uVifAddress = pskin->uVifAddress;
                    for (int ibone = 0; ibone < pskin->cbone; ibone++) {
                        if (pskin->fBoneMatrix != 0) {
                            MATRIX4 matBone;
                            matBone = matInverse * ((MATRIX4 *)(pskin->pbBones + 0x6F0))[ibone];
                            AddVifUnpackV4(&g_2dea28, &matBone, 4, uVifAddress);
                            uVifAddress += 4;
                        }
                        if (pskin->fRawMatrix != 0) {
                            AddVifUnpackV4(&g_2dea28, &((MATRIX4 *)(pskin->pbBones + 0x7F0))[ibone], 4, uVifAddress);
                            uVifAddress += 4;
                        }
                    }
                }
                VECTOR vecFade;
                vecFade.x = uVisible;
                vecFade.y = 1.0f;
                vecFade.z = pglobset->uAlpha;
                vecFade.w = 0.0f;
                AddVifUnpackV4(&g_2dea28, &vecFade, 1, 8);
                int kind = RteRecordKind(prte->bits);
                if (kind == 7 || kind == 8) {
                    float sRadius = prte->radius + B_002DDF40.sRadiusNearClip;
                    float sDistance = LaneX(SquaredLength(posView));
                    int fInside = sDistance < sRadius * sRadius;
                    AddVifUnpackS32(&g_2dea28, &fInside, 1, 0x12);
                }
                AlignVifs(&g_2dea28);
                *ptag |= (((u8 *)g_2dea28.pwCur - (u8 *)ptag) >> 4) - 1;
                AddDmaRet(&g_2dea28);
                prr->pqwPacket = ptag;
                prr->nExtra = pglobi->nExtra;
                break;
            }
            }
        }
        if (prtn->arte[3].next != 0) {
            PushRenderNode(pstack, prtn->arte[3].next);
        }
    }
    for (int iplo = 0; iplo < cploDeferred; iplo++) {
        aploDeferred[iplo]->Slot19();
    }
}
