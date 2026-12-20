// SPDX-License-Identifier: GPL-3.0-or-later
#include "bislayout.h"
#include "alloc.h"
#include "vifs.h"
#include "gifs.h"
#include "glob.h"
#include "cm.h"

/* the per-pass unpack descriptor LoadGlobSkinnedFromBrx fills (0x18 bytes, cleared first) */
/* the stack frame mark of the stack allocator: an out-of-line constructor (0x1AE478) and destructor (0x1AE4A0) */
class CStackFrame {
public:
    CStackFrame();
    ~CStackFrame();
};

struct DESC { unsigned short w[8]; unsigned short aweight[4]; };

extern "C" {
void AllocStack__4DMASi(DMAS *, int);
void AddDmaCnt__4DMAS(DMAS *);
void Reset__4DMAS(DMAS *);
void *PvAllocSwClearImpl__Fi(ALLOCREQ *);
void UnpackHelper__4VIFS3UPKiiPiPPUi(VIFS *, int, int, int, int *, void *);
void BuildCmFgfn__FP2CMfP4FGFN(CM *, float, FGFN *);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void PackAD__4GIFSll(GIFS *, s64, s64);
void PackRGBA__4GIFSUi(GIFS *, unsigned);
void PackXYZF__4GIFSiiii(GIFS *, int, int, int, int);
void EndPrim__4GIFSi(GIFS *, int);
void AddVifUnpack__4VIFS3UPKiPvi(VIFS *, int, int, void *, int);
void VIFS_AddVifUnpackFromStream(VIFS *, int, int, CBinaryInputStream *, int);
void AddVifStrow__4VIFSP2QW(VIFS *, void *);
void AddVifStmask__4VIFSUi(VIFS *, int);
void AddVifMscal__4VIFSPv(VIFS *, void *);
void EndDmaCnt__4DMAS(DMAS *);
void AddDmaRet__4DMAS(DMAS *);
void DMAS_DetachCopyPermanent(DMAS *, void *, void *, void *);
void func_001699E8(void *, GLOBREC *, GLOBINFO *, int, int, int, int, int, CBinaryInputStream *);
extern char B_002DEB60[];
extern int D_002BE540[];
extern int D_002BE558[];
extern char VU1_START_0[];
extern char D_00000738[];
extern char D_000007F0[];
}
extern s32 g_2deb50;

static inline void *PvAllocSwClear(ALLOCREQ *preq, int cb)
{
    preq->cb = cb;
    preq->cbAlign = 0x10;
    return PvAllocSwClearImpl__Fi(preq);
}

extern "C" void LoadGlobSkinnedFromBrx(void *pv, GLOBREC *pglob, GLOBINFO *pglobi, float *pr, int arg4, int arg5, CBinaryInputStream *pbis)
{
    VIFS vifs;
    CStackFrame frame;
    ALLOCREQ req;
    FGFN *pfgfn;
    DESC *pdescOut;
    int dmaOut;
    int count = 0;
    AllocStack__4DMASi(&vifs, 0x2000);
    AddDmaCnt__4DMAS(&vifs);
    UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xC, 1, 9, 0, &pfgfn);
    BuildCmFgfn__FP2CMfP4FGFN(&B_002DDF40, *pr, pfgfn);
    pglob->cweight = pbis->U8Read();
    pglobi->aweight = (GLOBWEIGHT *)PvAllocSwClear(&req, pglob->cweight * sizeof(GLOBWEIGHT));
    for (; count < pglob->cweight; count++) {
        GLOBWEIGHT *pweight = &pglobi->aweight[count];
        pweight->field_0x0 = pbis->S32Read();
        pweight->field_0x8 = pbis->S16Read();
    }
    int base = 0x22;
    GIFS gifs;
    AllocStack__4DMASi(&gifs, 8);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 2, 0x1E);
    PackAD__4GIFSll(&gifs, 0x42, 0x44);
    PackRGBA__4GIFSUi(&gifs, g_2deb50);
    EndPrim__4GIFSi(&gifs, 1);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, ((u32)gifs.pbCur - (u32)gifs.pbBase) >> 4, gifs.pbBase, 0xD);
    Reset__4DMAS(&gifs);
    AddPrimPack__4GIFSiiUl(&gifs, 0xC1, 3, 0x44E);
    PackAD__4GIFSll(&gifs, 0x47, 0x73001);
    PackXYZF__4GIFSiiii(&gifs, 0, 0, 0, 0);
    PackXYZF__4GIFSiiii(&gifs, 0, 0, 0, 0);
    EndPrim__4GIFSi(&gifs, 0);
    AddPrimPack__4GIFSiiUl(&gifs, 1, 3, 0x44E);
    PackAD__4GIFSll(&gifs, 0x47, 0x72001);
    PackXYZF__4GIFSiiii(&gifs, 0, 0, 0, 0);
    PackXYZF__4GIFSiiii(&gifs, 0, 0, 0, 0);
    EndPrim__4GIFSi(&gifs, 1);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 2, gifs.pbBase, 0x12);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 2, gifs.pbBase + 0x40, 0x16);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 2, gifs.pbBase, 0x1A);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 2, gifs.pbBase + 0x40, 0x1E);
    if (pglob->cweight != 0) {
        pglob->base = base;
        base = pglob->cweight * 4 + 0x22;
    }
    int index = 0;
    int cpass = pbis->S16Read();
    if (cpass > 0) {
        do {
            CStackFrame framePass;
            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xD, 3, 0xA, 0, &pdescOut);
            memset(pdescOut, 0, 0x18);
            DESC *pdesc = pdescOut;
            switch (index) {
            case 0:
                pdesc->w[0] |= 1;
                break;
            case 1:
                pdesc->w[0] |= 2;
                break;
            }
            int cursor = base;
            pdescOut->w[1] = cursor;
            int cvtx = pbis->U8Read();
            VIFS_AddVifUnpackFromStream(&vifs, 8, cvtx, pbis, cursor);
            pdescOut->w[4] = cursor;
            cursor += cvtx;
            pdescOut->w[5] = cursor;
            if (pglob->cweight != 0) {
                int slot;
                int nweights = pbis->U8Read();
                for (slot = 0; slot < nweights; slot++)
                    pdescOut->aweight[slot] = pglob->base + pbis->U8Read() * 4;
                for (; slot < 4; slot++)
                    pdescOut->aweight[slot] = pdescOut->aweight[0];
                if (nweights < 4) {
                    AddVifStrow__4VIFSP2QW(&vifs, B_002DEB60);
                    AddVifStmask__4VIFSUi(&vifs, D_002BE540[nweights]);
                }
                VIFS_AddVifUnpackFromStream(&vifs, D_002BE558[nweights], cvtx, pbis, cursor);
                pdescOut->w[2] = cursor;
                cursor += cvtx;
                if (nweights < 4)
                    AddVifStmask__4VIFSUi(&vifs, 0);
            }
            int cnormal = pbis->U8Read();
            VIFS_AddVifUnpackFromStream(&vifs, 0xE, cnormal, pbis, cursor);
            pdescOut->w[6] = cursor;
            cursor += cnormal;
            pdescOut->w[7] = cursor;
            AddVifMscal__4VIFSPv(&vifs, VU1_START_0);
            AddVifMscal__4VIFSPv(&vifs, D_00000738);
            AddVifMscal__4VIFSPv(&vifs, D_000007F0);
            index++;
        } while (index < cpass);
    }
    EndDmaCnt__4DMAS(&vifs);
    AddDmaRet__4DMAS(&vifs);
    DMAS_DetachCopyPermanent(&vifs, &pglob->dma, &dmaOut, &pglobi->dma);
    func_001699E8(pv, pglob, pglobi, arg4, arg5, 0, 0, 0, pbis);
}
