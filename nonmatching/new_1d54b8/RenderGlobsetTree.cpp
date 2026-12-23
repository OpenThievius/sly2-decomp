// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "lo.h"
#include "saa.h"
#include "cm.h"
#include "sw.h"
#include "vifs.h"
#include "globset.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "microprograms.h"

// One render tree entry (RTE in src/new_1d54b8/InitRenderNodeStack_file.cpp, with the bits this function reads named).
struct RTEBITS_1D5808 {
    u64 low : 32;
    s64 kind : 4;         // -1 none, 0 part, 1 child node, 3 packet, 4 deferred object
    s64 grf : 8;          // the passes it draws in
    s64 recordKind : 6;
    u64 fHidden : 1;
    u64 iglob : 13;
};

struct RTE_1D5808 {
    float x, y, z, radius;
    union {
        float sRadius;    // the draw distance
        RTEBITS_1D5808 bits;
        s64 word;
    };
    u32 child;            // the child node, the deferred object or the packet
    u32 next;             // in the last entry of a node: the next node
};

struct RTN_1D5808 {
    RTE_1D5808 arte[4];
};

// the matrices of a water-ripple object (WRMATRICES in src/new_167320/LoadGlobsetBndTreeFromBrx_file.cpp)
struct WRMATRICES_1D5808 {
    u8 unknown_0x0[0x6F0];
    MATRIX4 amatDpos[4];  // 0x6F0
    MATRIX4 amatDuv[4];   // 0x7F0
};

// one glob's record, 0x14 bytes
struct GLOBREC_1D5808 {
    u8 unknown_0x0[4];
    float zSort;          // 0x4
    u8 unknown_0x8[0xC];
};

// the globset with the word after its known part
struct GLOBSETSHADE_1D5808 : GLOBSET {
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
extern "C" RTN_1D5808 *PopRenderNode(void *pstack);
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);
extern "C" MATRIX4 InvertMatrix4Affine(const MATRIX4 &);
extern "C" VIFS g_2dea28;
extern "C" SW B_003DD490;
extern "C" RENDERREC *B_003D4A50;
extern "C" RENDERREC B_003B3980[0x2000];

// A DMA cnt tag: cqw quadwords of data follow in the stream.
static inline void AddDmaCnt(VIFS *pvifs, int cqw)
{
    *pvifs->pdwCur = 0x10000000 | cqw;
    pvifs->pwCur += 4;
}

// An open DMA cnt tag, its count filled in later.
static inline u32 *BeginTag(VIFS *pvifs)
{
    u32 *ptag = pvifs->pwCur;
    *(s64 *)ptag = 0x10000000;
    pvifs->pwCur += 4;
    return ptag;
}

// Closes the tag and adds the ret tag.
static inline void EndTag(VIFS *pvifs, u32 *ptag)
{
    *ptag |= (((sptr)pvifs->pwCur - (sptr)ptag) >> 4) - 1;
    *(s64 *)pvifs->pwCur = 0x60000000;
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

static inline void CopyAw(u32 *pwDst, const u32 *pwSrc, int cw)
{
    int cwRemainder = cw & 3;
    int cwBulk = cw - cwRemainder;
    int iw;
    if (cwRemainder != 0) {
        for (iw = 0; iw < cwRemainder; iw++) {
            *pwDst++ = *pwSrc++;
        }
    }
    for (iw = 0; iw < cwBulk; iw += 4) {
        u32 w0 = pwSrc[0];
        u32 w1 = pwSrc[1];
        u32 w2 = pwSrc[2];
        u32 w3 = pwSrc[3];
        pwSrc += 4;
        pwDst[0] = w0;
        pwDst[1] = w1;
        pwDst[2] = w2;
        pwDst[3] = w3;
        pwDst += 4;
    }
}

// The quadwords after a command word.
static inline void AddQuads(VIFS *pvifs, const void *pv, int cqw)
{
    pvifs->pwCur += 1;
    CopyAw(pvifs->pwCur, (const u32 *)pv, cqw * 4);
    pvifs->pwCur += cqw * 4;
}

// A V4-32 unpack command for cqw quadwords at VU address uAddr, and the quadwords.
static inline void AddUnpack(VIFS *pvifs, u32 uAddr, const void *pv, int cqw)
{
    u32 command = (cqw << 16) | 0x6C00C000;
    *pvifs->pwCur = command | uAddr;
    AddQuads(pvifs, pv, cqw);
}

static inline void AddUnpackWords(VIFS *pvifs, u32 command, const void *pv, int cw)
{
    *pvifs->pwCur = command;
    pvifs->pwCur += 1;
    CopyAw(pvifs->pwCur, (const u32 *)pv, cw);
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

static inline void StartCullSphereFirst(const float &scale, const float &radius, const QW &centre, const float &mrd, const QW &normalX, const QW &normalY, const QW &normalZ, const QW &camera)
{
    register QW inScale asm("vf14") = LoadWordGeneral((const u32 *)&scale).m_q;  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
    register QW inCentre asm("vf15") = centre;  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
    register QW inRadius asm("vf16") = LoadWordGeneral((const u32 *)&radius).m_q;  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
    register QW inMrd asm("vf17") = LoadWordGeneral((const u32 *)&mrd).m_q;  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
    register QW inNormalX asm("vf10") = normalX;  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
    register QW inNormalY asm("vf11") = normalY;  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
    register QW inNormalZ asm("vf12") = normalZ;  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
    register QW inCamera asm("vf13") = camera;  // vcallms-abi-ok: 0x1D5808 microprogram 0x1C0 input
    asm volatile("vcallms 0x1c0" : : "j"(inNormalX), "j"(inNormalY), "j"(inNormalZ), "j"(inCamera), "j"(inScale), "j"(inCentre), "j"(inRadius), "j"(inMrd));  // vcallms-abi-ok: 0x1D5808 starts the cull
}

// the camera's MRD scale
// steer-ok: retail computes the camera's address at the use (30 words differ with B_002DDF40.rMrd written directly)
static inline const f32 &CullScale(const CM *pcm)
{
    return pcm->rMrd;
}

static inline int RteKind(s64 word) { return (int)((word << 28) >> 60); }
static inline int RteRecordKind(s64 word) { return (int)((word << 14) >> 58); }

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
    RTN_1D5808 *prtn;
    while ((prtn = PopRenderNode(pstack)) != 0) {
        for (u32 irte = 0; irte < 4; irte++) {
            RTE_1D5808 *prte = &prtn->arte[irte];
            int kindEntry = prte->bits.kind;
            if (kindEntry == -1) {
                continue;
            }
            StartCullSphereFirst(CullScale(&B_002DDF40), prte->radius, ((const VectorHolder *)prte)->m_q, prte->sRadius, *(const QW *)&B_002DDF40.anormalFrustrumTranspose[0], *(const QW *)&B_002DDF40.anormalFrustrumTranspose[1],
                                 *(const QW *)&B_002DDF40.anormalFrustrumTranspose[2], B_002DDF40.mat.row[3]);
            if ((prte->bits.grf & grfPass) == 0) {
                continue;
            }
            WaitCull();
            float uVisible = CullVisible();
            if (uVisible == 0.0f) {
                continue;
            }
            QW posView = CullFromCamera();
            s64 word = prte->word;
            switch (RteKind(word)) {
            case 1:
                PushRenderNode(pstack, prte->child);
                break;
            case 4:
                if (cploDeferred < sizeof(aploDeferred) / sizeof(aploDeferred[0])) {
                    aploDeferred[cploDeferred++] = (LO *)prte->child;
                }
                break;
            case 3: {
                if ((word & (1L << 50)) != 0) {
                    break;
                }
                if (B_003D4A50 - B_003B3980 >= sizeof(B_003B3980) / sizeof(B_003B3980[0])) {
                    break;
                }
                RENDERREC *prr = B_003D4A50++;
                int kind = RteRecordKind(word);
                prr->kind = kind;
                StoreLaneXWordMoved(&prr->zSort, SquaredLength(posView));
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
                    vecFade.z = ((GLOBSETSHADE_1D5808 *)pglobset)->uAlpha;
                    vecFade.w = 0.0f;
                    AddDmaCnt(&g_2dea28, 2);
                    AddUnpack(&g_2dea28, 8, &vecFade, 1);
                    AlignVifs(&g_2dea28);
                    AddDmaRet(&g_2dea28);
                }
                break;
            }
            case 0: {
                u32 iglob = prte->bits.iglob;
                GLOBENTRY *pglobi = &pglobset->aglobi[iglob];
                GLOBREC_1D5808 *pglob = &((GLOBREC_1D5808 *)pglobset->aglob)[iglob];
                if (prte->bits.fHidden) {
                    break;
                }
                if (B_003D4A50 - B_003B3980 >= sizeof(B_003B3980) / sizeof(B_003B3980[0])) {
                    break;
                }
                RENDERREC *prr = B_003D4A50++;
                prr->kind = RteRecordKind(prte->word);
                if (uVisible < 1.0f) {
                    switch (RteRecordKind(prte->word)) {
                    case 3:
                        prr->kind = 5;
                        break;
                    case 4:
                        prr->kind = 6;
                        break;
                    }
                }
                prr->zSort = (pglobi->grf & 0x400) != 0 ? pglob->zSort : LaneXMoved(SquaredLength(posView));
                u32 *ptag = BeginTag(&g_2dea28);
                if (pglobi->pmat != 0) {
                    MATRIX4 matWorld;
                    matWorld = *pglobi->pmat * pglobi->pxf->matWorld;
                    AddUnpack(&g_2dea28, 0, &matWorld, 4);
                } else {
                    AddUnpack(&g_2dea28, 0, &pglobi->pxf->matWorld, 4);
                }
                GLOBVIEWS *pviews = pglobi->pviews;
                if (pviews != 0) {
                    MATRIX4 matInverse;
                    if (pglobi->pmat != 0) {
                        matInverse = InvertMatrix4Affine(*pglobi->pmat * pglobi->pxf->matWorld);
                    } else {
                        matInverse = InvertMatrix4Affine(pglobi->pxf->matWorld);
                    }
                    int uVifAddress = pviews->iqw;
                    for (int ibone = 0; ibone < pviews->cmat; ibone++) {
                        if (pviews->fRelative != 0) {
                            MATRIX4 matBone;
                            matBone = matInverse * ((WRMATRICES_1D5808 *)pviews->pwr)->amatDpos[ibone];
                            AddUnpack(&g_2dea28, uVifAddress, &matBone, 4);
                            uVifAddress += 4;
                        }
                        if (pviews->fPlain != 0) {
                            AddUnpack(&g_2dea28, uVifAddress, &((WRMATRICES_1D5808 *)pviews->pwr)->amatDuv[ibone], 4);
                            uVifAddress += 4;
                        }
                    }
                }
                VECTOR vecFade;
                vecFade.x = uVisible;
                vecFade.y = 1.0f;
                vecFade.z = ((GLOBSETSHADE_1D5808 *)pglobset)->uAlpha;
                vecFade.w = 0.0f;
                AddUnpack(&g_2dea28, 8, &vecFade, 1);
                int kind = RteRecordKind(prte->word);
                if (kind == 7 || kind == 8) {
                    float sRadius = prte->radius + B_002DDF40.sRadiusNearClip;
                    float sDistance = LaneXMoved(SquaredLength(posView));
                    int fInside = sDistance < sRadius * sRadius;
                    AddUnpackWords(&g_2dea28, 0x6001C012, &fInside, 1);
                }
                AlignVifs(&g_2dea28);
                EndTag(&g_2dea28, ptag);
                prr->pqwPacket = ptag;
                prr->nExtra = (s32)pglobi->pvDma;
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
