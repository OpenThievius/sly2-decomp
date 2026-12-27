// SPDX-License-Identifier: GPL-3.0-or-later
// Globsets: loading from the stream, binding, drawing and cloning, and the packet builders that follow them.
#include "splicesizes.h"
#include "sly2.h"
#include "m2c_macros.h"
#include "types.h"
#include "alloc.h"
#include "light.h"
#include "globset.h"
#include "so.h"
#include "alo.h"
#include "sw.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vifs.h"
#include "glob.h"
#include "gifs.h"
#include "bislayout.h"
#include "bis.h"
#include "shd.h"
#include "cm.h"
#include "saa.h"
#include "rtalo.h"
#include "clock.h"
#include "screen.h"
#include "microprograms.h"
#include "mat.h"
#include "sl.h"
#include "stackframe.h"
#include "drawentry.h"
#include "acr.h"
#include "cstackframe.h"
#include "gifs_api.h"
/* VIF unpack commands (V4-32) and DMA tag ids, as the packet builders here write them */
#define VIF_UNPACK_MATRIX 0x6C04C000  /* four quadwords */
#define VIF_UNPACK_SHADING 0x6C01C008 /* one quadword at 8 */
#define DMATAG_CNT 0x10000000
#define DMATAG_REFS 0x40000000
#define DMATAG_RET 0x60000000

#define FLT_MAX 3.402823466e+38f

/* the fog bias of a vertex's fourth word; 4096 more sets its clip bit */
#define VERTEX_W_BIAS 8417280.0f

/* GS register addresses, as PackAD takes them */
#define GS_PRIM 0
#define GS_RGBAQ 1
#define GS_TEX0_1 6
#define GS_TEX0_2 7
#define GS_TEX1_1 0x14
#define GS_TEX1_2 0x15
#define GS_TEX2_1 0x16
#define GS_XYOFFSET_2 0x19
#define GS_TEXA 0x3B
#define GS_TEXFLUSH 0x3F
#define GS_SCISSOR_2 0x41
#define GS_ALPHA_1 0x42
#define GS_ALPHA_2 0x43
#define GS_DTHE 0x45
#define GS_COLCLAMP 0x46
#define GS_TEST_1 0x47
#define GS_TEST_2 0x48
#define GS_FRAME_1 0x4C
#define GS_FRAME_2 0x4D

/* where a pass's VU addresses start: the bone matrices, then the rest */
#define QW_FIRST_BONE 0x1B
#define QW_FIRST_BONE_SKINNED 0x22

#define VU1_DATA_MEMORY 0x1100C000

#ifndef __mips__
#include "sw.h"
extern "C" SW B_003DD490;
#endif

/* GLOBREC::grf */
enum GLOBREC_GRF {
    GLOBREC_OWNS_DMA = 1,      /* the glob keeps its whole DMA chain */
    GLOBREC_OID_SHADERS = 2,   /* also loads the shaders of GLOBSET::aoid */
    GLOBREC_LINKED = 4,        /* has a GLOBLINK */
    GLOBREC_SAVE_SUBMESHES = 8 /* keeps its sub-mesh records (SAVEDGLOB) */
};

/* GLOBENTRY::grf; the low three bits are the glob's kind and the next five its render pass */
enum GLOBE {
    GLOBE_LIGHTS = 0x100,          /* sends the object's lights with it */
    GLOBE_SELECTABLE = 0x200,      /* shaded with GLOBSET::selected */
    GLOBE_FIXED_ZSORT = 0x400,     /* sorts by GLOBREC::f4 */
    GLOBE_HIDDEN = 0x800,
    GLOBE_MATRIX_IN_CHAIN = 0x1000 /* the matrix is read from the DMA chain */
};

struct BND {
    float pos[3];
    float sRadius;
    float sMax;
    s64 bndk : 4;
    u64 cb : 8;
    u64 ib : 6;
    u64 fFlag : 1;
    u64 isubglob : 13;
    void *pv;
    int pad1C;
};

struct BNDNODE { BND abnd[4]; };

/* what a BND of the bound tree holds */
enum BNDK {
    BNDK_EMPTY = -1,
    BNDK_GLOB = 0,     /* pv: the glob's geometry */
    BNDK_NODE = 1,     /* pv: the child node */
    BNDK_DMA_GLOB = 3, /* pv: the glob's DMA chain */
};

extern "C" int ReadBufferedS16_167870(BufferedStream *);

extern "C" int ReadBufferedS8_167870(BufferedStream *);

extern "C" unsigned ReadBufferedU8_167870(BufferedStream *);

extern "C" float ReadBufferedFloat_167870(BufferedStream *);

extern "C" void ReadBufferedVector3_167870(BufferedStream *, void *);

extern "C" void *AllocateZeroedFrontMemory_167870(ALLOCREQ *);

extern "C" void LoadGlobsetBndTreeFromBrx(GLOBSET *pglobset, BufferedStream *pbis)
{
    int cnode = ReadBufferedS16_167870(pbis);
    if (cnode == 0)
        return;
    ALLOCREQ req;
    req.cb = cnode << 7;
    req.cbAlign = 0x10;
    BNDNODE *anode = (BNDNODE *)AllocateZeroedFrontMemory_167870(&req);
    for (int inode = 0; inode < cnode; inode++) {
        float sMaxLimit = 1e10f;
        BNDNODE *pnode = &anode[inode];
        for (unsigned ibnd = 0; ibnd < 4; ibnd++) {
            BND *pbnd = &pnode->abnd[ibnd];
            pbnd->bndk = ReadBufferedS8_167870(pbis);
            int bndk = pbnd->bndk;
            if (bndk == BNDK_EMPTY) {
                for (; ibnd < 4; ibnd++)
                    pnode->abnd[ibnd].bndk = BNDK_EMPTY;
                break;
            }
            ReadBufferedVector3_167870(pbis, pbnd);
            pbnd->sRadius = ReadBufferedFloat_167870(pbis);
            pbnd->sMax = ReadBufferedFloat_167870(pbis);
            pbnd->cb = ReadBufferedU8_167870(pbis);
            pbnd->sMax = pbnd->sMax < sMaxLimit ? pbnd->sMax : sMaxLimit;
            switch (pbnd->bndk) {
            case BNDK_GLOB: {
                int iglob = ReadBufferedS16_167870(pbis);
                GLOBREC *pglob = &pglobset->aglob[iglob];
                GLOBENTRY *pglobi = &pglobset->aglobi[iglob];
                if (pglobi->grf & GLOBE_MATRIX_IN_CHAIN) {
                    pbnd->bndk = BNDK_DMA_GLOB;
                    pbnd->pv = pglobi->pvDma;
                }
                pbnd->ib = pglob->c0;
                pbnd->fFlag = ((u32)pglobi->grf >> 11) & 1;
                pbnd->isubglob = iglob;
                pglobi->pgeom = (GEOM *)pbnd;
                break;
            }
            case BNDK_NODE:
                pbnd->pv = &anode[ReadBufferedS16_167870(pbis)];
                break;
            }
        }
    }
    pglobset->abndnode = anode;
}

struct SLE { int cvtx; u32 apos; u32 aptr[4]; SLE *next; };

/* a water-ripple binding of a glob, on the globset's link list: BindGlobset hands each to the object its oid names. GLOBENTRY::pviews points
   at one too, as a GLOBVIEWS (globset.h) */
struct GLOBLINK {
    int palo;
    void *pglobi;
    int oid;
    int field_0xC;
    int cmat;
    int fRelative;
    int fPlain;
    u16 grf;
    u16 field_0x1E;
    int cqw;
    int field_0x24[3];
    int ifog;
    float afog[4];
    char field_0x44[0xC];
    MATRIX4 mat;
    SLE *psleFirst;
    int field_0x94[2];
    GLOBLINK *pglinkNext;
    char field_0xA0[0x10];
};

struct SAVEDGLOB;

/* the globset with the words after its known part */
struct GLOBSETEXT : GLOBSET {
    /* 0x50 */
    union {
        u64 grf;
        f32 alpha; /* the third shading value of every glob */
        struct {
            u64 unknown_0x50 : 33;
            u64 fClampBound : 1; /* RenderGlobset pulls the bounding sphere towards the light set's matrix */
            u64 fBlotPass : 1;   /* RenderGlobset draws in the passes 0x16 to 0x19 while no blot is active */
        } bits;
    };
    /* 0x58 */ GLOBLINK *plinkFirst;
    /* 0x5C */ SAVEDGLOB *psavedFirst;
};

extern "C" void *memset(void *, int, unsigned int);

extern "C" SO *PloFindSwObject_thunk(SW *, int, int, void *);

extern "C" MATRIX4 InvertMatrix4Affine(const MATRIX4 *);

extern "C" void AttachPartToOscillator(SO *, GLOBLINK *);

extern "C" struct SW B_003DD490;

MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);

extern "C" void BindGlobset(GLOBSETEXT *pglobset)
{
    if (pglobset->field_0x4C != -1)
        pglobset->field_0x4C = B_003DD490.frame;

    for (int iglob = 0; iglob < pglobset->cglob; iglob++) {
        GLOBREC *pglob = &pglobset->aglob[iglob];
        GLOBENTRY *pglobi = &pglobset->aglobi[iglob];
        for (int iweight = 0; iweight < pglob->cweight; iweight++) {
            GLOBWEIGHT *pweight = &pglobi->aweight[iweight];
            SO *pso = PloFindSwObject_thunk(&B_003DD490, 4, pweight->oid, pglobset->palo);
            pweight->pso = (s32)(uptr)pso;
            if (pso != 0)
                pweight->pxf = (XF *)pso->PxfFromRef(pweight->ref);
            if (pweight->pxf != 0) {
                if (pglobi->pxf != 0)
                    *(MATRIX4 *)pweight->bind = InvertMatrix4Affine(&pweight->pxf->matWorld) * pglobi->pxf->matWorld;
                else
                    *(MATRIX4 *)pweight->bind = InvertMatrix4Affine(&pweight->pxf->matWorld);
            } else if (pglobi->pxf != 0) {
                *(MATRIX4 *)pweight->bind = pglobi->pxf->matWorld;
            } else {
                MATRIX4 *pmatBind = (MATRIX4 *)pweight->bind;
                memset(pmatBind, 0, sizeof(*pmatBind));
                pmatBind->mat[3][3] = 1.0f;
                pmatBind->mat[2][2] = 1.0f;
                pmatBind->mat[1][1] = 1.0f;
                pmatBind->mat[0][0] = 1.0f;
            }
        }
    }

    for (GLOBLINK *pglink = pglobset->plinkFirst; pglink != 0; pglink = pglink->pglinkNext) {
        SO *pso = PloFindSwObject_thunk(&B_003DD490, 4, pglink->oid, pglobset->palo);
        if (pso != 0)
            AttachPartToOscillator(pso, pglink);
    }
}

extern "C" QW D_002BE570;

extern "C" QW func_00167DA0(MATRIX4 *pmatrix, QW position, float *pradius)
{
    QW transformed = TransformPoint(D_002BE570, pmatrix->row[0], pmatrix->row[1], pmatrix->row[2], pmatrix->row[3]);
    QW delta = VectorSub(transformed, position);
    float radius = *pradius;
    float distance = LaneX(SqrtX(SquaredLength(delta)));
    if (radius < distance) {
        float scale = ((distance - radius) * 0.5f) / distance;
        *pradius = (distance + radius) * 0.5f;
        QW scaleVector = VectorHolderFromFloat(scale).m_q;
        position = ScaleAddX(position, delta, scaleVector);
    }
    return position;
}

struct Pixel5551 {
    u16 red : 5;
    u16 green : 5;
    u16 blue : 5;
    u16 alpha : 1;
};

/* the pass header the VU1 program leaves at 0x3070 of its data memory: quadword indexes of the colors, byte offsets of the results */
struct COLORPACKHEADER {
    u8 unknown_0x0[8];
    /* 0x08 */ s32 iqwColorA;
    /* 0x0C */ s32 iqwColorB;
    /* 0x10 */ s32 iqwColorEnd;
    /* 0x14 */ s32 ibPixelA;
    /* 0x18 */ s32 ibPixelB;
    u8 unknown_0x1C[4];
    /* 0x20 */ s32 ibAlphaA; /* 0: no second alpha stream */
    /* 0x24 */ s32 ibAlphaB;
};

static inline Pixel5551 PackPixel(u8 red, u8 green, u8 blue, u8 alpha)
{
    Pixel5551 pixel;
    pixel.red = red >> 3;
    pixel.green = green >> 3;
    pixel.blue = blue >> 3;
    pixel.alpha = alpha >> 7;
    return pixel;
}

/* packs two rows of RGBA quadwords into 16-bit pixels, both with row A's alpha bit, and copies the alpha bytes */
void func_00167E58(char *data)
{
    COLORPACKHEADER *pheader = (COLORPACKHEADER *)(data + 0x3070);
    s32 base = *(s32 *)(data + 0x3010);
    u8 *rowA = (u8 *)data + pheader->iqwColorA * 16;
    u8 *rowB = (u8 *)data + pheader->iqwColorB * 16;
    u8 *rowEnd = (u8 *)data + pheader->iqwColorEnd * 16;
    Pixel5551 *pixelA = (Pixel5551 *)(pheader->ibPixelA + base);
    Pixel5551 *pixelB = (Pixel5551 *)(pheader->ibPixelB + base);
    u8 *alphaA = (u8 *)(pheader->ibAlphaA + base);
    u8 *alphaB = (u8 *)(pheader->ibAlphaB + base);
    while (rowB < rowEnd) {
        *pixelA++ = PackPixel(rowA[0], rowA[4], rowA[8], rowA[0xC]);
        *pixelB++ = PackPixel(rowB[0], rowB[4], rowB[8], rowA[0xC]);
        *alphaB++ = rowB[0xC];
        if (pheader->ibAlphaA != 0)
            *alphaA++ = rowA[0xC];
        rowB += 16;
        rowA += 16;
    }
}

void func_00167E58(char *data);

void iFlushCache(int which);

/* the VIF1 reset register, and the bit that cancels a stall */
#define VIF1_FBRST ((volatile u32 *)0x10003C10)
#define VIF_FBRST_STC 8

s32 Vif1InterruptHandler(void)
{
    func_00167E58((char *)(VU1_DATA_MEMORY + 0x320));
    iFlushCache(0);
    *VIF1_FBRST = VIF_FBRST_STC;
    MemoryBarrier();
    EnableInterrupts();
    return -1;
}

extern "C" SW B_003DD490;

extern "C" const char RO_0025E090[];

extern "C" const char RO_0025E668[];

extern "C" void EnsureVu1Code__FP4VIFSPvT1_167FC0(void *, const void *, const void *);

extern "C" void AddDmaCnt__4DMAS_167FC0(void *);

extern "C" void WriteVifFlushA_167FC0(void *);

extern "C" void AddVifBaseOffset__4VIFSii_167FC0(void *, int, int);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi_167FC0(void *, int, int, int, int *, void *);

extern "C" void EndDmaCnt__4DMAS_167FC0(void *);

extern "C" void CopyAb__FPvT0Ui_167FC0(void *, const void *, unsigned);

extern "C" int CploFindSwObjectsByClass(SW *, int, int, int, int, void **);

#define MAX_LIGHTS 0x180
#define MAX_STATIC_LIGHTS 0x100

extern "C" void UploadRelightLights(void *vifs)
{
    LIGHT *lights[MAX_LIGHTS];
    int *header;
    int staticCount = 0;
    LIGHT *light;
    int index;
    EnsureVu1Code__FP4VIFSPvT1_167FC0(vifs, RO_0025E090, RO_0025E668);
    AddDmaCnt__4DMAS_167FC0(vifs);
    WriteVifFlushA_167FC0(vifs);
    AddVifBaseOffset__4VIFSii_167FC0(vifs, 0x32, 0);
    int count = CploFindSwObjectsByClass(&B_003DD490, 0x505, 4, 0, MAX_LIGHTS, (void **)lights);
    for (index = 0; index < count; index++) {
        light = lights[index];
        if (light->fDynamic == 0)
            staticCount++;
    }
    if (staticCount > MAX_STATIC_LIGHTS)
        staticCount = MAX_STATIC_LIGHTS;
    UnpackHelper__4VIFS3UPKiiPiPPUi_167FC0(vifs, 0xC, 1, 0, 0, &header);
    header[0] = 1;
    header[1] = staticCount * 3 + 1;
    int written = 0;
    int chunkEnd = 0;
    int *dest = 0;
    for (index = 0; index < count; index++) {
        light = lights[index];
        if (light->fDynamic != 0)
            continue;
        if (written >= chunkEnd) {
            int remaining = staticCount - written;
            int chunk = 0x20;
            if (remaining < 0x20)
                chunk = remaining;
            chunkEnd = written + chunk;
            UnpackHelper__4VIFS3UPKiiPiPPUi_167FC0(vifs, 0xC, (chunkEnd - written) * 3, written * 3 + 1, 0, &dest);
        }
        written++;
        CopyAb__FPvT0Ui_167FC0(dest, light->block, 0x30);
        dest += 12;
        if (written >= MAX_STATIC_LIGHTS)
            break;
    }
    EndDmaCnt__4DMAS_167FC0(vifs);
}

extern "C" {
void AddDmaCnt__4DMAS_1681B0(void *);

void AddVifBaseOffset__4VIFSii_1681B0(void *, s32, s32);

s32 WriteVifFlushA_1681B0(void *);

s32 EndDmaCnt__4DMAS_1681B0(void *);

void func_001681B0(void *vifs) {
    AddDmaCnt__4DMAS_1681B0(vifs);
    WriteVifFlushA_1681B0(vifs);
    AddVifBaseOffset__4VIFSii_1681B0(vifs, 0x32, 0x1E7);
    EndDmaCnt__4DMAS_1681B0(vifs);
}
}

/* a position and the radius after it, as SUBGLOB starts, copied as one struct */
struct GLOBBOUND { VECTOR3 pos; float radius; };

/* what the unpack to VU address 0x301 sends for one glob: six quadwords */
struct GLOBPACKET {
    s32 field_0x0;
    s32 unknown_0x4[3];
    GLOBBOUND bound;
    MATRIX4 mat;
};

extern "C" void CopyAb__FPvT0Ui(void *, const void *, unsigned);

extern "C" float GMaxAxisScale(MATRIX4 *);

extern "C" DRAWENTRY *AddDrawEntry(void);

extern "C" VIFS g_2dea28;

/* copies cw words: the remainder first, then four at a time */
static inline void CopyAw(u32 *pwDst, const u32 *pwSrc, int cw)
{
    int cwRemainder = cw & 3;
    int cwBulk = cw - cwRemainder;
    int iw;
    if (cwRemainder != 0) {
        iw = cwRemainder;
        do {
            *pwDst++ = *pwSrc++;
            iw--;
        } while (iw != 0);
    }
    for (iw = 0; iw < cwBulk; iw += 4) {
        u32 word0 = pwSrc[0];
        u32 word1 = pwSrc[1];
        u32 word2 = pwSrc[2];
        u32 word3 = pwSrc[3];
        pwSrc += 4;
        pwDst[0] = word0;
        pwDst[1] = word1;
        pwDst[2] = word2;
        pwDst[3] = word3;
        pwDst += 4;
    }
}

static inline u32 *BeginTag(VIFS *pvifs)
{
    u32 *ptag = pvifs->pwCur;
    *(s64 *)ptag = DMATAG_CNT;
    pvifs->pwCur += 4;
    return ptag;
}

static inline void AddPacket(VIFS *pvifs, const GLOBPACKET *ppacket)
{
    pvifs->pwCur += 1;
    CopyAw(pvifs->pwCur, (const u32 *)ppacket, sizeof(GLOBPACKET) / 4);
    pvifs->pwCur += sizeof(GLOBPACKET) / 4;
}

static inline void PadEnd(VIFS *pvifs)
{
    while (((sptr)pvifs->pwCur & 0xF) != 0) {
        *pvifs->pwCur = 0;
        pvifs->pwCur += 1;
    }
}

static inline void EndTag(VIFS *pvifs, u32 *ptag)
{
    *ptag |= (((sptr)pvifs->pwCur - (sptr)ptag) >> 4) - 1;
    *(s64 *)pvifs->pwCur = DMATAG_RET;
    pvifs->pwCur += 4;
}

static inline void LoadGlobMatrix(GLOBENTRY *pglobi, MATRIX4 *pmat)
{
    MATRIX4 *pmatLocal = pglobi->pmat;
    memcpy(pmat, &pglobi->pxf->matWorld, sizeof(MATRIX4));
    if (pmatLocal != 0) {
        MATRIX4 matProduct = *pmat * *pmatLocal;
        memcpy(pmat, &matProduct, sizeof(MATRIX4));
    }
}

extern "C" void func_001681F8(GLOBSET *pglobset)
{
    GLOBPACKET packet;
    for (int iglob = 0; iglob < pglobset->cglob; iglob++) {
        GLOBREC *pglob = &pglobset->aglob[iglob];
        GLOBENTRY *pglobi = &pglobset->aglobi[iglob];
        if (pglob->field_0x8 != 0) {
            packet.field_0x0 = pglobi->field_0x14;
            if (pglobi->grf & GLOBE_MATRIX_IN_CHAIN) {
                CopyAb__FPvT0Ui(&packet.mat, (char *)pglobi->pvDma + 0x14, sizeof(MATRIX4));
            } else {
                MATRIX4 mat;
                LoadGlobMatrix(pglobi, &mat);
                packet.mat = mat;
            }
            /* pgeom is read here as a bound in world space (a position, then a radius), not as a GEOM */
            if (pglobi->pgeom != 0) {
                packet.bound.pos = ((GLOBBOUND *)pglobi->pgeom)->pos;
                packet.bound.radius = ((GLOBBOUND *)pglobi->pgeom)->radius;
            } else {
                SUBGLOB *psubglob = &pglobset->asubglob[iglob];
                VECTOR pos;
                CopyAb__FPvT0Ui(&pos, psubglob->pos, sizeof(psubglob->pos));
                *(QW *)&packet.bound = TransformPoint(*(QW *)&pos, packet.mat.row[0], packet.mat.row[1], packet.mat.row[2], packet.mat.row[3]);
                packet.bound.radius = GMaxAxisScale(&packet.mat) * psubglob->radius;
            }
            u32 *ptag = BeginTag(&g_2dea28);
            *g_2dea28.pwCur = 0x6C06C301;
            AddPacket(&g_2dea28, &packet);
            PadEnd(&g_2dea28);
            EndTag(&g_2dea28, ptag);
            DRAWENTRY *pentry = AddDrawEntry();
            pentry->pqwPacket = ptag;
            pentry->kind = 0;
            pentry->zSort = 0.0f;
            pentry->nExtra = pglob->field_0x8;
        }
    }
    pglobset->field_0x4C = B_003DD490.frame;
}

/* zero words (VIF nops) until the cursor is cbAlign bytes into a quadword: the data after the next command word is then aligned */
static inline void AlignVifs(VIFS *pvifs, u32 cbAlign)
{
    u32 *pwCur = pvifs->pwCur;
    while (((u32)pwCur & 0xF) != cbAlign) {
        *pwCur = 0;
        pvifs->pwCur++;
        pwCur = pvifs->pwCur;
    }
}

extern "C" VIFS g_2dea28;

extern "C" void UploadGlobPoseMatrices(void *pglobset, GLOBREC *pglob, GLOBINFO *pglobi)
{
    AlignVifs(&g_2dea28, 0xC);
    u32 command = pglob->cweight << 18; /* four quadwords for each bone */
    command |= 0x6000C000;
    command |= 0x0C000000; /* V4-32 */
    command |= pglob->base;
    *g_2dea28.pwCur = command;
    g_2dea28.pwCur++;
    QW *pqwOut = (QW *)g_2dea28.pwCur;
    GLOBWEIGHT *pweight = pglobi->aweight;
    GLOBWEIGHT *pweightLast = pweight + pglob->cweight - 1;
    XF *pxf = pweight->pxf;
    register QW worldX asm("vf1");   // vcallms-abi-ok: 0x1684D0 microprogram 0x60 input, the bone's world matrix
    register QW worldY asm("vf2");   // vcallms-abi-ok: 0x1684D0 microprogram 0x60 input
    register QW worldZ asm("vf3");   // vcallms-abi-ok: 0x1684D0 microprogram 0x60 input
    register QW worldPos asm("vf4"); // vcallms-abi-ok: 0x1684D0 microprogram 0x60 input
    register QW matX asm("vf5");     // vcallms-abi-ok: 0x1684D0 microprogram 0x60 input (bind matrix) and result (the product)
    register QW matY asm("vf6");     // vcallms-abi-ok: 0x1684D0 microprogram 0x60 input and result
    register QW matZ asm("vf7");     // vcallms-abi-ok: 0x1684D0 microprogram 0x60 input and result
    register QW matPos asm("vf8");   // vcallms-abi-ok: 0x1684D0 microprogram 0x60 input and result
    QW nextWorldX, nextWorldY, nextWorldZ, nextWorldPos;
    QW nextX, nextY, nextZ, nextPos;

    matX = pweight->bind[0];
    matY = pweight->bind[1];
    matZ = pweight->bind[2];
    matPos = pweight->bind[3];
    worldX = pxf->matWorld.row[0];
    worldY = pxf->matWorld.row[1];
    worldZ = pxf->matWorld.row[2];
    worldPos = pxf->matWorld.row[3];
    for (;;) {
        asm volatile("vcallms 0x60" : : "j"(worldX), "j"(worldY), "j"(worldZ), "j"(worldPos), "j"(matX), "j"(matY), "j"(matZ), "j"(matPos)); // vcallms-abi-ok: 0x1684D0 microprogram 0x60 call
        if (pweight < pweightLast) {
            XF *pxfNext = pweight[1].pxf;
            nextWorldX = pxfNext->matWorld.row[0];
            nextWorldY = pxfNext->matWorld.row[1];
            nextWorldZ = pxfNext->matWorld.row[2];
            nextWorldPos = pxfNext->matWorld.row[3];
            nextX = pweight[1].bind[0];
            nextY = pweight[1].bind[1];
            nextZ = pweight[1].bind[2];
            nextPos = pweight[1].bind[3];
        }
        int status;
        asm volatile("cfc2.i %0, $vi0" : "=r"(status), "=j"(matX), "=j"(matY), "=j"(matZ), "=j"(matPos)); // vcallms-abi-ok: 0x1684D0 microprogram 0x60 result read
        *pqwOut++ = matX;
        *pqwOut++ = matY;
        *pqwOut++ = matZ;
        *pqwOut++ = matPos;
        if (pweight == pweightLast)
            break;
        pweight++;
        worldX = nextWorldX;
        worldY = nextWorldY;
        worldZ = nextWorldZ;
        worldPos = nextWorldPos;
        matX = nextX;
        matY = nextY;
        matZ = nextZ;
        matPos = nextPos;
    }
    g_2dea28.pwCur = (u32 *)pqwOut;
}

/* the render options an object keeps in SO::field_0x134, 0x30 bytes; cqwBlocks and pstart are used as LIGHTLIST's are */
struct RO {
    u8 unknown_0x0[0x14];
    /* 0x14 */ s32 cqwBlocks;
    /* 0x18 */ u32 *pstart;
    u8 unknown_0x1C[0x8];
    /* 0x24 */ MATRIX4 *pmatBound; /* the bounds are pulled towards its position (func_00167DA0) */
    /* 0x28 */ s32 cqwExtra;       /* the packet of the globs of kind 2 */
    /* 0x2C */ u32 *pqwExtra;
};

/* the matrices of a water-ripple object, which UpdateWrMatrixes writes */
struct WRMATRICES {
    u8 unknown_0x0[0x6F0];
    /* 0x6F0 */ MATRIX4 amatDpos[4];
    /* 0x7F0 */ MATRIX4 amatDuv[4];
};

extern "C" const MATRIX4 RO_002A2D30;

extern "C" int FUpdatableSaa__FP3SAA_169198(SAA *);

extern "C" DRAWENTRY *AddDrawEntry_169198(void);

static inline int GlobRenderPass(const GLOBENTRY *pglobi)
{
    return ((u32)pglobi->grf >> 3) & 0x1F;
}

static inline void AddTag(VIFS *pvifs, s32 low, s32 high)
{
    *pvifs->pllCur = (s64)low | ((s64)high << 32);
    pvifs->pwCur += 4;
}

/* the quadwords after a command word */
static inline void AddQuads(VIFS *pvifs, const void *pv, int cqw)
{
    pvifs->pwCur += 1;
    CopyAw(pvifs->pwCur, (const u32 *)pv, cqw * 4);
    pvifs->pwCur += cqw * 4;
}

/* an unpack command and its quadwords */
static inline void AddUnpack(VIFS *pvifs, u32 command, const void *pv, int cqw)
{
    *pvifs->pwCur = command;
    AddQuads(pvifs, pv, cqw);
}

static inline void LoadGlobMatrix(GLOBENTRY *pglobi, const MATRIX4 *pmatDraw, MATRIX4 *pmat)
{
    MATRIX4 *pmatLocal = pglobi->pmat;
    memcpy(pmat, &pglobi->pxf->matWorld, sizeof(MATRIX4));
    if (pmatLocal != 0) {
        MATRIX4 matProduct = *pmat * *pmatLocal;
        memcpy(pmat, &matProduct, sizeof(MATRIX4));
    }
    if (pmatDraw != 0) {
        MATRIX4 matProduct = *pmatDraw * *pmat;
        memcpy(pmat, &matProduct, sizeof(MATRIX4));
    }
}

/* starts the cull of one sphere against the frustum of the given normals */
// steer-ok: the normals are passed as one pointer, so their address is formed once for the three loads
static inline void StartCullSphere(const VECTOR *anormal, const float &scale, const QW &centre, const float &radius, const float &mrd, const QW &posCamera)
{
    StartCullOrdered(scale, radius, centre, mrd, *(const QW *)&anormal[0], *(const QW *)&anormal[1], *(const QW *)&anormal[2], posCamera);
}

/* an unpack command and its cw words, copied one at a time */
static inline void AddUnpackWords(VIFS *pvifs, u32 command, const void *pv, int cw)
{
    const u32 *pwSrc = (const u32 *)pv;
    *pvifs->pwCur = command;
    pvifs->pwCur += 1;
    u32 *pwDst = pvifs->pwCur;
    for (int iw = 0; iw < cw; iw++)
        *pwDst++ = *pwSrc++;
    pvifs->pwCur += cw;
}

extern "C" void RenderGlobset(GLOBSETEXT *pglobset, MATRIX4 *pmatDraw, float uAlpha, float uAlphaOther, RO *pro)
{
    GLOBREC *pglob;
    QW posCamera = B_002DDF40.mat.row[3];
    MATRIX4 *pmatWorld = &((SO *)pglobset->palo)->pxfRoot->matWorld;
    QW pos = TransformPoint(*(QW *)pglobset->center, pmatWorld->row[0], pmatWorld->row[1], pmatWorld->row[2], pmatWorld->row[3]);
    float radius = pglobset->radius;
    if (pmatDraw != 0) {
        pos = TransformPoint(pos, pmatDraw->row[0], pmatDraw->row[1], pmatDraw->row[2], pmatDraw->row[3]);
        radius *= GMaxAxisScale(pmatDraw);
    }
    if (pglobset->bits.fClampBound && pro->pmatBound != 0)
        pos = func_00167DA0(pro->pmatBound, pos, &radius);
    StartCullSphere(B_002DDF40.anormalFrustrumTranspose, B_002DDF40.rMrd, pos, radius, ((SO *)pglobset->palo)->radius, posCamera);
    WaitCull();
    float uVisible = CullVisible();
    if (uVisible == 0.0f)
        return;
    *(f32 *)pglobset->unknown_0x4 = g_2dded0.t;
    if (pglobset->field_0x4C != B_003DD490.frame)
        func_001681F8(pglobset);
    for (int ipsaa = 0; ipsaa < pglobset->cpsaa; ipsaa++) {
        SAA *psaa = pglobset->apsaa[ipsaa];
        if (FUpdatableSaa__FP3SAA_169198(psaa))
            psaa->Update();
    }
    int fBlotPass = 0;
    if (pglobset->bits.fBlotPass)
        fBlotPass = B_003DD490.cblotActive == 0;
    for (int iglob = 0; iglob < pglobset->cglob; iglob++) {
        pglob = &pglobset->aglob[iglob];
        GLOBENTRY *pglobi = &pglobset->aglobi[iglob];
        SUBGLOB *psubglob = &pglobset->asubglob[iglob];
        if (pglobi->grf & GLOBE_HIDDEN)
            continue;
        MATRIX4 matGlob;
        if (pglobi->grf & GLOBE_MATRIX_IN_CHAIN) {
            CopyAb__FPvT0Ui(&matGlob, (u8 *)pglobi->pvDma + 0x14, sizeof(matGlob));
            if (pmatDraw != 0)
                matGlob = *pmatDraw * matGlob;
        } else {
            MATRIX4 matLocal;
            LoadGlobMatrix(pglobi, pmatDraw, &matLocal);
            matGlob = matLocal;
        }
        QW posGlob;
        VECTOR posLocal;
        CopyAb__FPvT0Ui(&posLocal, psubglob->pos, sizeof(psubglob->pos));
        posGlob = TransformPoint(*(QW *)&posLocal, matGlob.row[0], matGlob.row[1], matGlob.row[2], matGlob.row[3]);
        float radiusGlob = GMaxAxisScale(&matGlob) * psubglob->radius;
        if ((pglobi->grf & 7) == 2 && pro->pmatBound != 0)
            posGlob = func_00167DA0(pro->pmatBound, posGlob, &radiusGlob);
        float uVisibleGlob;
        QW dpos;
        if (pglobi->aweight == 0) {
            StartCullSphere(B_002DDF40.anormalFrustrumTranspose, B_002DDF40.rMrd, posGlob, radiusGlob, psubglob->field_0x10, posCamera);
            WaitCull();
            uVisibleGlob = CullVisible();
            if (uVisibleGlob == 0.0f)
                continue;
            dpos = CullFromCamera();
        } else {
            dpos = VectorSub(posGlob, posCamera);
            if (!FInsideCmMrd(&B_002DDF40, dpos, &uVisibleGlob, psubglob->field_0x10))
                continue;
        }
        u32 *ptagFirst = g_2dea28.pwCur;
        if (pglobi->grf & GLOBE_LIGHTS)
            AddTag(&g_2dea28, pro->cqwBlocks | DMATAG_REFS, (s32)pro->pstart);
        u32 *ptagCnt;
        switch (pglobi->grf & 7) {
        case 2:
            if (pro->pqwExtra == 0)
                continue;
            AddTag(&g_2dea28, pro->cqwExtra | DMATAG_REFS, (s32)pro->pqwExtra);
            ptagCnt = g_2dea28.pwCur;
            AddTag(&g_2dea28, DMATAG_CNT, 0);
            break;
        case 3: {
            ptagCnt = g_2dea28.pwCur;
            AddTag(&g_2dea28, DMATAG_CNT, 0);
            QW dposCamera = VectorSub(posCamera, posGlob);
            float radiusNear = radiusGlob + B_002DDF40.sRadiusNearClip;
            int fInside = LaneX(DotProduct(dposCamera, dposCamera)) < radiusNear * radiusNear;
            AddUnpackWords(&g_2dea28, 0x6001C012, &fInside, 1);
            break;
        }
        default:
            ptagCnt = g_2dea28.pwCur;
            AddTag(&g_2dea28, DMATAG_CNT, 0);
            break;
        }
        if (pglobi->aweight) {
            const MATRIX4 *pmatView = pmatDraw;
            if (pmatView == 0)
                pmatView = &RO_002A2D30;
            *g_2dea28.pwCur = VIF_UNPACK_MATRIX;
            AddQuads(&g_2dea28, pmatView, 4);
        } else {
            *g_2dea28.pwCur = VIF_UNPACK_MATRIX;
            AddQuads(&g_2dea28, &matGlob, 4);
        }
        union { f32 g[4]; s32 n[4]; QW q; } shading;
        if (uVisible < uVisibleGlob) {
            shading.g[0] = uAlpha * uVisible;
            shading.g[1] = uAlphaOther * uVisible;
        } else {
            shading.g[0] = uAlpha * uVisibleGlob;
            shading.g[1] = uAlphaOther * uVisibleGlob;
        }
        shading.g[2] = pglobset->alpha;
        shading.n[3] = (pglobi->grf & GLOBE_SELECTABLE) ? pglobset->selected : 0;
        AddUnpack(&g_2dea28, VIF_UNPACK_SHADING, &shading, 1);
        if (pglobi->aweight)
            UploadGlobPoseMatrices(pglobset, pglob, (GLOBINFO *)pglobi);
        GLOBVIEWS *pviews = pglobi->pviews;
        if (pviews) {
            MATRIX4 matInverse = InvertMatrix4Affine(&matGlob);
            int iqw = pviews->iqw;
            for (int imat = 0; imat < pviews->cmat; imat++) {
                if (pviews->fRelative) {
                    MATRIX4 matRelative;
                    matRelative = matInverse * ((WRMATRICES *)pviews->pwr)->amatDpos[imat];
                    AddUnpack(&g_2dea28, iqw | VIF_UNPACK_MATRIX, &matRelative, 4);
                    iqw += 4;
                }
                if (pviews->fPlain) {
                    AddUnpack(&g_2dea28, iqw | VIF_UNPACK_MATRIX, &((WRMATRICES *)pviews->pwr)->amatDuv[imat], 4);
                    iqw += 4;
                }
            }
        }
        PadEnd(&g_2dea28);
        EndTag(&g_2dea28, ptagCnt);
        DRAWENTRY *pentry = AddDrawEntry_169198();
        int ipass = GlobRenderPass(pglobi);
        switch (ipass) {
        case 3:
        case 4:
            if (fBlotPass)
                pentry->kind = shading.g[0] != 1.0f ? 0x17 : 0x16;
            else if (shading.g[0] == 1.0f)
                pentry->kind = GlobRenderPass(pglobi);
            else
                pentry->kind = (pglobi->grf & 0xF8) == 0x18 ? 5 : 6;
            break;
        case 5:
        case 6:
            pentry->kind = fBlotPass ? 0x17 : GlobRenderPass(pglobi);
            break;
        case 9:
            pentry->kind = fBlotPass ? 0x18 : GlobRenderPass(pglobi);
            break;
        case 10:
            pentry->kind = fBlotPass ? 0x19 : GlobRenderPass(pglobi);
            break;
        default:
            pentry->kind = GlobRenderPass(pglobi);
            break;
        }
        if (pglobi->grf & GLOBE_FIXED_ZSORT)
            pentry->zSort = pglob->f4;
        else
            StoreLaneXWordMoved((u32 *)&pentry->zSort, DotProduct(dpos, dpos));
        pentry->pqwPacket = ptagFirst;
        pentry->nExtra = (s32)pglobi->pvDma;
    }
}

MATRIX4 operator*(const MATRIX4 &matrixLeft, const MATRIX4 &matrixRight);

extern "C" void func_001A4AD8(void *, int, LIGHT **, LIGHTLIST *);

extern "C" int func_001BEE10(RTALO *, int);

extern "C" void CopyAb__FPvT0Ui_169198(void *, const void *, unsigned);

extern "C" QW PosLoWorld(void *);

extern "C" void func_00169198(GLOBSET *pglobset, RTALO *prtalo)
{
    LIGHTLIST lightlist;
    LIGHTLIST *plightlist;
    if (prtalo->clight != 0) {
        memset(&lightlist, 0, sizeof(lightlist));
        plightlist = &lightlist;
        func_001A4AD8(&B_003DD490, prtalo->clight, prtalo->aplight, plightlist);
    } else {
        plightlist = 0;
    }
    for (int ipsaa = 0; ipsaa < pglobset->cpsaa; ipsaa++) {
        SAA *psaa = pglobset->apsaa[ipsaa];
        if (FUpdatableSaa__FP3SAA_169198(psaa))
            psaa->Update();
    }
    for (int iglob = 0; iglob < pglobset->cglob; iglob++) {
        GLOBREC *pglob = &pglobset->aglob[iglob];
        GLOBENTRY *pglobi = &pglobset->aglobi[iglob];
        if (pglobi->grf & GLOBE_HIDDEN)
            continue;
        if ((pglobi->grf & 7) == 2)
            continue;
        int ipass = func_001BEE10(prtalo, GlobRenderPass(pglobi));
        if (ipass == -1)
            continue;
        MATRIX4 matGlob;
        if (pglobi->grf & GLOBE_MATRIX_IN_CHAIN) {
            CopyAb__FPvT0Ui_169198(&matGlob, (u8 *)pglobi->pvDma + 0x14, sizeof(matGlob));
        } else {
            MATRIX4 matLocal;
            LoadGlobMatrix(pglobi, &matLocal);
            matGlob = matLocal;
        }
        QW dpos;
        if (pglobi->pgeom) {
            QW posCenter = *(QW *)pglobi->pgeom; /* a world position, as in func_001681F8 */
            dpos = VectorSub(posCenter, PosLoWorld(prtalo));
        } else {
            VECTOR posLocal;
            CopyAb__FPvT0Ui_169198(&posLocal, pglobset->asubglob[iglob].pos, 0xC);
            dpos = TransformPoint(*(QW *)&posLocal, matGlob.row[0], matGlob.row[1], matGlob.row[2], matGlob.row[3]);
        }
        u32 *ptagFirst = g_2dea28.pwCur;
        if (pglobi->grf & GLOBE_LIGHTS)
            AddTag(&g_2dea28, plightlist->cqwBlocks | DMATAG_REFS, (s32)plightlist->pstart);
        u32 *ptagCnt = BeginTag(&g_2dea28);
        if (pglobi->aweight) {
            *g_2dea28.pwCur = VIF_UNPACK_MATRIX;
            AddQuads(&g_2dea28, &RO_002A2D30, 4);
        } else {
            *g_2dea28.pwCur = VIF_UNPACK_MATRIX;
            AddQuads(&g_2dea28, &matGlob, 4);
        }
        {
            union { f32 g[4]; s32 n[4]; QW q; } shading;
            shading.g[0] = 1.0f;
            shading.g[1] = 1.0f;
            shading.g[2] = ((GLOBSETEXT *)pglobset)->alpha;
            shading.n[3] = (pglobi->grf & GLOBE_SELECTABLE) ? pglobset->selected : 0;
            AddUnpack(&g_2dea28, VIF_UNPACK_SHADING, &shading, 1);
            if (pglobi->aweight) {
                for (int ibone = 0; ibone < pglob->cweight; ibone++) {
                    GLOBWEIGHT *pbone = &pglobi->aweight[ibone];
                    MATRIX4 matBone;
                    if (pbone->pxf)
                        matBone = pbone->pxf->matWorld * *(MATRIX4 *)pbone->bind;
                    else
                        matBone = *(MATRIX4 *)pbone->bind;
                    AddUnpack(&g_2dea28, ((ibone << 2) + pglob->base) | VIF_UNPACK_MATRIX, &matBone, 4);
                }
            }
            GLOBVIEWS *pviews = pglobi->pviews;
            if (pviews) {
                MATRIX4 matInverse = InvertMatrix4Affine(&matGlob);
                int iqw = pviews->iqw;
                for (int imat = 0; imat < pviews->cmat; imat++) {
                    if (pviews->fRelative) {
                        MATRIX4 matRelative;
                        matRelative = matInverse * ((WRMATRICES *)pviews->pwr)->amatDpos[imat];
                        AddUnpack(&g_2dea28, iqw | VIF_UNPACK_MATRIX, &matRelative, 4);
                        iqw += 4;
                    }
                    if (pviews->fPlain) {
                        AddUnpack(&g_2dea28, iqw | VIF_UNPACK_MATRIX, &((WRMATRICES *)pviews->pwr)->amatDuv[imat], 4);
                        iqw += 4;
                    }
                }
            }
        }
        PadEnd(&g_2dea28);
        EndTag(&g_2dea28, ptagCnt);
        DRAWENTRY *pentry = AddDrawEntry_169198();
        pentry->kind = ipass;
        if (pglobi->grf & GLOBE_FIXED_ZSORT)
            pentry->zSort = pglob->f4;
        else
            StoreLaneXWordMoved((u32 *)&pentry->zSort, DotProduct(dpos, dpos));
        pentry->pqwPacket = ptagFirst;
        pentry->nExtra = (s32)pglobi->pvDma;
    }
}

struct MAT;

struct UVL { s16 u; s16 v; u16 link; } __attribute__((packed));

struct ST { s16 s; s16 t; };

/* one shader's vertices of a sub-glob; the arrays are addresses inside the glob's DMA chain */
struct SUBMESH {
    int cvtx;
    SHD *pshd;
    int grf;
    MAT *pmat;
    int cvtxUnique;
    int *aipos;
    float (*apos)[4];
    ST *ast;
    UVL *auvl;
    u16 *apixel;
    u16 *apixel2;
    u8 *aalpha;
    u8 *aalpha2;
    RGBA *argbaLight;
    RGBA *argbaNormal;
    u8 *aweight;
};

/* a vertex (psm, ivtx) and the slot (psmFirst, ivtxFirst) its position has among the unique ones; sorted by slot */
struct VTXREF {
    int ipos;
    SUBMESH *psmFirst;
    int ivtxFirst;
    SUBMESH *psm;
    int ivtx;
};

/* vertex colours read from the stream: aiset picks a set for each sub-glob, and a set has an entry for each position */
struct COLORENTRY { u16 pixel; u16 pixel2; u8 alpha; };

struct COLORSET { int field_0x0; COLORENTRY *aentry; };

struct COLORMAP { int cset; COLORSET *aset; int *aiset; };

extern "C" {
s32 func_00169988(VTXREF *left, VTXREF *right) {
    s32 difference = left->psmFirst - right->psmFirst;
    if (difference == 0) {
        difference = left->ivtxFirst - right->ivtxFirst;
        if (difference == 0) {
            difference = left->psm - right->psm;
            if (difference == 0) {
                return left->ivtx - right->ivtx;
            }
        }
    }
    return difference;
}
}

extern "C" void func_00169AC8_1699E8(void *, GLOBREC *, GLOBINFO *, SUBGLOB *, GLOBREC *, GLOBINFO *, SUBGLOB *, int, int, int, BufferedStream *);

extern "C" void func_001699E8(void *pglobset, GLOBREC *pglob, GLOBINFO *pglobi, SUBGLOB *psubglob, int cinstance, int csubglob, int acsm, int aasm, BufferedStream *pbis) {
    for (int iinstance = 0; iinstance < cinstance; iinstance++) {
        func_00169AC8_1699E8(pglobset, pglob, pglobi, psubglob, pglob + iinstance + 1, pglobi + iinstance + 1, psubglob ? psubglob + iinstance + 1 : 0, csubglob, acsm, aasm, pbis);
    }
}

extern "C" int ReadBufferedS8_169AC8(BufferedStream *);

extern "C" int ReadBufferedS16_169AC8(BufferedStream *);

extern "C" int ReadBufferedS32_169AC8(BufferedStream *);

extern "C" unsigned ReadBufferedU32_169AC8(BufferedStream *);

extern "C" void *PvAllocSwImpl__Fi_169AC8(ALLOCREQ *);

extern "C" void *PvAllocSwCopyImpl__FiPv_169AC8(ALLOCREQ *, void *);

extern "C" COLORMAP *func_0016C8E0(GLOBSET *, BufferedStream *);

extern "C" void c169AC8__ml__FRC7MATRIX4T0(MATRIX4 *, MATRIX4 *, MATRIX4 *);

extern "C" void CopyAb__FPvT0Ui_169AC8(void *, void *, unsigned);

extern "C" void func_00169AC8(GLOBSET *pglobset, GLOBREC *pglobSrc, GLOBENTRY *pglobiSrc, SUBGLOB *psubglobSrc, GLOBREC *pglob,
                   GLOBENTRY *pglobi, SUBGLOB *psubglob, int csubglob, int *acsm, SUBMESH **aasm, BufferedStream *pbis)
{
    MATRIX4 mat;
    ALLOCREQ req;
    char frame[0x10];
    MATRIX4 matCopy;
    MATRIX4 matProduct;
    ReadBufferedS8_169AC8(pbis);
    *pglob = *pglobSrc;
    *pglobi = *pglobiSrc;
    if (psubglob != 0) {
        *psubglob = *psubglobSrc;
        psubglob->field_0x14 = ReadBufferedU32_169AC8(pbis);
    }
    SO *pso = (SO *)pglobset->palo;
    pglobi->pxf = (XF *)pso->PxfFromRef(ReadBufferedS16_169AC8(pbis));
    if (pglobi->grf & GLOBE_MATRIX_IN_CHAIN) {
        ReadBufferedMatrix4(pbis, &mat);
    } else {
        ALLOCREQ *preq = &req;
        req.cb = 0x40;
        preq->cbAlign = 0x10;
        pglobi->pmat = (MATRIX4 *)PvAllocSwImpl__Fi_169AC8(preq);
        ReadBufferedMatrix4(pbis, pglobi->pmat);
    }
    pglobi->oid = ReadBufferedS32_169AC8(pbis);
    pglobi->grf = (pglobi->grf & ~0x800) | ((ReadBufferedS8_169AC8(pbis) & 1) << 11);
    CStackFrame_Construct(frame);
    COLORMAP *pcolormap = func_0016C8E0(pglobset, pbis);
    if (!(pglob->grf & GLOBREC_OWNS_DMA) && pglob->type == 0) {
        char *pbOld = (char *)pglobi->pvDma;
        ALLOCREQ *preq = &req;
        req.cb = pglob->dma << 4;
        preq->cbAlign = 0x10;
        char *pbNew = (char *)PvAllocSwCopyImpl__FiPv_169AC8(preq, pbOld);
        pglobi->field_0x14 += pbNew - pbOld;
        pglobi->pvDma = pbNew;
        if (pglobi->grf & GLOBE_MATRIX_IN_CHAIN) {
            c169AC8__ml__FRC7MATRIX4T0(&matProduct, (MATRIX4 *)&pglobi->pxf->matWorld, &mat);
            matCopy = matProduct;
            CopyAb__FPvT0Ui_169AC8((char *)pglobi->pvDma + 0x14, &matCopy, 0x40);
        }
        if (pcolormap != 0) {
            for (int isubglob = 0; isubglob < csubglob; isubglob++) {
                int csm = acsm[isubglob];
                SUBMESH *asubmesh = aasm[isubglob];
                for (int ism = 0; ism < csm; ism++) {
                    SUBMESH *psm = &asubmesh[ism];
                    if (!(psm->grf & 0x20))
                        continue;
                    int cb = pglobi->field_0x14;
                    u16 *apixel = (u16 *)((sptr)psm->apixel + cb);
                    u16 *apixel2 = (u16 *)((sptr)psm->apixel2 + cb);
                    u8 *aalpha2 = (u8 *)((sptr)psm->aalpha2 + cb);
                    for (int ivtx = 0; ivtx < psm->cvtx; ivtx++) {
                        int ipos = psm->aipos[ivtx];
                        COLORSET *pset = &pcolormap->aset[pcolormap->aiset[isubglob]];
                        apixel[ivtx] = pset->aentry[ipos].pixel;
                        apixel2[ivtx] = pset->aentry[ipos].pixel2;
                        aalpha2[ivtx] = pset->aentry[ipos].alpha;
                    }
                }
            }
        }
    }
    CStackFrame_Destructor(frame, 2);
}

struct DMAQUAD { unsigned tag; int address; u8 unknown_0x8[8]; };

/* GLOBREC and GLOBENTRY, as far as the chain copy reads them */
struct GLOB { u8 unknown_0x0[0x10]; int dma; };

struct GLOBI { u8 unknown_0x0[0x10]; char *pvDma; int field_0x14; };

extern "C" void *PvAllocSwCopyImpl__FiPv_169EB8(ALLOCREQ *, void *);

void CopyGlobDmaChain(GLOB *pglob, GLOBI *pglobi, int cqw, char *source, int relocate, int newBase, int oldBase)
{
    pglob->dma = cqw;
    ALLOCREQ req;
    req.cb = cqw << 4;
    req.cbAlign = 0x10;
    char *chain = (char *)PvAllocSwCopyImpl__FiPv_169EB8(&req, source);
    pglobi->pvDma = chain;
    pglobi->field_0x14 += chain - source;
    if (relocate != 0) {
        char *pbTag = chain;
        int delta = newBase - oldBase;
        while (pbTag < pglobi->pvDma + pglob->dma * 16) {
            switch ((int)(((DMAQUAD *)pbTag)->tag >> 28)) {
            case DMATAG_REFS >> 28:
                ((DMAQUAD *)pbTag)->address += delta;
                pbTag += 16;
                break;
            case DMATAG_CNT >> 28:
                pbTag += *(unsigned short *)pbTag * 16 + 16;
                break;
            case DMATAG_RET >> 28:
                pbTag = pglobi->pvDma + pglob->dma * 16;
                break;
            }
        }
    }
}

struct UV { float u, v; };

/* what VU1 reads for one sub-glob: a header and a descriptor for each of its two sub-meshes; qw.. are VU addresses */
struct SUBMESHDESC {
    u16 base;
    u16 mid;
    u16 next;
    u16 cvtxFlagged;
    u16 aqwLayer[3];
    u16 field_0xE;
    u16 unique;
    u16 link;
    u16 qwMat;
    u16 qwFog;
    u16 field_0x18;
    u16 qwNormal;
    u16 qwWeight;
    u16 cframe;
};

struct BATCHDESC {
    u16 field_0x0;
    u16 oid;
    char field_0x4[2];
    u16 qwMscal;
    UNPACKFLAGS flags;
    u16 cqw;
    u16 field_0xC;
    u16 field_0xE;
    u16 aweight[4];
    SUBMESHDESC adesc[2];
};

struct FOGDESC {
    float quadratic0;
    float quadratic1;
    float quadratic2;
    float field_0xC;
    int range[2];
    int ifog;
    int fOwnsDma;
    float vec[4];
};

/* GLOBREC (glob.h) with its bytes as the loader reads them */
struct GLOBRECBITS {
    int c0 : 8;
    int cweight : 8;
    int grf : 8;
    float f4;
    void *pvDmaBatch;
    int base;
    u32 dma;
};

/* GLOBENTRY (globset.h) with grf as the loader writes it */
struct GLOBENTRYBITS {
    u16 oid;
    char pad2[2];
    XF *pxf;
    char pad8[4];
    unsigned field_0xC : 8;
    unsigned fDynamic : 1;
    unsigned fOid : 1;
    unsigned unknown_10 : 2;
    unsigned fMatrixInChain : 1;
    unsigned cqwBefore : 9;
    unsigned cqwAfter : 9;
    unsigned unknown_31 : 1;
    u32 pvDma;
    char pad14[4];
    GLOBWEIGHT *aweight;
    GLOBLINK *plink;
    MAT *psaa;
};

/* the parts of a SUBMESH a glob with saved sub-meshes keeps */
struct SAVEDSUBMESH { int cvtx; int grf; u32 ast; u32 apos; u32 auvl; u32 argbaLight; u32 argbaNormal; int field_0x1C; };

struct SAVEDGLOB { GLOBRECBITS *pglob; int csm; SAVEDSUBMESH *asubmesh; struct SAVEDGLOB *next; };

extern "C" void ReadBufferedQuadratic(void *, void *);

extern "C" void ReadBufferedRange(void *, void *);

extern "C" void AllocateTempPacketBuffer(DMAS *, int);

extern "C" void AddDmaCnt__4DMAS(DMAS *);

extern "C" void EndDmaCnt__4DMAS(DMAS *);

extern "C" void AddDmaRet__4DMAS(DMAS *);

extern "C" void AddDmaRefs__4DMASiP2QW(VIFS *, int, void *);

extern "C" void DMAS_DetachCopyPermanent(void *, void *, void *, void *);

extern "C" void Align__4VIFSi(VIFS *, int);

extern "C" void AddVifUnpack__4VIFS3UPKiPvi(VIFS *, int, int, void *, int);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi(VIFS *, int, int, int, int *, void *);

extern "C" void AddVifStcycl__4VIFSii(VIFS *, int, int);

extern "C" void AddVifStmask__4VIFSUi(VIFS *, int);

extern "C" void WriteVifStrow(VIFS *, void *);

extern "C" void AddVifMscal__4VIFSPv(VIFS *, void *);

extern "C" int FIsBasicDerivedFrom(void *, int);

extern "C" void BuildCmFgfn__FP2CMfP4FGFN(CM *, float, FGFN *);

extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);

extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);

extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);

extern "C" void *AllocateBackMemory(ALLOCREQ *);

extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);

extern "C" void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));

extern "C" int func_00169988_16A000(const void *, const void *);

extern "C" COLORMAP *func_0016C8E0_16A000(GLOBSETEXT *, void *);

extern "C" void InitSl(void *, int);

extern "C" void AppendSlEntry(void *, void *);

extern "C" SHD *PshdFromIndex(int);

extern "C" SHD *PshdFindShader__F3OID(int);

extern "C" int func_001EC688(void *, int, int, void *);

extern "C" int func_001EC6D0(SHD *, int, int, VIFS *);

extern "C" int func_001ED960(MAT *, int, VIFS *);

extern "C" void FilterColorRgba8_1ed278(RGBA *);

extern "C" void CopyGlobDmaChain_16A000(GLOBRECBITS *, GLOBENTRYBITS *, int, u32, u32, u32, u32);

extern "C" void func_001EC740_16A000(int, int, u32, u32, u32);

extern "C" void func_001699E8_16A000(GLOBSETEXT *, GLOBRECBITS *, GLOBENTRYBITS *, SUBGLOB *, int, int, int *, SUBMESH **, void *);

extern "C" int B_003DA790;

extern "C" int B_002DEB54;

extern "C" char B_002DEB60[];

extern "C" int D_002BE540[];

extern "C" int D_002BE558[];

extern "C" int D_002BE580;

extern "C" char VU1_START_0[];

extern "C" char D_00000010[];

extern "C" char D_00002E20[];

extern "C" char D_00002E68[];

extern "C" char D_00002EB0[];

extern "C" char D_00002EE8[];

extern "C" char D_00002EF8[];

extern "C" char D_00002F80[];

extern "C" char D_00002FC8[];

extern "C" char D_00003358[];

extern "C" char D_00003628[];

extern "C" char D_000037A8[];

static inline void RelocateQw(u32 *pqw, u32 cb, u32 from, u32 to)
{
    if (pqw != 0 && *pqw >= from && *pqw < from + cb)
        *pqw += to - from;
}

static inline u32 QwRelocated(u32 cb, u32 from, u32 to, u32 qw)
{
    if (qw != 0 && qw >= from && qw < from + cb)
        return qw + (to - from);
    return qw;
}

static inline void *PvAllocSwClearReq(int cb, int cbAlign = 0x10) { ALLOCREQ req; req.cb = cb; req.cbAlign = cbAlign; return AllocateZeroedFrontMemory(&req); }

static inline void *PvAllocSw(int cb, int cbAlign = 0x10) { ALLOCREQ req; req.cb = cb; req.cbAlign = cbAlign; return PvAllocSwImpl__Fi(&req); }

static inline void *PvAllocSwCopyReq(int cb, void *pv, int cbAlign = 0x10) { ALLOCREQ req; req.cb = cb; req.cbAlign = cbAlign; return PvAllocSwCopyImpl__FiPv(&req, pv); }

static inline void *PvAllocStack(int cb, int cbAlign = 0x10) { ALLOCREQ req; req.cb = cb; req.cbAlign = cbAlign; return AllocateBackMemory(&req); }

static inline void *PvAllocStackClear(int cb, int cbAlign = 0x10) { ALLOCREQ req; req.cb = cb; req.cbAlign = cbAlign; return AllocateZeroedBackMemory(&req); }

/* how many weights a vertex holds: at most four */
static inline int CweightVertex(GLOBRECBITS *pglob)
{
    int cweight = pglob->cweight;
    if (cweight <= 3)
        return cweight;
    return 4;
}

/* appends one VIF code word */
static inline void AddVifCode(VIFS *pvifs, u32 code)
{
    *pvifs->pwCur = code;
    pvifs->pwCur++;
}

static inline int MinInt(int first, int second)
{
    if (first < second)
        return first;
    return second;
}

static inline int MaxInt(int first, int second)
{
    if (first > second)
        return first;
    return second;
}

static inline int MaxInt3(int first, int second, int third)
{
    if (first > second && first > third)
        return first;
    return MaxInt(second, third);
}

#define CVTX_BATCH 0x27

extern "C" void LoadGlobFromBrx(GLOBSETEXT *const pglobset, GLOBRECBITS *pglob, GLOBENTRYBITS *pglobi, GLOBLOADINFO *pload, SUBGLOB *psubglob, int cinstance, BufferedStream *pbis)
{
    pglob->grf = pbis->ReadU8();
    int ipsaa = pbis->ReadS16();
    if (ipsaa >= 0)
        pglobi->psaa = (MAT *)pglobset->apsaa[ipsaa];
    if (pglob->grf & GLOBREC_OWNS_DMA)
        pglobi->fDynamic = 1;
    if (pglob->grf & GLOBREC_OID_SHADERS)
        pglobi->fOid = 1;

    CStackFrame frame;
    VIFS vifs;
    VIFS vifsRefs;
    AllocateTempPacketBuffer(&vifs, 0x2000);
    pglobi->cqwBefore = B_003DA790;
    u8 *pbRef = vifs.pbCur;

    if (pglob->grf & GLOBREC_OWNS_DMA) {
        AddDmaCnt__4DMAS(&vifs);
        pglobset->grf |= 1L << 32;
    } else {
        AllocateTempPacketBuffer(&vifsRefs, 0x800);
        if (FIsBasicDerivedFrom(pglobset->palo, 0x31) && !(pglob->grf & GLOBREC_LINKED) && (u8)(pglob->c0 - 7) >= 2
            && pglob->f4 == FLT_MAX && B_003DD490.field_0x3E40 == 0) {
            pglobi->fMatrixInChain = 1;
            float avec[4];
            avec[0] = 1.0f;
            avec[1] = 1.0f;
            avec[2] = 0;
            avec[3] = 0;
            AddDmaCnt__4DMAS(&vifsRefs);
            AddVifUnpack__4VIFS3UPKiPvi(&vifsRefs, 0xC, 4, &pglobi->pxf->matWorld, 0);
            AddVifUnpack__4VIFS3UPKiPvi(&vifsRefs, 0xC, 1, avec, 8);
            EndDmaCnt__4DMAS(&vifsRefs);
        }
    }

    FGFN *pfgfn;
    UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xC, 1, 9, 0, &pfgfn);
    BuildCmFgfn__FP2CMfP4FGFN(&B_002DDF40, pload->sFog, pfgfn);

    pglob->cweight = pbis->ReadU8();
    pglobi->aweight = (GLOBWEIGHT *)PvAllocSwClearReq(pglob->cweight * sizeof(GLOBWEIGHT));
    for (int iweight = 0; iweight < pglob->cweight; iweight++) {
        GLOBWEIGHT *pweight = &pglobi->aweight[iweight];
        pweight->oid = pbis->ReadS32();
        pweight->ref = pbis->ReadS16();
    }

    int cqw = (pglob->grf & GLOBREC_OWNS_DMA) ? 0x21 : 0x15;
    if (pglob->cweight != 0) {
        pglob->base = cqw;
        cqw += pglob->cweight * 4;
    }

    FOGDESC fog;
    fog.ifog = pbis->ReadS8();
    if (fog.ifog != -1) {
        ReadBufferedQuadratic(pbis, &fog.quadratic0);
        ReadBufferedRange(pbis, fog.range);
        pbis->ReadVector3((VECTOR *)fog.vec);
        fog.quadratic1 *= 1.0f / 127.0f;
        fog.quadratic2 *= 1.0f / (127.0f * 127.0f);
        fog.fOwnsDma = pglob->grf & GLOBREC_OWNS_DMA;
    }

    COLORMAP *pcolormap = func_0016C8E0_16A000(pglobset, pbis);

    if (pglob->grf & GLOBREC_LINKED) {
        GLOBLINK link;
        memset(&link, 0, sizeof(link));
        link.oid = pbis->ReadS32();
        link.ifog = pbis->ReadS8();
        if (link.ifog != -1) {
            link.afog[0] = pbis->ReadFloat();
            link.afog[1] = pbis->ReadFloat();
            link.afog[2] = pbis->ReadFloat();
            link.afog[3] = pbis->ReadFloat();
            ReadBufferedMatrix4(pbis, &link.mat);
        }
        link.cmat = pbis->ReadU8();
        link.fRelative = pbis->ReadU8();
        link.fPlain = pbis->ReadU8();
        GLOBLINK *plink = (GLOBLINK *)PvAllocSwCopyReq(sizeof(link), &link);
        plink->palo = *(int *)pglobset;
        plink->pglobi = pglobi;
        plink->grf = plink->cmat;
        if (plink->fRelative != 0)
            plink->grf |= 0x100;
        if (plink->fPlain != 0)
            plink->grf |= 0x200;
        InitSl(&plink->psleFirst, 0x18);
        plink->cqw = cqw;
        if (plink->fRelative != 0)
            cqw += plink->cmat * 4;
        if (plink->fPlain != 0)
            cqw += plink->cmat * 4;
        pglobi->plink = plink;
        plink->pglinkNext = pglobset->plinkFirst;
        pglobset->plinkFirst = plink;
    }

    int csubglob = pbis->ReadS16();
    VIFS vifsBatch;
    int *apbatch[0x400];
    int cbatch = 0;
    if (!(pglob->grf & GLOBREC_OWNS_DMA)) {
        AllocateTempPacketBuffer(&vifsBatch, 0x2000);
        AddDmaCnt__4DMAS(&vifsBatch);
    }
    int *acsm = (int *)PvAllocStackClear(csubglob * sizeof(int));
    SUBMESH **aasm = (SUBMESH **)PvAllocStackClear(csubglob * sizeof(SUBMESH *));

    for (int isubglob = 0; isubglob < csubglob; isubglob++) {
        int csm = pbis->ReadU8();
        SUBMESH *asubmesh = (SUBMESH *)PvAllocStackClear(csm * sizeof(SUBMESH));
        acsm[isubglob] = csm;
        aasm[isubglob] = asubmesh;
        BATCHDESC *pbatchDesc;
        UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xD, 0xB, 0xA, 0, &pbatchDesc);
        memset(pbatchDesc, 0, sizeof(*pbatchDesc));
        switch (isubglob) {
        case 0:
            pbatchDesc->flags = (UNPACKFLAGS){ 1 };
            switch (pload->mode) {
            case 0:
                pbatchDesc->flags.grf |= 0x100;
                break;
            case 1:
                pbatchDesc->flags.grf |= 0x200;
                break;
            case 2:
                pbatchDesc->flags.grf |= 0x400;
                break;
            }
            break;
        case 1:
            pbatchDesc->flags = (UNPACKFLAGS){ 4 };
            break;
        }
        pbatchDesc->oid = pglobi->oid;
        if (pglob->grf & GLOBREC_OWNS_DMA)
            pbatchDesc->flags.grf |= 2;
        if (pglob->grf & 0x10)
            pbatchDesc->flags.grf |= 0x80;
        if (pglobi->plink != 0) {
            pbatchDesc->field_0xC = pglobi->plink->grf;
            pbatchDesc->field_0xE = pglobi->plink->cqw;
        }
        if (pglob->cweight != 0)
            pbatchDesc->field_0xE = pglob->base;

        int cvtx = 0;
        for (int ism = 0; ism < csm; ism++) {
            SUBMESH *psm = &asubmesh[ism];
            int aread[3];
            ReadBufferedStreamBytes(pbis, sizeof(aread), aread);
            psm->cvtx = aread[0];
            psm->pshd = PshdFromIndex(aread[1]);
            psm->grf = aread[2];
            if (pglobi->psaa != 0 && pglobi->psaa->FUsable(psm->pshd))
                psm->pmat = pglobi->psaa;
            if (psm->pmat == 0) {
                if (psm->pshd->pmat != 0 && psm->pshd->pmat->FUsable(psm->pshd))
                    psm->pmat = psm->pshd->pmat;
            }
            if (psm->pmat != 0) {
                if (psm->pmat->grf & 1)
                    psm->grf |= 0x10;
                if (psm->pmat->grf & 2)
                    psm->grf |= 8;
            }
            if (psm->grf & 0x20)
                psm->aipos = (int *)PvAllocStackClear(psm->cvtx * sizeof(int));
            cvtx += psm->cvtx;
            if (B_002DEB54 != 0)
                psm->grf &= ~2;
            switch (psm->pshd->kind) {
            case 3:
                psm->grf |= 6;
                break;
            case 7:
                if (!(psm->pshd->grf & 0x20))
                    psm->grf |= 4;
                break;
            }
        }

        CStackFrame frame2;
        int cpos = pbis->ReadU8();
        VECTOR3 *apos = (VECTOR3 *)PvAllocStack(cpos * sizeof(VECTOR3));
        ReadBufferedStreamBytes(pbis, cpos * sizeof(VECTOR3), apos);
        UV *auv = (UV *)PvAllocStack(cpos * sizeof(UV));
        ReadBufferedStreamBytes(pbis, cpos * sizeof(UV), auv);
        VECTOR3 *anormal = (VECTOR3 *)PvAllocStack(cpos * sizeof(VECTOR3));
        ReadBufferedStreamBytes(pbis, cpos * sizeof(VECTOR3), anormal);
        RGBA *argba = (RGBA *)PvAllocStack(cpos * sizeof(RGBA));
        ReadBufferedStreamBytes(pbis, cpos * sizeof(RGBA), argba);
        for (RGBA *prgba = argba; prgba < argba + cpos; prgba++)
            FilterColorRgba8_1ed278(prgba);

        int cweight = pbis->ReadS8();
        if (pglob->c0 < 9) {
            if (pglob->c0 >= 3)
                cweight = 1;
        }

        u8 *aweight;
        if (pglob->cweight != 0) {
            for (int iweight = 0; iweight < 4; iweight++)
                pbatchDesc->aweight[iweight] = (u16)pglob->base + pbis->ReadU8() * 4;
            aweight = (u8 *)PvAllocStack(CweightVertex(pglob) * cpos);
            ReadBufferedStreamBytes(pbis, CweightVertex(pglob) * cpos, aweight);
        } else {
            aweight = 0;
        }

        u8 *aipos = (u8 *)PvAllocStack(cvtx);
        ReadBufferedStreamBytes(pbis, cvtx, aipos);
        int cbBits = ((cvtx + 31) / 32) * 4;
        u32 *abits = (u32 *)PvAllocStack(cbBits);
        ReadBufferedStreamBytes(pbis, cbBits, abits);
        u32 *pbits = abits;
        u32 bitMask = 1;
        int fAll = (pglob->grf & (GLOBREC_OWNS_DMA | GLOBREC_LINKED)) || pglob->cweight != 0 || fog.ifog != -1;
        int fNoMat = !fAll && asubmesh[0].pmat == 0 && asubmesh[1].pmat == 0;

        int qw = cqw;
        pbatchDesc->cqw = cqw;
        VTXREF *avtxref;
        if (pglob->cweight == 0 && !(pglob->grf & GLOBREC_OWNS_DMA) && fog.ifog == -1) {
            avtxref = 0;
        } else if (pglob->grf & GLOBREC_SAVE_SUBMESHES) {
            u8 *pipos = aipos;
            avtxref = (VTXREF *)PvAllocStack(cvtx * sizeof(VTXREF));
            VTXREF *pvtxref = avtxref;
            for (int ism = 0; ism < csm; ism++) {
                SUBMESH *psm = &asubmesh[ism];
                psm->cvtxUnique = 0;
                for (int ivtx = 0; ivtx < psm->cvtx; ivtx++) {
                    pvtxref->ipos = *pipos++;
                    pvtxref->ivtxFirst = ivtx;
                    pvtxref->ivtx = ivtx;
                    pvtxref->psm = psm;
                    pvtxref->psmFirst = psm;
                    pvtxref++;
                }
            }
        } else {
            VTXREF **apvtxrefFirst = (VTXREF **)PvAllocStackClear(cpos * sizeof(VTXREF *));
            avtxref = (VTXREF *)PvAllocStack(cvtx * sizeof(VTXREF));
            VTXREF *pvtxref = avtxref;
            for (int ism = 0; ism < csm; ism++)
                asubmesh[ism].cvtxUnique = asubmesh[ism].cvtx;
            u8 *pipos = aipos + cvtx;
            SUBMESH *psmUnique = &asubmesh[csm - 1];
            for (int ism = csm - 1; ism >= 0; ism--) {
                SUBMESH *psm = &asubmesh[ism];
                for (int ivtx = psm->cvtx; --ivtx >= 0; ) {
                    int ipos = *--pipos;
                    if (apvtxrefFirst[ipos] != 0) {
                        *pvtxref = *apvtxrefFirst[ipos];
                    } else {
                        pvtxref->psmFirst = psmUnique;
                        pvtxref->ipos = ipos;
                        pvtxref->ivtxFirst = --psmUnique->cvtxUnique;
                        apvtxrefFirst[ipos] = pvtxref;
                        if (psmUnique->cvtxUnique == 0)
                            psmUnique--;
                    }
                    pvtxref->ivtx = ivtx;
                    pvtxref->psm = psm;
                    pvtxref++;
                }
                if (!fAll) {
                    psmUnique = &asubmesh[ism - 1];
                    memset(apvtxrefFirst, 0, cpos * sizeof(VTXREF *));
                }
            }
            qsort(avtxref, cvtx, sizeof(VTXREF), func_00169988_16A000);
        }

        if (fog.ifog != -1) {
            pbatchDesc->adesc[0].qwFog = pbatchDesc->adesc[1].qwFog = cqw;
            qw = cqw + 3;
            AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 3, &fog, pbatchDesc->adesc[0].qwFog);
        }

        int ism;
        u8 *pipos = aipos;
        for (ism = 0; ism < csm; ism++) {
            SUBMESH *psm = &asubmesh[ism];
            SUBMESHDESC *pdesc = &pbatchDesc->adesc[ism];
            pdesc->cvtxFlagged = psm->cvtx | 0x8000;
            pdesc->field_0x18 = psm->pshd->field_0x14;
            pdesc->cframe = psm->pshd->cframe;
            for (int ilayer = 0; ilayer < 3; ilayer++) {
                for (int ismPrev = 0; ismPrev < ism; ismPrev++) {
                    SUBMESH *psmPrev = &asubmesh[ismPrev];
                    SUBMESHDESC *pdescPrev = &pbatchDesc->adesc[ismPrev];
                    if (psm->pshd == psmPrev->pshd && (psm->grf >> ilayer) & 1 && (psmPrev->grf >> ilayer) & 1) {
                        pdesc->aqwLayer[ilayer] = pdescPrev->aqwLayer[ilayer];
                        break;
                    }
                }
            }
            for (int ilayer = 0; ilayer < 3; ilayer++) {
                if (pdesc->aqwLayer[ilayer] == 0 && (psm->grf >> ilayer) & 1) {
                    if (pglob->grf & GLOBREC_OID_SHADERS) {
                        for (int ioid = pglobset->coid; --ioid >= 0; )
                            qw += func_001EC6D0(PshdFindShader__F3OID(pglobset->aoid[ioid]), ilayer, qw, &vifs);
                    }
                    pdesc->aqwLayer[ilayer] = qw;
                    qw += func_001EC688(psm->pshd, ilayer, qw, &vifs);
                }
            }
            if (psm->pmat != 0) {
                for (int ismPrev = 0; ismPrev < ism; ismPrev++) {
                    SUBMESHDESC *pdescPrev = &pbatchDesc->adesc[ismPrev];
                    SUBMESH *psmPrev = &asubmesh[ismPrev];
                    if (psm->pmat == psmPrev->pmat) {
                        pdesc->qwMat = pdescPrev->qwMat;
                        break;
                    }
                }
                if (pdesc->qwMat == 0) {
                    pdesc->qwMat = qw;
                    qw += func_001ED960(psm->pmat, qw, &vifs);
                }
            }
            qw++;
            pdesc->base = qw;
            qw += psm->cvtx * 4;
            pdesc->next = qw;
            pdesc->mid = pdesc->base + ((psm->cvtx / 2 & ~3) + 2) * 4;
            if (avtxref != 0)
                pdesc->unique = pdesc->base + psm->cvtxUnique * 4;
            if (pglob->cweight != 0) {
                pdesc->qwWeight = qw;
                qw += psm->cvtx - psm->cvtxUnique;
                if (pglob->grf & GLOBREC_OWNS_DMA)
                    pbatchDesc->flags.grf |= 0x20;
                else
                    pbatchDesc->flags.grf |= 0x10;
            }
            if (psm->pshd->kind == 3 && pbatchDesc->qwMscal == 0) {
                pbatchDesc->adesc[0].field_0xE = pbatchDesc->adesc[1].field_0xE = qw;
                qw += func_001EC688(psm->pshd, 3, qw, &vifs);
                u16 *pmscal;
                UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 1, 1, qw, 0, &pmscal);
                *pmscal = qw + 2;
                pbatchDesc->qwMscal = qw;
                qw += 0x1A;
            }
            if (fog.ifog != -1) {
                if (pglob->grf & GLOBREC_OWNS_DMA) {
                    pdesc->qwNormal = pdesc->unique + 1;
                } else {
                    pdesc->qwNormal = qw;
                    int cvtxFog = psm->cvtx - psm->cvtxUnique;
                    qw += cvtxFog;
                    UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0x1E, cvtxFog, pdesc->qwNormal, 0, &psm->argbaNormal);
                }
            }
            if (pglobi->plink != 0) {
                pdesc->qwWeight = qw;
                qw += pglobi->plink->cmat * psm->cvtx;
                pbatchDesc->flags.grf |= 0x40;
            }
            AddVifStcycl__4VIFSii(&vifs, 1, 4);
            if ((pglob->grf & GLOBREC_OWNS_DMA) || pglob->cweight != 0 || fog.ifog != -1)
                UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0x19, psm->cvtx, pdesc->base, 0, &psm->auvl);
            else
                UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0x15, psm->cvtx, pdesc->base, 0, &psm->ast);
            if (pglob->grf & GLOBREC_OWNS_DMA) {
                if (psm->cvtxUnique < psm->cvtx) {
                    UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0x1E, psm->cvtx - psm->cvtxUnique, pdesc->unique + 1, 0, &psm->argbaNormal);
                    UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xE, psm->cvtx - psm->cvtxUnique, pdesc->unique + 2, 0, &psm->argbaLight);
                }
            } else {
                Align__4VIFSi(&vifs, 0);
                AddDmaRefs__4DMASiP2QW(&vifsRefs, (vifs.pbCur - pbRef) >> 4, pbRef);
                pbRef = vifs.pbCur;
                AddDmaCnt__4DMAS(&vifsRefs);
                UnpackHelper__4VIFS3UPKiiPiPPUi(&vifsRefs, 0xF, psm->cvtx, pdesc->base + 1, 0, &psm->apixel);
                if ((psm->grf & 2) && psm->pshd->kind != 3)
                    UnpackHelper__4VIFS3UPKiiPiPPUi(&vifsRefs, 0xF, psm->cvtx, pdesc->base + 2, 0, &psm->apixel2);
                if (cweight != 0 || psm->apixel2 != 0) {
                    AddVifStmask__4VIFSUi(&vifsRefs, 0x3F3F3F3F);
                    if (cweight != 0)
                        UnpackHelper__4VIFS3UPKiiPiPPUi(&vifsRefs, 2, psm->cvtx, pdesc->base + 1, 0, &psm->aalpha);
                    if (psm->apixel2 != 0)
                        UnpackHelper__4VIFS3UPKiiPiPPUi(&vifsRefs, 2, psm->cvtx, pdesc->base + 2, 0, &psm->aalpha2);
                    AddVifStmask__4VIFSUi(&vifsRefs, 0);
                }
                EndDmaCnt__4DMAS(&vifsRefs);
            }
            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xC, psm->cvtx, pdesc->base + 3, 0, &psm->apos);
            AddVifStcycl__4VIFSii(&vifs, 1, 1);
            if (pglob->cweight != 0 && psm->cvtxUnique < psm->cvtx) {
                if (pglob->cweight < 4) {
                    WriteVifStrow(&vifs, B_002DEB60);
                    AddVifStmask__4VIFSUi(&vifs, D_002BE540[CweightVertex(pglob)]);
                }
                UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, D_002BE558[CweightVertex(pglob)], psm->cvtx - psm->cvtxUnique, pdesc->qwWeight, 0, &psm->aweight);
                if (pglob->cweight < 4)
                    AddVifStmask__4VIFSUi(&vifs, 0);
            }
            if (pglobi->plink != 0) {
                int qwMat = pdesc->qwWeight;
                SLE *psle = (SLE *)PvAllocSwClearReq(sizeof(SLE));
                AppendSlEntry(&pglobi->plink->psleFirst, psle);
                psle->cvtx = psm->cvtx;
                psle->apos = (u32)psm->apos;
                for (int imat = 0; imat < pglobi->plink->cmat; imat++) {
                    UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xC, psm->cvtx, qwMat, 0, &psle->aptr[imat]);
                    memset((void *)psle->aptr[imat], 0, psm->cvtx << 4);
                    qwMat += psm->cvtx;
                }
            }

            if (!(pglob->grf & GLOBREC_OWNS_DMA)) {
                int type = psm->pshd->kind;
                if (type != 1 && type != 7) {
                    Pixel5551 *ppixel = (Pixel5551 *)psm->apixel;
                    u8 *palpha = psm->aalpha;
                    for (int ivtx = 0; ivtx < psm->cvtx; ivtx++) {
                        Pixel5551 *ppixelOut = ppixel++;
                        int ipos = pipos[ivtx];
                        RGBA rgba = argba[ipos];
                        RGBA rgbaShd = psm->pshd->rgba8;
                        u8 alpha = (rgba.a * rgbaShd.a + 0xFF) / 0x1FE;
                        u8 red = (rgba.r * rgbaShd.r + 0xFF) / 0x100;
                        u8 green = (rgba.g * rgbaShd.g + 0xFF) / 0x100;
                        u8 blue = (rgba.b * rgbaShd.b + 0xFF) / 0x100;
                        *ppixelOut = PackPixel(red, green, blue, alpha);
                        if (palpha != 0)
                            *palpha++ = alpha;
                    }
                } else {
                    if (D_002BE580 != 0 || !(psm->grf & 0x20)) {
                        for (int ivtxBatch = 0; ivtxBatch < psm->cvtx; ivtxBatch += CVTX_BATCH) {
                            int cvtxBatch = MinInt(CVTX_BATCH, psm->cvtx - ivtxBatch);
                            int *pbatch;
                            VECTOR3 *pnormalOut;
                            RGBA *prgbaOut;
                            VECTOR3 *pposOut;
                            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifsBatch, 0xC, 3, 0x307, 0, &pbatch);
                            pbatch[0] = 0x30A;
                            pbatch[1] = pbatch[0] + cvtxBatch * 3;
                            pbatch[2] = pbatch[1];
                            pbatch[3] = pbatch[2] + cvtxBatch;
                            pbatch[4] = pbatch[3] + cvtxBatch;
                            pbatch[5] = (int)(psm->apixel + ivtxBatch);
                            pbatch[6] = (int)(psm->apixel2 + ivtxBatch);
                            if (cweight != 0)
                                pbatch[8] = (int)(psm->aalpha + ivtxBatch);
                            else
                                pbatch[8] = 0;
                            pbatch[9] = (int)(psm->aalpha2 + ivtxBatch);
                            ((float *)pbatch)[7] = psm->pshd->field_0x14 * (1.0f / 4096.0f);
                            apbatch[cbatch++] = pbatch;
                            AddVifStcycl__4VIFSii(&vifsBatch, 1, 3);
                            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifsBatch, 8, cvtxBatch, 0x30A, 0, &pnormalOut);
                            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifsBatch, 0xE, cvtxBatch, 0x30B, 0, &prgbaOut);
                            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifsBatch, 8, cvtxBatch, 0x30C, 0, &pposOut);
                            AddVifStcycl__4VIFSii(&vifsBatch, 1, 1);
                            for (int ivtx = 0; ivtx < cvtxBatch; ivtx++) {
                                int ipos = pipos[ivtxBatch + ivtx];
                                *pnormalOut++ = anormal[ipos];
                                *pposOut++ = apos[ipos];
                                RGBA rgba = argba[ipos];
                                RGBA rgbaShd = psm->pshd->rgba8;
                                rgba.r = (rgba.r * rgbaShd.r + 0xFF) / 0x100;
                                rgba.g = (rgba.g * rgbaShd.g + 0xFF) / 0x100;
                                rgba.b = (rgba.b * rgbaShd.b + 0xFF) / 0x100;
                                rgba.a = (rgba.a * rgbaShd.a + 0xFF) / 0x1FE;
                                *prgbaOut++ = rgba;
                            }
                            AddVifMscal__4VIFSPv(&vifsBatch, D_00000010);
                            AddVifCode(&vifsBatch, 0x90000000);
                        }
                    }
                }
            }

            for (int ivtx = 0; ivtx < psm->cvtx; ivtx++) {
                int ipos = pipos[ivtx];
                if (pglob->cweight == 0) {
                    *(VECTOR3 *)psm->apos[ivtx] = apos[ipos];
                } else if (ivtx < psm->cvtxUnique) {
                    psm->apos[ivtx][0] = psm->apos[ivtx][1] = psm->apos[ivtx][2] = -1.0f;
                }
                if (*pbits & bitMask)
                    psm->apos[ivtx][3] = pfgfn->duFogBias + 4096.0f;
                else
                    psm->apos[ivtx][3] = pfgfn->duFogBias;
                bitMask <<= 1;
                if (bitMask == 0) {
                    pbits++;
                    bitMask = 1;
                }
                if (psm->auvl != 0) {
                    psm->auvl[ivtx].u = (int)(auv[ipos].u * 4096.0f + 0.5f);
                    psm->auvl[ivtx].v = (int)(auv[ipos].v * 4096.0f + 0.5f);
                } else {
                    psm->ast[ivtx].s = (int)(auv[ipos].u * 4096.0f + 0.5f);
                    psm->ast[ivtx].t = (int)(auv[ipos].v * 4096.0f + 0.5f);
                }
                if (psm->grf & 0x20) {
                    psm->aipos[ivtx] = ipos;
                    COLORSET *pset = &pcolormap->aset[pcolormap->aiset[isubglob]];
                    COLORENTRY *pentry = &pset->aentry[ipos];
                    psm->apixel[ivtx] = pentry->pixel;
                    psm->apixel2[ivtx] = pentry->pixel2;
                    psm->aalpha2[ivtx] = pentry->alpha;
                    if (psm->aalpha != 0) {
                        RGBA rgba = argba[ipos];
                        RGBA rgbaShd = psm->pshd->rgba8;
                        psm->aalpha[ivtx] = (rgba.a * rgbaShd.a + 0xFF) / 0x1FE;
                    }
                }
            }
            pipos += psm->cvtx;

            if (!fAll) {
                if (ism == 0) {
                    AddVifMscal__4VIFSPv(&vifs, VU1_START_0);
                    if (pglob->c0 == 0xB || pglob->c0 == 0xD) {
                        AddVifMscal__4VIFSPv(&vifs, D_00003628);
                    } else {
                        char *pmscal;
                        switch (isubglob) {
                        case 0:
                            pmscal = fNoMat ? D_00002E20 : D_00002EF8;
                            break;
                        case 1:
                            pmscal = fNoMat ? D_00002E68 : D_00002F80;
                            break;
                        default:
                            pmscal = fNoMat ? D_00002EB0 : D_00002FC8;
                            break;
                        }
                        AddVifMscal__4VIFSPv(&vifs, pmscal);
                    }
                } else if (pglob->c0 == 0xB || pglob->c0 == 0xD) {
                    AddVifMscal__4VIFSPv(&vifs, D_000037A8);
                } else {
                    AddVifMscal__4VIFSPv(&vifs, fNoMat ? D_00002EE8 : D_00003358);
                }
            }
        }

        if (fAll) {
            AddVifMscal__4VIFSPv(&vifs, VU1_START_0);
            if (pglob->c0 == 0xB || pglob->c0 == 0xD) {
                AddVifMscal__4VIFSPv(&vifs, D_00003628);
                AddVifMscal__4VIFSPv(&vifs, D_000037A8);
            } else {
                switch (isubglob) {
                case 0:
                    AddVifMscal__4VIFSPv(&vifs, D_00002EF8);
                    break;
                case 1:
                    AddVifMscal__4VIFSPv(&vifs, D_00002F80);
                    break;
                default:
                    AddVifMscal__4VIFSPv(&vifs, D_00002FC8);
                    break;
                }
                AddVifMscal__4VIFSPv(&vifs, D_00003358);
            }
        }

        if (avtxref != 0) {
            VTXREF *pvtxrefMax = avtxref + cvtx;
            SUBMESH *psmPrev = 0;
            for (VTXREF *pvtxref = avtxref; pvtxref < pvtxrefMax; pvtxref++) {
                SUBMESH *psm = pvtxref->psm;
                SUBMESHDESC *pdesc = &pbatchDesc->adesc[psm - asubmesh];
                if (psmPrev != pvtxref->psmFirst) {
                    psmPrev = pvtxref->psmFirst;
                    SUBMESHDESC *pdescFirst = &pbatchDesc->adesc[psmPrev - asubmesh];
                    pdescFirst->link = pdesc->base + pvtxref->ivtx * 4;
                }
                int link;
                if (pvtxref == pvtxrefMax - 1 || pvtxref[1].psmFirst != psmPrev) {
                    link = 0;
                } else {
                    SUBMESHDESC *pdescNext = &pbatchDesc->adesc[pvtxref[1].psm - asubmesh];
                    link = pdescNext->base + pvtxref[1].ivtx * 4;
                    if ((pvtxref->ivtxFirst ^ pvtxref[1].ivtxFirst) == 0)
                        link |= 0x8000;
                }
                psm->auvl[pvtxref->ivtx].link = link;
            }
            for (VTXREF *pvtxref = avtxref; pvtxref < pvtxrefMax; ) {
                int ipos = pvtxref->ipos;
                SUBMESH *psm = pvtxref->psmFirst;
                int ivtx = pvtxref->ivtxFirst;
                RGBA rgba = argba[ipos];
                int maxChannel = MaxInt3(rgba.r, rgba.g, rgba.b);
                float brightness = maxChannel * (1.0f / 255.0f);
                if (psm->argbaNormal != 0) {
                    brightness *= 127.0f;
                    VECTOR3 *pnormal = &anormal[ipos];
                    RGBA *pout = &psm->argbaNormal[ivtx - psm->cvtxUnique];
                    pout->r = (int)(pnormal->x * 127.0f);
                    pout->g = (int)(pnormal->y * 127.0f);
                    pout->b = (int)(pnormal->z * 127.0f);
                    pout->a = (int)brightness;
                }
                if (psm->argbaLight != 0) {
                    RGBA rgbaShd = psm->pshd->rgba8;
                    RGBA *pout = &psm->argbaLight[ivtx - psm->cvtxUnique];
                    pout->r = (rgba.r * rgbaShd.r + 0xFF) / 0x200;
                    pout->g = (rgba.g * rgbaShd.g + 0xFF) / 0x200;
                    pout->b = (rgba.b * rgbaShd.b + 0xFF) / 0x200;
                    pout->a = (rgba.a * rgbaShd.a + 0xFF) / 0x1FE;
                }
                if (pglob->cweight != 0) {
                    *(VECTOR3 *)psm->apos[ivtx] = apos[ipos];
                    CopyAb__FPvT0Ui(psm->aweight + (ivtx - psm->cvtxUnique) * CweightVertex(pglob), aweight + ipos * CweightVertex(pglob), CweightVertex(pglob));
                }
                pvtxref++;
                while (pvtxref < pvtxrefMax && pvtxref->psmFirst == psm && pvtxref->ivtxFirst == ivtx)
                    pvtxref++;
            }
        }
    }

    u32 cqwDetach;
    u32 qwFrom;
    u32 qwTo;
    if (pglob->grf & GLOBREC_OWNS_DMA) {
        EndDmaCnt__4DMAS(&vifs);
        AddDmaRet__4DMAS(&vifs);
        DMAS_DetachCopyPermanent(&vifs, &cqwDetach, &qwFrom, &qwTo);
        pglob->dma = cqwDetach;
        pglobi->pvDma = qwTo;
    } else {
        Align__4VIFSi(&vifs, 0);
        AddDmaRefs__4DMASiP2QW(&vifsRefs, (vifs.pbCur - pbRef) >> 4, pbRef);
        AddDmaRet__4DMAS(&vifsRefs);
        DMAS_DetachCopyPermanent(&vifs, &cqwDetach, &qwFrom, &qwTo);
        if (pglobi->psaa != 0) {
            pglobi->psaa->cqwDetach = cqwDetach;
            pglobi->psaa->qwTo = qwTo;
        }
        CopyGlobDmaChain_16A000(pglob, pglobi, (u32)(vifsRefs.pbCur - vifsRefs.pbBase) >> 4, (u32)vifsRefs.pbBase, cqwDetach, qwTo, qwFrom);
        if (cbatch > 0) {
            EndDmaCnt__4DMAS(&vifsBatch);
            AddDmaRet__4DMAS(&vifsBatch);
            pload->cqwBatch = (u32)(vifsBatch.pbCur - vifsBatch.pbBase) >> 4;
            pglob->pvDmaBatch = PvAllocSwCopyReq(pload->cqwBatch << 4, vifsBatch.pbBase);
        }
    }
    if (pcolormap != 0)
        pglobset->field_0x4C = B_003DD490.frame;
    pglobi->cqwAfter = B_003DA790;
    func_001EC740_16A000(pglobi->cqwBefore, pglobi->cqwAfter, cqwDetach << 4, qwFrom, qwTo);

    if (pglobi->plink != 0) {
        for (SLE *psle = pglobi->plink->psleFirst; psle != 0; psle = psle->next) {
            RelocateQw(&psle->apos, cqwDetach << 4, qwFrom, qwTo);
            for (int imat = 0; imat < pglobi->plink->cmat; imat++)
                RelocateQw(&psle->aptr[imat], cqwDetach << 4, qwFrom, qwTo);
        }
    }

    if (pglob->grf & GLOBREC_SAVE_SUBMESHES) {
        int csmTotal = 0;
        for (int isubglob = 0; isubglob < csubglob; isubglob++)
            csmTotal += acsm[isubglob];
        SAVEDGLOB *psaved = (SAVEDGLOB *)PvAllocSwClearReq(sizeof(SAVEDGLOB));
        psaved->next = pglobset->psavedFirst;
        pglobset->psavedFirst = psaved;
        psaved->pglob = pglob;
        psaved->csm = csmTotal;
        psaved->asubmesh = (SAVEDSUBMESH *)PvAllocSw(csmTotal * sizeof(SAVEDSUBMESH));
        SAVEDSUBMESH *psavedsubmesh = psaved->asubmesh;
        for (int isubglob = 0; isubglob < csubglob; isubglob++) {
            SUBMESH *psm = aasm[isubglob];
            for (int ism = 0; ism < acsm[isubglob]; ism++) {
                psavedsubmesh->cvtx = psm->cvtx;
                psavedsubmesh->grf = psm->grf;
                psavedsubmesh->apos = QwRelocated(cqwDetach << 4, qwFrom, qwTo, (u32)psm->apos);
                psavedsubmesh->ast = QwRelocated(cqwDetach << 4, qwFrom, qwTo, (u32)psm->ast);
                psavedsubmesh->auvl = QwRelocated(cqwDetach << 4, qwFrom, qwTo, (u32)psm->auvl);
                psavedsubmesh->argbaLight = QwRelocated(cqwDetach << 4, qwFrom, qwTo, (u32)psm->argbaLight);
                psavedsubmesh->argbaNormal = QwRelocated(cqwDetach << 4, qwFrom, qwTo, (u32)psm->argbaNormal);
                psavedsubmesh->field_0x1C = 0;
                psm++;
                psavedsubmesh++;
            }
        }
    }

    func_001699E8_16A000(pglobset, pglob, pglobi, psubglob, cinstance, csubglob, acsm, aasm, pbis);
}

extern "C" int ReadBufferedU16_16C8E0(BufferedStream *);
extern "C" int ReadBufferedS16_16C8E0(BufferedStream *);
extern "C" int ReadBufferedU8_16C8E0(BufferedStream *);
extern "C" void *AllocateZeroedBackMemory_16C8E0(ALLOCREQ *);
extern "C" void FilterColorRgba5551_1ed1a8(void *);

extern "C" COLORMAP *func_0016C8E0(GLOBSET *, BufferedStream *pbis)
{
    COLORMAP *pmap = 0;
    int cset = ReadBufferedU16_16C8E0(pbis);
    if (cset != 0) {
        ALLOCREQ req;
        req.cb = 0xC;
        req.cbAlign = 0x10;
        pmap = (COLORMAP *)AllocateZeroedBackMemory_16C8E0(&req);
        pmap->cset = cset;
        req.cb = cset * 8;
        req.cbAlign = 0x10;
        pmap->aset = (COLORSET *)AllocateZeroedBackMemory_16C8E0(&req);
        for (int iset = 0; iset < pmap->cset; iset++) {
            COLORSET *pset = &pmap->aset[iset];
            int centry = ReadBufferedU16_16C8E0(pbis);
            req.cb = centry * 6;
            req.cbAlign = 0x10;
            pset->aentry = (COLORENTRY *)AllocateZeroedBackMemory_16C8E0(&req);
            for (int ientry = 0; ientry < centry; ientry++) {
                COLORENTRY *pentry = (COLORENTRY *)((char *)pset->aentry + ientry * 6);
                u16 *ppixel2 = &pentry->pixel2;
                pentry->pixel = ReadBufferedU16_16C8E0(pbis);
                *ppixel2 = ReadBufferedU16_16C8E0(pbis);
                pentry->alpha = ReadBufferedU8_16C8E0(pbis);
                FilterColorRgba5551_1ed1a8(&pentry->pixel);
                FilterColorRgba5551_1ed1a8(ppixel2);
            }
        }
        int csubglob = ReadBufferedU16_16C8E0(pbis);
        req.cb = csubglob * 4;
        req.cbAlign = 0x10;
        pmap->aiset = (int *)AllocateZeroedBackMemory_16C8E0(&req);
        for (int isubglob = 0; isubglob < csubglob; isubglob++)
            pmap->aiset[isubglob] = ReadBufferedS16_16C8E0(pbis);
    }
    return pmap;
}

/* the per-pass unpack descriptor of the indexed and streamed loaders, cleared first */
struct PASSDESC { UNPACKFLAGS flags; u16 w0[9]; u16 ashd[2]; u16 aweight[4]; };

/* LoadGlobStreamedFromBrx's locals, in one struct to keep their order on the stack */
struct STREAMFRAME {
    char vifs[0x30];
    int frame;
    u8 unknown_0x44[0xC];
    ALLOCREQ req;
    u8 unknown_0x58[8];
};

extern "C" void c16CAA0__4VIFS(void *);

extern "C" void AllocateTempPacketBuffer_16CAA0(void *, int);

extern "C" void AddDmaCnt__4DMAS_16CAA0(void *);

extern "C" unsigned ReadBufferedU8_16CAA0(BufferedStream *);

extern "C" int ReadBufferedU16_16CAA0(BufferedStream *);

extern "C" int ReadBufferedS16_16CAA0(BufferedStream *);

extern "C" int ReadBufferedS32_16CAA0(BufferedStream *);

extern "C" void *AllocateZeroedFrontMemory_16CAA0(ALLOCREQ *);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi_16CAA0(void *, int, int, int, int, PASSDESC **);

extern "C" void AddVifStcycl__4VIFSii_16CAA0(void *, int, int);

extern "C" void VIFS_AddVifUnpackFromStream(void *, int, int, BufferedStream *, int);

extern "C" void WriteVifStrow_16CAA0(void *, void *);

extern "C" void AddVifStmask__4VIFSUi_16CAA0(void *, int);

extern "C" void AddVifMscal__4VIFSPv_16CAA0(void *, void *);

extern "C" void EndDmaCnt__4DMAS_16CAA0(void *);

extern "C" void AddDmaRet__4DMAS_16CAA0(void *);

extern "C" void DMAS_DetachCopyPermanent(void *, void *, void *, void *);

extern "C" SHD *PshdFromIndex(int);

extern "C" int func_001EC688(void *, int, int, void *);

extern "C" void func_001699E8_16CAA0(void *, GLOBREC *, GLOBINFO *, SUBGLOB *, int, int, int, int, BufferedStream *);

extern "C" char B_002DEB60[];

extern "C" int D_002BE540[];

extern "C" int D_002BE558[];

extern "C" char VU1_START_0[];

extern "C" char D_00001910[];

extern "C" char D_00001A68[];

static inline void *PvAllocSwClear(ALLOCREQ *preq, int cb)
{
    preq->cb = cb;
    preq->cbAlign = 0x10;
    return AllocateZeroedFrontMemory_16CAA0(preq);
}

extern "C" void LoadGlobStreamedFromBrx(GLOBSETEXT *pglobset, GLOBREC *pglob, GLOBINFO *pglobi, GLOBLOADINFO *pload, SUBGLOB *psubglob, int cinstance, BufferedStream *pbis)
{
    STREAMFRAME work;
    int framePass;
    PASSDESC *punpack;
    int qwTo;
    int iweight = 0;
    pglobset->bits.fClampBound = 1;
    c16CAA0__4VIFS(work.vifs);
    CStackFrame_Construct(&work.frame);
    AllocateTempPacketBuffer_16CAA0(work.vifs, 0x2000);
    AddDmaCnt__4DMAS_16CAA0(work.vifs);
    pglob->cweight = ReadBufferedU8_16CAA0(pbis);
    pglobi->aweight = (GLOBWEIGHT *)PvAllocSwClear(&work.req, pglob->cweight * sizeof(GLOBWEIGHT));
    for (; iweight < pglob->cweight; iweight++) {
        GLOBWEIGHT *pweight = &pglobi->aweight[iweight];
        pweight->oid = ReadBufferedS32_16CAA0(pbis);
        pweight->ref = ReadBufferedS16_16CAA0(pbis);
    }
    int qwBase = QW_FIRST_BONE;
    if (pglob->cweight != 0) {
        pglob->base = QW_FIRST_BONE;
        qwBase = pglob->cweight * 4 + QW_FIRST_BONE;
    }
    int ipass = 0;
    int cpass = ReadBufferedS16_16CAA0(pbis);
    while (ipass < cpass) {
        CStackFrame_Construct(&framePass);
        UnpackHelper__4VIFS3UPKiiPiPPUi_16CAA0(work.vifs, 0xD, 4, 0xA, 0, &punpack);
        memset(punpack, 0, sizeof(*punpack));
        switch (ipass) {
        case 0:
            punpack->flags.grf |= 1;
            if (cpass == 1)
                punpack->flags.grf |= 8;
            break;
        case 1:
            punpack->flags.grf |= 2;
            break;
        }
        if (pglob->cweight != 0)
            punpack->flags.grf |= 4;
        int qw = qwBase;
        int i = 0;
        punpack->w0[0] = qw;
        SHD *pshd = PshdFromIndex(ReadBufferedU16_16CAA0(pbis));
        for (; i < pshd->cpart; i++) {
            punpack->ashd[i] = qw;
            qw += func_001EC688(pshd, i, qw, work.vifs);
        }
        int cvtx = ReadBufferedU8_16CAA0(pbis);
        AddVifStcycl__4VIFSii_16CAA0(work.vifs, 1, 2);
        VIFS_AddVifUnpackFromStream(work.vifs, 8, cvtx, pbis, qw + 1);
        punpack->w0[3] = qw;
        qw += cvtx * 2;
        punpack->w0[4] = qw;
        if (pglob->cweight != 0) {
            i = 0;
            int cweight = ReadBufferedU8_16CAA0(pbis);
            for (; i < cweight; i++)
                punpack->aweight[i] = pglob->base + ReadBufferedU8_16CAA0(pbis) * 4;
            int fShort = cweight < 4;
            for (; i < 4; i++)
                punpack->aweight[i] = punpack->aweight[0];
            if (fShort) {
                WriteVifStrow_16CAA0(work.vifs, B_002DEB60);
                AddVifStmask__4VIFSUi_16CAA0(work.vifs, D_002BE540[cweight]);
            }
            VIFS_AddVifUnpackFromStream(work.vifs, D_002BE558[cweight], cvtx, pbis, punpack->w0[3]);
            if (fShort)
                AddVifStmask__4VIFSUi_16CAA0(work.vifs, 0);
        }
        ipass++;
        AddVifStcycl__4VIFSii_16CAA0(work.vifs, 1, 1);
        int ccolor = ReadBufferedU8_16CAA0(pbis);
        VIFS_AddVifUnpackFromStream(work.vifs, 0xE, ccolor, pbis, qw);
        punpack->w0[5] = qw;
        qw += ccolor;
        punpack->w0[6] = qw;
        qw += 1;
        punpack->w0[7] = punpack->w0[8] = qw;
        AddVifMscal__4VIFSPv_16CAA0(work.vifs, VU1_START_0);
        AddVifMscal__4VIFSPv_16CAA0(work.vifs, D_00001910);
        AddVifMscal__4VIFSPv_16CAA0(work.vifs, D_00001A68);
        CStackFrame_Destructor(&framePass, 2);
    }
    EndDmaCnt__4DMAS_16CAA0(work.vifs);
    AddDmaRet__4DMAS_16CAA0(work.vifs);
    DMAS_DetachCopyPermanent(work.vifs, &pglob->dma, &qwTo, &pglobi->dma);
    func_001699E8_16CAA0(pglobset, pglob, pglobi, psubglob, cinstance, 0, 0, 0, pbis);
    CStackFrame_Destructor(&work.frame, 2);
}

extern "C" float func_002599D8(VECTOR *);

extern "C" float func_002599E0(VECTOR *);

extern "C" float func_002599E8(VECTOR *);

extern "C" void func_001699E8(void *, GLOBREC *, GLOBINFO *, SUBGLOB *, int, int, int, int, BufferedStream *);

/* writes a stream position into an unpacked vertex, whose fourth word the caller sets */
static inline void SetVertexPos(VECTOR *pvtx, VECTOR pos)
{
    float x = func_002599D8(&pos);
    float y = func_002599E0(&pos);
    float z = func_002599E8(&pos);
    pvtx->x = x;
    pvtx->y = y;
    pvtx->z = z;
}

extern "C" void LoadGlobIndexedFromBrx(GLOBSETEXT *pglobset, GLOBREC *pglob, GLOBINFO *pglobi, GLOBLOADINFO *pload, SUBGLOB *psubglob, int cinstance, BufferedStream *pbis)
{
    VIFS vifs;
    CStackFrame frame;
    PASSDESC *punpack;
    u8 *pweights;
    VECTOR *pvtx;
    int qwTo;
    int iweight = 0;
    AllocateTempPacketBuffer(&vifs, 0x2000);
    AddDmaCnt__4DMAS(&vifs);
    pglob->cweight = pbis->ReadU8();
    pglobi->aweight = (GLOBWEIGHT *)PvAllocSwClearReq(pglob->cweight * sizeof(GLOBWEIGHT));
    for (; iweight < pglob->cweight; iweight++) {
        GLOBWEIGHT *pweight = &pglobi->aweight[iweight];
        pweight->oid = pbis->ReadS32();
        pweight->ref = pbis->ReadS16();
    }
    int qwBase = QW_FIRST_BONE;
    if (pglob->cweight != 0) {
        pglob->base = QW_FIRST_BONE;
        qwBase = pglob->cweight * 4 + QW_FIRST_BONE;
    }
    int ipass = 0;
    int cpass = pbis->ReadS16();
    for (; ipass < cpass; ipass++) {
        CStackFrame framePass;
        UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xD, 4, 0xA, 0, &punpack);
        memset(punpack, 0, sizeof(*punpack));
        switch (ipass) {
        case 0:
            punpack->flags = (UNPACKFLAGS){ 1 };
            if (cpass == 1)
                punpack->flags.grf |= 8;
            if (pload->mode == 2)
                punpack->flags.grf |= 0x400;
            break;
        case 1:
            punpack->flags = (UNPACKFLAGS){ 2 };
            break;
        }
        punpack->w0[0] = qwBase;
        SHD *pshd = PshdFromIndex(pbis->ReadU16());
        int cvtx = pbis->ReadU8();
        int cpos = pbis->ReadU8();
        VECTOR *apos = (VECTOR *)PvAllocStack(cpos * sizeof(VECTOR));
        int ipos;
        int ivtx;
        for (ipos = 0; ipos < cpos; ipos++)
            pbis->ReadVector3(&apos[ipos]);
        u8 *aweight;
        int cweight = pglob->cweight < 4 ? pglob->cweight : 4;
        if (pglob->cweight != 0) {
            for (int i = 0; i < 4; i++)
                punpack->aweight[i] = pglob->base + pbis->ReadU8() * 4;
            aweight = (u8 *)PvAllocStack(cweight * cpos);
            ReadBufferedStreamBytes(pbis, cweight * cpos, aweight);
        } else {
            aweight = 0;
        }
        u8 *aipos = (u8 *)PvAllocStack(cvtx);
        ReadBufferedStreamBytes(pbis, cvtx, aipos);
        int cbBits = (cvtx + 31) / 32 * 4;
        u32 *abits = (u32 *)PvAllocStack(cbBits);
        ReadBufferedStreamBytes(pbis, cbBits, abits);
        u32 *pbits = abits;
        u32 mask = 1;
        int qw = qwBase;
        for (int ishd = 0; ishd < pshd->cpart; ishd++) {
            punpack->ashd[ishd] = qw;
            qw += func_001EC688(pshd, ishd, qw, &vifs);
        }
        qw++;
        punpack->w0[7] = qw;
        qw += cvtx * 2;
        punpack->w0[8] = qw;
        punpack->w0[1] = cvtx;
        AddVifStcycl__4VIFSii(&vifs, 1, 2);
        if (pglob->cweight != 0) {
            int fShort = cweight < 4;
            if (fShort) {
                WriteVifStrow(&vifs, B_002DEB60);
                AddVifStmask__4VIFSUi(&vifs, D_002BE540[cweight]);
            }
            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, D_002BE558[cweight], cvtx, punpack->w0[7], 0, &pweights);
            if (fShort)
                AddVifStmask__4VIFSUi(&vifs, 0);
        }
        UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xC, cvtx, punpack->w0[7] + 1, 0, &pvtx);
        AddVifStcycl__4VIFSii(&vifs, 1, 1);
        for (ivtx = 0; ivtx < cvtx; ivtx++) {
            ipos = aipos[ivtx];
            SetVertexPos(&pvtx[ivtx], apos[ipos]);
            if (*pbits & mask)
                pvtx[ivtx].w = VERTEX_W_BIAS + 4096.0f;
            else
                pvtx[ivtx].w = VERTEX_W_BIAS;
            mask <<= 1;
            if (mask == 0) {
                pbits++;
                mask = 1;
            }
        }
        if (pglob->cweight != 0) {
            for (ivtx = 0; ivtx < cvtx; ivtx++)
            {
                ipos = aipos[ivtx];
                CopyAb__FPvT0Ui(pweights + ivtx * cweight, aweight + ipos * cweight, cweight);
            }
        }
        AddVifMscal__4VIFSPv(&vifs, VU1_START_0);
        AddVifMscal__4VIFSPv(&vifs, D_00001910);
        AddVifMscal__4VIFSPv(&vifs, D_00001A68);
    }
    EndDmaCnt__4DMAS(&vifs);
    AddDmaRet__4DMAS(&vifs);
    DMAS_DetachCopyPermanent(&vifs, &pglob->dma, &qwTo, &pglobi->dma);
    func_001699E8(pglobset, pglob, pglobi, psubglob, cinstance, 0, 0, 0, pbis);
}

/* the head of a GIFS: the start of its buffer and its cursor */
struct Src { int pbMax; int pbBase; int pbCnt; int pbCur; };

/* where one packet of the GIFS buffer starts, as a VU1 address, and its kind */
struct Entry { short kind; short iqw; };

#define VU1_GIFS_QW 0x23 /* where the GIFS buffer is unpacked to */

void func_0016D698(short kind, Src *pgifs, Entry **cursor)
{
    Entry *pentry = (*cursor)++;
    pentry->kind = kind;
    pentry->iqw = (short)(((pgifs->pbCur - pgifs->pbBase) >> 4) + VU1_GIFS_QW);
}

struct GIFS;

extern "C" void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);

extern "C" void PackAD__4GIFSll(GIFS *, int, s64);

extern "C" void ListUV__4GIFSii(GIFS *, int, int);

extern "C" void GIFS_ListXYZ(GIFS *, int, int, int);

extern "C" void func_0016D698(int, GIFS *, void **);

extern "C" void func_0016D6C8(GIFS *pgifs, int flags, void **ppentry)
{
    AddPrimPack__4GIFSiiUl(pgifs, 0x200, 1, 0xE);
    func_0016D698((flags & 4) ? 4 : 5, pgifs, ppentry);
    if (flags & 0x200) {
        PackAD__4GIFSll(pgifs, GS_FRAME_2, ((0xFFFCL << 20) | 0x8000L) << 10);
    } else if (flags & 0x100) {
        PackAD__4GIFSll(pgifs, GS_FRAME_2, ((-0x80000000L << 5) | 0x8000L) << 10);
    } else {
        unsigned int writeMask = (flags & 0x800000) ? 0x7FFFFFFF : 0xFFFFFFFF;
        if (flags & 0x400000)
            writeMask &= 0xFF7FFFFF;
        if (flags & 0x200000)
            writeMask &= 0xFFBFFFFF;
        if (flags & 0x100000)
            writeMask &= 0xFFDFFFFF;
        if (flags & 0x80000)
            writeMask &= 0xFFEFFFFF;
        if (flags & 0x40000)
            writeMask &= 0xFFF0FFFF;
        if (flags & 0x20000)
            writeMask &= 0xFFFF7FFF;
        if (flags & 0x10000)
            writeMask &= 0xFFFFBFFF;
        PackAD__4GIFSll(pgifs, GS_FRAME_2, ((s64)writeMask << 32) | 0x02000000);
    }
    func_0016D698((flags & 1) ? 6 : 7, pgifs, ppentry);
    PackAD__4GIFSll(pgifs, GS_TEX0_2, 0xEA82L << 20);
    PackAD__4GIFSll(pgifs, GS_TEX1_2, 1);
    PackAD__4GIFSll(pgifs, GS_TEXFLUSH, 0);
    PackAD__4GIFSll(pgifs, GS_DTHE, 0);
    PackAD__4GIFSll(pgifs, GS_XYOFFSET_2, 0);
    PackAD__4GIFSll(pgifs, GS_SCISSOR_2, ((s64)(GS_FIELD_HEIGHT * 2) << 48) | (0x8000L << 10));
    PackAD__4GIFSll(pgifs, GS_TEST_2, 0x31001);
    PackAD__4GIFSll(pgifs, GS_ALPHA_2, 0x2A);
    PackAD__4GIFSll(pgifs, GS_TEXA, 0x8000L << 24);
    PackAD__4GIFSll(pgifs, GS_RGBAQ, (0xC040L << 17) | 0x8080L);
    PackAD__4GIFSll(pgifs, GS_PRIM, 0x356);
    BeginGifRegListTag(pgifs, 4, 0x5353);
    int x = (flags & 0x40) ? 0 : 8;
    int y = (flags & 0x10) ? 0 : 8;
    if (x < 0x200) {
        int uvBottomNext = y * 0x10 + 0x88;
        int uvTopNext = y * 0x10 + 8;
        int xyzBottom = x * 0x10 + 0x80;
        do {
            int uvTop = uvTopNext;
            uvTopNext += 0x100;
            ListUV__4GIFSii(pgifs, uvTop, 8);
            GIFS_ListXYZ(pgifs, x * 0x10, 0, 0);
            x += 0x10;
            int uvBottom = uvBottomNext;
            uvBottomNext += 0x100;
            ListUV__4GIFSii(pgifs, uvBottom, GS_FIELD_HEIGHT * 2 * 16 + 8);
            GIFS_ListXYZ(pgifs, xyzBottom, GS_FIELD_HEIGHT * 2 * 16, 0);
            xyzBottom += 0x100;
        } while (x < 0x200);
    }
    AddPrimPack__4GIFSiiUl(pgifs, 0x200, 1, 0xE);
    PackAD__4GIFSll(pgifs, GS_SCISSOR_2, ((s64)GS_FIELD_HEIGHT << 48) | (0x8000L << 10));
}

extern "C" void AddDmaCallTag_16DA48(void *, void *);

extern "C" void AddDmaCnt__4DMAS_16DA48(void *);

extern "C" void BeginGifRegListTag_16DA48(GIFS *, int, u64);

extern "C" void AddPrimPack__4GIFSiiUl_16DA48(GIFS *, int, int, u64);

extern "C" void AddVifBaseOffset__4VIFSii_16DA48(void *, int, int);

extern "C" void WriteVifFlush_16DA48(void *);

extern "C" void WriteVifFlushA_16DA48(void *);

extern "C" void AddVifMscal__4VIFSPv_16DA48(void *, void *);

extern "C" void AddVifUnpack__4VIFS3UPKiPvi_16DA48(void *, int, int, void *, int);

extern "C" void AllocStatic__4DMASiP2QW_16DA48(GIFS *, int, void *);

extern "C" void EndDmaCnt__4DMAS_16DA48(void *);

extern "C" void EndPrim__4GIFSi_16DA48(GIFS *, int);

extern "C" void EnsureVu1Code__FP4VIFSPvT1_16DA48(void *, void *, void *);

extern "C" void PackAD__4GIFSll_16DA48(GIFS *, s64, s64);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi_16DA48(void *, int, int, int, int *, void **);

extern "C" void func_0016D698_16DA48(int, GIFS *, void **);

extern "C" void func_0016D6C8_16DA48(GIFS *, int, void **);

extern "C" char B_002DF800[];

#ifdef __mips__
extern "C" int B_003E12C8;
#else
#define B_003E12C8 (B_003DD490.field_0x3E38)
#endif

extern "C" char RO_0025C1C0[];

extern "C" char RO_0025E040[];

extern "C" char D_00001AA0[];

extern "C" int g_2deb70[2];

extern "C" void func_0016DA48(void *vifs, int arg1, int arg2) {
    void *pentries;
    EnsureVu1Code__FP4VIFSPvT1_16DA48(vifs, RO_0025C1C0, RO_0025E040);
    AddDmaCnt__4DMAS_16DA48(vifs);
    if (arg2 != 7 && B_003E12C8 != 0) {
        WriteVifFlush_16DA48(vifs);
        AddDmaCallTag_16DA48(vifs, B_002DF800);
        AddVifBaseOffset__4VIFSii_16DA48(vifs, 0x32, 0x1E7);
    }
    UnpackHelper__4VIFS3UPKiiPiPPUi_16DA48(vifs, 5, 5, 0x1B, 0, &pentries);
    void *pentry = pentries;
    GIFS gifs;
    char buffer[0x1000] __attribute__((aligned(16)));
    AllocStatic__4DMASiP2QW_16DA48(&gifs, 0x100, buffer);
    if (arg2 != 7) {
        func_0016D6C8_16DA48(&gifs, 0x299, &pentry);
    }
    AddPrimPack__4GIFSiiUl_16DA48(&gifs, 0, 1, 0xE);
    func_0016D698_16DA48(0, &gifs, &pentry);
    if (arg1 == 7 || arg2 != 7) {
        PackAD__4GIFSll_16DA48(&gifs, GS_FRAME_1, (s64)(int)0x807F8000 << 17);
    } else {
        PackAD__4GIFSll_16DA48(&gifs, GS_FRAME_1, (s64)(int)0x80FF0000 << 16);
    }
    PackAD__4GIFSll_16DA48(&gifs, GS_COLCLAMP, 0);
    PackAD__4GIFSll_16DA48(&gifs, GS_TEST_1, 0x31001);
    if (arg1 == 7) {
        PackAD__4GIFSll_16DA48(&gifs, GS_RGBAQ, (0x8000L << 17) | 0x7E00);
    } else {
        PackAD__4GIFSll_16DA48(&gifs, GS_RGBAQ, (0x8000L << 17) | 0x3E00);
    }
    int notEight = arg1 ^ 8;
    PackAD__4GIFSll_16DA48(&gifs, GS_PRIM, 6);
    int xBottom = 0x7200;
    int xTop = 0x7000;
    BeginGifRegListTag_16DA48(&gifs, 2, 0x55);
    int remaining = 0x1E0;
    do {
        GIFS_ListXYZ(&gifs, xTop, GS_FIELD_TOP_SUBPIXELS, 0);
        xTop += 0x200;
        GIFS_ListXYZ(&gifs, xBottom, GS_FIELD_BOTTOM_SUBPIXELS, 0);
        remaining -= 0x20;
        xBottom += 0x200;
    } while (remaining >= 0);
    if (arg1 == 8 && arg2 == 7) {
        AddPrimPack__4GIFSiiUl_16DA48(&gifs, 0, 1, 0xE);
        func_0016D698_16DA48(0, &gifs, &pentry);
        PackAD__4GIFSll_16DA48(&gifs, GS_FRAME_1, (s64)(int)0x807F8000 << 17);
    }
    EndPrim__4GIFSi_16DA48(&gifs, 1);
    func_0016D698_16DA48(-1, &gifs, &pentry);
    AddVifUnpack__4VIFS3UPKiPvi_16DA48(vifs, 0xC, ((uptr)gifs.pbCur - (uptr)gifs.pbBase) >> 4, gifs.pbBase, VU1_GIFS_QW);
    WriteVifFlushA_16DA48(vifs);
    AddVifMscal__4VIFSPv_16DA48(vifs, D_00001AA0);
    WriteVifFlushA_16DA48(vifs);
    EndDmaCnt__4DMAS_16DA48(vifs);
    g_2deb70[notEight != 0 ? 0 : 1] = 1;
}

extern "C" void AddDmaCallTag_16DD58(void *, void *);

extern "C" void AddDmaCnt__4DMAS_16DD58(void *);

extern "C" void BeginGifRegListTag_16DD58(GIFS *, int, u64);

extern "C" void AddPrimPack__4GIFSiiUl_16DD58(GIFS *, int, int, u64);

extern "C" void AddVifBaseOffset__4VIFSii_16DD58(void *, int, int);

extern "C" void WriteVifFlushA_16DD58(void *);

extern "C" void AddVifMscal__4VIFSPv_16DD58(void *, void *);

extern "C" void AddVifUnpack__4VIFS3UPKiPvi_16DD58(void *, int, int, void *, int);

extern "C" void AllocStatic__4DMASiP2QW_16DD58(GIFS *, int, void *);

extern "C" void EndDmaCnt__4DMAS_16DD58(void *);

extern "C" void EndPrim__4GIFSi_16DD58(GIFS *, int);

extern "C" void GIFS_ListXYZ(GIFS *, int, int, int);

extern "C" void ListUV__4GIFSii_16DD58(GIFS *, int, int);

extern "C" void PackAD__4GIFSll_16DD58(GIFS *, s64, s64);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi_16DD58(void *, int, int, int, int *, void **);

extern "C" void func_0016D698_16DD58(int, GIFS *, void **);

extern "C" void func_0016D6C8(GIFS *, int, void **);

extern "C" char D_00001C48[];

extern "C" char B_002DEA50[];

extern "C" char B_002DF940[];

extern "C" char B_002DFA80[];

extern "C" SW B_003DD490;

#ifdef __mips__
extern "C" s64 B_003E1330;
#else
#define B_003E1330 (*(s64 *)&B_003DD490.gs)
#endif

extern "C" char *g_2dea4c;

extern "C" int g_2deb70[2];

extern "C" void func_0016DD58(void *vifs, int arg1, int arg2) {
    void *pentries;
    AddDmaCnt__4DMAS_16DD58(vifs);
    UnpackHelper__4VIFS3UPKiiPiPPUi_16DD58(vifs, 5, 8, 0x1B, 0, &pentries);
    void *pentry = pentries;
    GIFS gifs;
    char buffer[0x2000] __attribute__((aligned(16)));
    AllocStatic__4DMASiP2QW_16DD58(&gifs, 0x200, buffer);
    if (arg2 != 8) {
        if (g_2deb70[1] != 0) {
            AddPrimPack__4GIFSiiUl_16DD58(&gifs, 0, 1, 0xE);
            func_0016D698_16DD58(0, &gifs, &pentry);
            PackAD__4GIFSll_16DD58(&gifs, GS_FRAME_1, (s64)(int)0xBFC00000 << 10);
            PackAD__4GIFSll_16DD58(&gifs, GS_TEST_1, 0x31001);
            PackAD__4GIFSll_16DD58(&gifs, GS_ALPHA_1, (0x8000L << 18) | 0xA9);
            PackAD__4GIFSll_16DD58(&gifs, GS_RGBAQ, 0x8000L << 17);
            PackAD__4GIFSll_16DD58(&gifs, GS_PRIM, 0x46);
            BeginGifRegListTag_16DD58(&gifs, 2, 0x55);
            for (int i = 0; i < 0x200; i += 0x20) {
                GIFS_ListXYZ(&gifs, (i + 0x700) * 0x10, GS_FIELD_TOP_SUBPIXELS, 0);
                GIFS_ListXYZ(&gifs, (i + 0x720) * 0x10, GS_FIELD_BOTTOM_SUBPIXELS, 0);
            }
        }
        func_0016D6C8(&gifs, 0x810095, &pentry);
        func_0016D6C8(&gifs, 0x266, &pentry);
    }
    AddPrimPack__4GIFSiiUl_16DD58(&gifs, 0, 1, 0xE);
    func_0016D698_16DD58(0, &gifs, &pentry);
    PackAD__4GIFSll_16DD58(&gifs, GS_FRAME_1, 0);
    PackAD__4GIFSll_16DD58(&gifs, GS_COLCLAMP, 1);
    if (arg2 != 8) {
        int x = 0;
        func_0016D698_16DD58(2, &gifs, &pentry);
        PackAD__4GIFSll_16DD58(&gifs, GS_TEX0_1, 0xD500L << 19);
        PackAD__4GIFSll_16DD58(&gifs, GS_TEX1_1, 1);
        PackAD__4GIFSll_16DD58(&gifs, GS_TEX2_1, B_003E1330);
        PackAD__4GIFSll_16DD58(&gifs, GS_TEXFLUSH, 0);
        PackAD__4GIFSll_16DD58(&gifs, GS_TEST_1, 0x31001);
        PackAD__4GIFSll_16DD58(&gifs, GS_RGBAQ, (0xC040L << 17) | 0x8080);
        PackAD__4GIFSll_16DD58(&gifs, GS_ALPHA_1, 0x44);
        PackAD__4GIFSll_16DD58(&gifs, GS_PRIM, 0x156);
        BeginGifRegListTag_16DD58(&gifs, 4, 0x5353);
        do {
            ListUV__4GIFSii_16DD58(&gifs, (x * 0x10) | 8, 8);
            int xNext = x + 0x20;
            GIFS_ListXYZ(&gifs, (x + 0x700) * 0x10, GS_FIELD_TOP_SUBPIXELS, 0);
            ListUV__4GIFSii_16DD58(&gifs, (xNext * 0x10) | 8, GS_FIELD_HEIGHT * 16 + 8);
            int xyzNext = (x + 0x720) * 0x10;
            x = xNext;
            GIFS_ListXYZ(&gifs, xyzNext, GS_FIELD_BOTTOM_SUBPIXELS, 0);
        } while (x < 0x200);
    }
    EndPrim__4GIFSi_16DD58(&gifs, 1);
    func_0016D698_16DD58(-1, &gifs, &pentry);
    int cqw = ((uptr)gifs.pbCur - (uptr)gifs.pbBase) >> 4;
    if (cqw >= 0x100) {
        AddVifUnpack__4VIFS3UPKiPvi_16DD58(vifs, 0xC, 0xFF, gifs.pbBase, VU1_GIFS_QW);
        AddVifUnpack__4VIFS3UPKiPvi_16DD58(vifs, 0xC, (((uptr)gifs.pbCur - (uptr)gifs.pbBase) >> 4) - 0xFF, gifs.pbBase + 0xFF0, VU1_GIFS_QW + 0xFF);
    } else {
        AddVifUnpack__4VIFS3UPKiPvi_16DD58(vifs, 0xC, cqw, gifs.pbBase, VU1_GIFS_QW);
    }
    WriteVifFlushA_16DD58(vifs);
    AddVifMscal__4VIFSPv_16DD58(vifs, D_00001C48);
    WriteVifFlushA_16DD58(vifs);
    if (B_003DD490.field_0x3E38 != 0) {
        if (g_2dea4c == B_002DEA50) {
            AddDmaCallTag_16DD58(vifs, B_002DF940);
        } else {
            AddDmaCallTag_16DD58(vifs, B_002DFA80);
        }
        AddVifBaseOffset__4VIFSii_16DD58(vifs, 0x32, 0x1E7);
    }
    EndDmaCnt__4DMAS_16DD58(vifs);
    if (arg2 != 8) {
        g_2deb70[0] = 0;
        g_2deb70[1] = 0;
    }
}

struct VIFS_16E1A8;

extern "C" char RO_0025E680[];

extern "C" char RO_00262320[];

extern "C" void EnsureVu1Code__FP4VIFSPvT1_16E1A8(VIFS_16E1A8 *, void *, void *);

extern "C" void AddDmaCnt__4DMAS_16E1A8(VIFS_16E1A8 *);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi_16E1A8(VIFS_16E1A8 *, int, int, int, int *, unsigned **);

extern "C" void AddVifMscal__4VIFSPv_16E1A8(VIFS_16E1A8 *, void *);

extern "C" void EndDmaCnt__4DMAS_16E1A8(VIFS_16E1A8 *);

extern "C" void func_0016E1A8(VIFS_16E1A8 *vifs) {
    unsigned *pdesc;
    EnsureVu1Code__FP4VIFSPvT1_16E1A8(vifs, RO_0025E680, RO_00262320);
    AddDmaCnt__4DMAS_16E1A8(vifs);
    UnpackHelper__4VIFS3UPKiiPiPPUi_16E1A8(vifs, 0xD, 0xB, 0xA, 0, &pdesc);
    memset(pdesc, 0, 0x58);
    AddVifMscal__4VIFSPv_16E1A8(vifs, VU1_START_0);
    EndDmaCnt__4DMAS_16E1A8(vifs);
}

extern "C" char D_00003AB0[];

extern "C" void AddDmaCnt__4DMAS_16E228(void *);

extern "C" void WriteVifFlushA_16E228(void *);

extern "C" void AddVifMscal__4VIFSPv_16E228(void *, void *);

extern "C" void EndDmaCnt__4DMAS_16E228(void *);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi_16E228(void *, s32, s32, s32, s32, void *);

extern "C" void *memset_16E228(void *, s32, s32);

extern "C" void func_0016E228(void *vifs) {
    void *pdesc;
    AddDmaCnt__4DMAS_16E228(vifs);
    UnpackHelper__4VIFS3UPKiiPiPPUi_16E228(vifs, 0xD, 0xB, 0xA, 0, &pdesc);
    memset_16E228(pdesc, 0, 0x58);
    AddVifMscal__4VIFSPv_16E228(vifs, D_00003AB0);
    WriteVifFlushA_16E228(vifs);
    EndDmaCnt__4DMAS_16E228(vifs);
}

extern "C" void AddDmaCallTag_16E298(s32, s32);

extern "C" void func_0016E1A8_16E298(s32);

extern "C" s32 B_003DCFA0;

extern "C" s32 B_003DCFA8[];

extern "C" void AddBitmapUploads(s32 dmas) {
    func_0016E1A8_16E298(dmas);
    for (s32 iupload = 0; iupload < B_003DCFA0; iupload++) {
        AddDmaCallTag_16E298(dmas, B_003DCFA8[iupload]);
    }
}

extern "C" {
void AddDmaCnt__4DMAS_16E318(void *);

void AddVifDirect__4VIFSiP2QWi_16E318(void *, s32, s32, s32);

s32 WriteVifFlush_16E318(void *);

s32 EndDmaCnt__4DMAS_16E318(void *);

void AddDirectPacket(void *vifs, s32 cqw, s32 aqw) {
    AddDmaCnt__4DMAS_16E318(vifs);
    WriteVifFlush_16E318(vifs);
    AddVifDirect__4VIFSiP2QWi_16E318(vifs, cqw, aqw, 0);
    WriteVifFlush_16E318(vifs);
    EndDmaCnt__4DMAS_16E318(vifs);
}
}

extern "C" void AddDirectPacket_16E380(s32, s32, void *);

extern "C" void func_0016E228_16E380(s32);

extern "C" char B_002DF010[];

extern "C" void func_0016E380(s32 dmas) {
    func_0016E228_16E380(dmas);
    if (B_003DCFA0 > 0) {
        AddDirectPacket_16E380(dmas, 0x25, B_002DF010);
    }
}

extern "C" {
s32 AddDirectPacket_16E3C8(s32, s32, s32 *);

s32 func_0016E1A8_16E3C8(s32);

extern s32 B_002DF700;

void func_0016E3C8(s32 dmas) {
    func_0016E1A8_16E3C8(dmas);
    AddDirectPacket_16E3C8(dmas, 2, &B_002DF700);
}
}

extern "C" {
s32 AddDirectPacket_16E400(s32, s32, s32 *);

s32 func_0016E228_16E400(s32);

extern s32 B_002DF720;

void func_0016E400(s32 dmas) {
    func_0016E228_16E400(dmas);
    AddDirectPacket_16E400(dmas, 2, &B_002DF720);
}
}

/* the per-pass unpack descriptor LoadGlobSkinnedFromBrx fills, cleared first */
struct SKINDESC { UNPACKFLAGS flags; u16 w0[7]; u16 aweight[4]; };

extern "C" void AllocateTempPacketBuffer(DMAS *, int);

extern "C" void AddDmaCnt__4DMAS(DMAS *);

extern "C" void Reset__4DMAS(DMAS *);

extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi(VIFS *, int, int, int, int *, void *);

extern "C" void BuildCmFgfn__FP2CMfP4FGFN(CM *, float, FGFN *);

extern "C" void PackRGBA__4GIFSUi(GIFS *, unsigned);

extern "C" void EndPrim__4GIFSi(GIFS *, int);

extern "C" void AddVifUnpack__4VIFS3UPKiPvi(VIFS *, int, int, void *, int);

extern "C" void WriteVifStrow(VIFS *, void *);

extern "C" void AddVifStmask__4VIFSUi(VIFS *, int);

extern "C" void AddVifMscal__4VIFSPv(VIFS *, void *);

extern "C" void EndDmaCnt__4DMAS(DMAS *);

extern "C" void AddDmaRet__4DMAS(DMAS *);

extern "C" void func_001699E8(void *, GLOBREC *, GLOBINFO *, SUBGLOB *, int, int, int, int, BufferedStream *);

extern "C" char D_00000738[];

extern "C" char D_000007F0[];

extern s32 g_2deb50;

static inline void *PvAllocSwClearIn(ALLOCREQ *preq, int cb)
{
    preq->cb = cb;
    preq->cbAlign = 0x10;
    return AllocateZeroedFrontMemory(preq);
}

extern "C" void LoadGlobSkinnedFromBrx(GLOBSETEXT *pglobset, GLOBREC *pglob, GLOBINFO *pglobi, GLOBLOADINFO *pload, SUBGLOB *psubglob, int cinstance, BufferedStream *pbis)
{
    VIFS vifs;
    CStackFrame frame;
    ALLOCREQ req;
    FGFN *pfgfn;
    SKINDESC *pdescOut;
    int qwTo;
    int iweight = 0;
    AllocateTempPacketBuffer(&vifs, 0x2000);
    AddDmaCnt__4DMAS(&vifs);
    UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xC, 1, 9, 0, &pfgfn);
    BuildCmFgfn__FP2CMfP4FGFN(&B_002DDF40, pload->sFog, pfgfn);
    pglob->cweight = pbis->ReadU8();
    pglobi->aweight = (GLOBWEIGHT *)PvAllocSwClearIn(&req, pglob->cweight * sizeof(GLOBWEIGHT));
    for (; iweight < pglob->cweight; iweight++) {
        GLOBWEIGHT *pweight = &pglobi->aweight[iweight];
        pweight->oid = pbis->ReadS32();
        pweight->ref = pbis->ReadS16();
    }
    int qwBase = QW_FIRST_BONE_SKINNED;
    GIFS gifs;
    AllocateTempPacketBuffer(&gifs, 8);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 2, 0x1E);
    PackAD__4GIFSll(&gifs, GS_ALPHA_1, 0x44);
    PackRGBA__4GIFSUi(&gifs, g_2deb50);
    EndPrim__4GIFSi(&gifs, 1);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, ((uptr)gifs.pbCur - (uptr)gifs.pbBase) >> 4, gifs.pbBase, 0xD);
    Reset__4DMAS(&gifs);
    AddPrimPack__4GIFSiiUl(&gifs, 0xC1, 3, 0x44E);
    PackAD__4GIFSll(&gifs, GS_TEST_1, 0x73001);
    PackXYZF__4GIFSiiii(&gifs, 0, 0, 0, 0);
    PackXYZF__4GIFSiiii(&gifs, 0, 0, 0, 0);
    EndPrim__4GIFSi(&gifs, 0);
    AddPrimPack__4GIFSiiUl(&gifs, 1, 3, 0x44E);
    PackAD__4GIFSll(&gifs, GS_TEST_1, 0x72001);
    PackXYZF__4GIFSiiii(&gifs, 0, 0, 0, 0);
    PackXYZF__4GIFSiiii(&gifs, 0, 0, 0, 0);
    EndPrim__4GIFSi(&gifs, 1);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 2, gifs.pbBase, 0x12);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 2, gifs.pbBase + 0x40, 0x16);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 2, gifs.pbBase, 0x1A);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 2, gifs.pbBase + 0x40, 0x1E);
    if (pglob->cweight != 0) {
        pglob->base = qwBase;
        qwBase = pglob->cweight * 4 + QW_FIRST_BONE_SKINNED;
    }
    int ipass = 0;
    int cpass = pbis->ReadS16();
    for (; ipass < cpass; ipass++) {
        CStackFrame framePass;
        UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xD, 3, 0xA, 0, &pdescOut);
        memset(pdescOut, 0, sizeof(*pdescOut));
        switch (ipass) {
        case 0:
            pdescOut->flags.grf |= 1;
            break;
        case 1:
            pdescOut->flags.grf |= 2;
            break;
        }
        int qw = qwBase;
        pdescOut->w0[0] = qw;
        int cvtx = pbis->ReadU8();
        VIFS_AddVifUnpackFromStream(&vifs, 8, cvtx, pbis, qw);
        pdescOut->w0[3] = qw;
        qw += cvtx;
        pdescOut->w0[4] = qw;
        if (pglob->cweight != 0) {
            int i;
            int cweight = pbis->ReadU8();
            for (i = 0; i < cweight; i++)
                pdescOut->aweight[i] = pglob->base + pbis->ReadU8() * 4;
            for (; i < 4; i++)
                pdescOut->aweight[i] = pdescOut->aweight[0];
            if (cweight < 4) {
                WriteVifStrow(&vifs, B_002DEB60);
                AddVifStmask__4VIFSUi(&vifs, D_002BE540[cweight]);
            }
            VIFS_AddVifUnpackFromStream(&vifs, D_002BE558[cweight], cvtx, pbis, qw);
            pdescOut->w0[1] = qw;
            qw += cvtx;
            if (cweight < 4)
                AddVifStmask__4VIFSUi(&vifs, 0);
        }
        int cnormal = pbis->ReadU8();
        VIFS_AddVifUnpackFromStream(&vifs, 0xE, cnormal, pbis, qw);
        pdescOut->w0[5] = qw;
        qw += cnormal;
        pdescOut->w0[6] = qw;
        AddVifMscal__4VIFSPv(&vifs, VU1_START_0);
        AddVifMscal__4VIFSPv(&vifs, D_00000738);
        AddVifMscal__4VIFSPv(&vifs, D_000007F0);
    }
    EndDmaCnt__4DMAS(&vifs);
    AddDmaRet__4DMAS(&vifs);
    DMAS_DetachCopyPermanent(&vifs, &pglob->dma, &qwTo, &pglobi->dma);
    func_001699E8(pglobset, pglob, pglobi, psubglob, cinstance, 0, 0, 0, pbis);
}

struct VIFS;

void EnsureVu1Code(VIFS *, void *, void *);

extern char RO_0025B880[];

extern char RO_0025C1B0[];

void func_0016EA20(VIFS *pvifs)
{
    EnsureVu1Code(pvifs, RO_0025B880, RO_0025C1B0);
}

extern "C" {
void AddDmaCnt__4DMAS_16EA48(void *);

s32 WriteVifFlushA_16EA48(void *);

s32 EndDmaCnt__4DMAS_16EA48(void *);

void AddVifFlushaPacket(void *vifs) {
    AddDmaCnt__4DMAS_16EA48(vifs);
    WriteVifFlushA_16EA48(vifs);
    EndDmaCnt__4DMAS_16EA48(vifs);
}
}

/* GLOBENTRY::grf with the glob's [start, end) entries of B_003DA798 above its flags */
struct SLRANGE { unsigned lo : 13; unsigned start : 9; unsigned end : 9; unsigned hi : 1; };

struct SLENT { s32 field_0x0; void *pvTarget; s32 field_0x8; SAA *psaa; s32 sle; };

extern "C" int B_003DA790;

extern "C" SLENT B_003DA798[];

extern "C" void ClearSle(void *);

extern "C" void CopyGlobDmaChain(GLOBREC *, GLOBENTRY *, int, void *, int, void *, void *);

extern "C" void PrependSlEntry(void *, void *);

extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);

extern "C" void func_001EC740(int, int, int, void *, void *);

extern "C" SAA *func_001ED850(SAA *);

static inline void *PvAllocSwCopy(int cb, void *pv)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return PvAllocSwCopyImpl__FiPv(&req, pv);
}

/* gives the clone a pointer array of its own when it holds an SAA that must be cloned (flag 4) */
static inline void CopyChangingSaas(GLOBSETEXT *pglobset)
{
    for (int ipsaa = 0; ipsaa < pglobset->cpsaa; ipsaa++) {
        if (pglobset->apsaa[ipsaa]->field_0x20 & 4) {
            pglobset->apsaa = (SAA **)PvAllocSwCopy(pglobset->cpsaa * sizeof(SAA *), pglobset->apsaa);
            return;
        }
    }
}

extern "C" void CloneGlobset(GLOBSETEXT *pglobset, SO *psoNew, SO *psoBase)
{
    pglobset->palo = (ALO *)psoNew;
    pglobset->aglobi = (GLOBENTRY *)PvAllocSwCopy(pglobset->cglob * sizeof(GLOBENTRY), pglobset->aglobi);
    pglobset->plinkFirst = 0;
    CopyChangingSaas(pglobset);
    for (int iglob = 0; iglob < pglobset->cglob; iglob++) {
        GLOBENTRY *pglobi = &pglobset->aglobi[iglob];
        GLOBREC *pglob = &pglobset->aglob[iglob];
        psoNew->Slot52(psoBase, &pglobi->pxf);
        pglobi->aweight = (GLOBWEIGHT *)PvAllocSwCopy(pglob->cweight * sizeof(GLOBWEIGHT), pglobi->aweight);
        for (int iweight = 0; iweight < pglob->cweight; iweight++)
            psoNew->Slot52(psoBase, &pglobi->aweight[iweight].pxf);
        SAA *psaa = pglobi->psaa;
        int fCloneSaa = psaa != 0 && (psaa->field_0x20 & 4);
        if (fCloneSaa) {
            SAA *psaaNew = func_001ED850(psaa);
            for (int ipsaa = 0; ipsaa < pglobset->cpsaa; ipsaa++) {
                if (pglobset->apsaa[ipsaa] == pglobi->psaa) {
                    pglobset->apsaa[ipsaa] = psaaNew;
                    break;
                }
            }
            pglobi->psaa = psaaNew;
        }
        if (pglob->field_0x8 != 0 || fCloneSaa != 0) {
            int cqwChain = 0;
            void *pvOld = 0;
            void *pvNew = 0;
            int grf = pglob->grf;
            if (grf & 1) {
                cqwChain = pglob->dma;
                pvOld = pglobi->pvDma;
                pglobi->pvDma = PvAllocSwCopy(cqwChain * 0x10, pvOld);
                pvNew = pglobi->pvDma;
            } else {
                if (pglobi->psaa != 0) {
                    pvNew = pglobi->psaa->pvDma;
                    cqwChain = pglobi->psaa->cqwDma;
                    pvOld = pvNew;
                    if (fCloneSaa != 0) {
                        pglobi->psaa->pvDma = PvAllocSwCopy(cqwChain * 0x10, pvOld);
                        pvNew = pglobi->psaa->pvDma;
                    }
                }
                CopyGlobDmaChain(pglob, pglobi, pglob->dma, pglobi->pvDma, cqwChain, pvNew, pvOld);
            }
            if (pglobi->psaa != 0) {
                unsigned centry = ((SLRANGE *)&pglobi->grf)->end - ((SLRANGE *)&pglobi->grf)->start;
                int cbChain = cqwChain * 0x10;
                CopyAb__FPvT0Ui(&B_003DA798[B_003DA790], &B_003DA798[((SLRANGE *)&pglobi->grf)->start], centry * sizeof(SLENT));
                ((SLRANGE *)&pglobi->grf)->start = B_003DA790;
                B_003DA790 += centry;
                ((SLRANGE *)&pglobi->grf)->end = B_003DA790;
                for (unsigned ientry = ((SLRANGE *)&pglobi->grf)->start; ientry < ((SLRANGE *)&pglobi->grf)->end; ientry++) {
                    SLENT *pentry = &B_003DA798[ientry];
                    if (fCloneSaa != 0) {
                        pentry->pvTarget = &pglobi->psaa->du;
                        pentry->psaa = pglobi->psaa;
                    }
                    ClearSle(&B_003DA798[ientry].sle);
                    PrependSlEntry(&pentry->psaa->sl, pentry);
                }
                func_001EC740(((SLRANGE *)&pglobi->grf)->start, ((SLRANGE *)&pglobi->grf)->end, cbChain, pvOld, pvNew);
            }
        }
    }
}

extern "C" void RemoveAloFromRenderTree(ALO *);

extern "C" float func_002599D8(VECTOR *);

extern "C" float func_002599E0(VECTOR *);

extern "C" float func_002599E8(VECTOR *);

extern "C" VECTOR g_2a2dd0;

#define RADIUS_NEVER_CULLED 1000000.0f

void func_0016EF00(GLOBSET *pglobset, int isubglob)
{
    RemoveAloFromRenderTree(pglobset->palo);
    pglobset->palo->grfso &= ~0x800000000UL;
    *(VECTOR *)pglobset->center = g_2a2dd0;
    pglobset->radius = RADIUS_NEVER_CULLED;
    SUBGLOB *psubglob = pglobset->asubglob + isubglob;
    VECTOR posWorld = g_2a2dd0;
    float x = func_002599D8(&posWorld);
    float y = func_002599E0(&posWorld);
    float z = func_002599E8(&posWorld);
    psubglob->radius = RADIUS_NEVER_CULLED;
    psubglob->pos[0] = x; psubglob->pos[1] = y; psubglob->pos[2] = z;
}

extern "C" {
s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32);

extern s32 B_002DD2E0;

extern s32 B_002DD2E4;

extern s32 B_002DD2E8;

extern s32 B_002DD2EC;

extern s32 B_002DD2F0;

extern s32 B_002DD2F4;

extern s32 B_004520A8;

extern s32 B_004520D0;

extern s32 B_004520F8;

extern s32 B_00452120;

extern s32 B_00452148;

extern s32 B_00452170;

extern s32 g_2deb50;

void FrameCopy__static_initialization_and_destruction_0(s32 initialize, s32 priority) {
    if ((priority == 0xFFFF) && (initialize != 0)) {
        g_2deb50 = 0x80101010;
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {
s32 FrameCopy__static_initialization_and_destruction_0_16F128(s32, s32);

void GlobalCtorFrameCopy(void) {
    FrameCopy__static_initialization_and_destruction_0_16F128(1, 0xFFFF);
}
}
