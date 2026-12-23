/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "bis.h"
#include "alloc.h"
#include "glob.h"
#include "shd.h"
#include "vifs.h"

/* the stack frame mark of the stack allocator: an out-of-line constructor (0x1AE478) and destructor (0x1AE4A0) */
class CStackFrame {
public:
    CStackFrame();
    ~CStackFrame();
};

struct A18;

/* the per-pass unpack descriptor (0x20 bytes, cleared first) */
struct UNP { unsigned short w[10]; unsigned short ashd[2]; unsigned short aweight[4]; };

extern "C" {
void AllocStack__4DMASi(DMAS *, int);
void AddDmaCnt__4DMAS(DMAS *);
void *PvAllocSwClearImpl__Fi(ALLOCREQ *);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
void UnpackHelper__4VIFS3UPKiiPiPPUi(VIFS *, int, int, int, int *, void *);
void AddVifStcycl__4VIFSii(VIFS *, int, int);
void AddVifStrow__4VIFSP2QW(VIFS *, void *);
void AddVifStmask__4VIFSUi(VIFS *, int);
void AddVifMscal__4VIFSPv(VIFS *, void *);
void EndDmaCnt__4DMAS(DMAS *);
void AddDmaRet__4DMAS(DMAS *);
void DMAS_DetachCopyPermanent(void *, void *, void *, void *);
SHD *PshdFromIndex(int);
int func_001EC688(void *, int, int, void *);
float func_002599D8(VECTOR *);
float func_002599E0(VECTOR *);
float func_002599E8(VECTOR *);
void func_001699E8(void *, GLOBREC *, GLOBINFO *, A18 *, int, int, int, int, CBinaryInputStream *);
extern char B_002DEB60[];
extern int D_002BE540[];
extern int D_002BE558[];
extern char VU1_START_0[];
extern char D_00001910[];
extern char D_00001A68[];
}
void CopyAb(void *, void *, unsigned int);

static inline void *PvAllocSwClear(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return PvAllocSwClearImpl__Fi(&req);
}

static inline void *PvAllocStack(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return PvAllocStackImpl__Fi(&req);
}

static inline int MinInt(int a, int b)
{
    return a < b ? a : b;
}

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

extern "C" void LoadGlobIndexedFromBrx(void *pv, GLOBREC *pglob, GLOBINFO *pglobi, GLOBLOADINFO *pload, A18 *arg4, int arg5, CBinaryInputStream *pbis)
{
    VIFS vifs;
    CStackFrame frame;
    UNP *punpack;
    unsigned char *pweights;
    VECTOR *pvtx;
    int dmaOut;
    int count = 0;
    AllocStack__4DMASi(&vifs, 0x2000);
    AddDmaCnt__4DMAS(&vifs);
    pglob->cweight = pbis->U8Read();
    pglobi->aweight = (GLOBWEIGHT *)PvAllocSwClear(pglob->cweight * sizeof(GLOBWEIGHT));
    for (; count < pglob->cweight; count++) {
        GLOBWEIGHT *pweight = &pglobi->aweight[count];
        pweight->field_0x0 = pbis->S32Read();
        pweight->field_0x8 = pbis->S16Read();
    }
    int base = 0x1B;
    if (pglob->cweight != 0) {
        pglob->base = 0x1B;
        base = pglob->cweight * 4 + 0x1B;
    }
    int index = 0;
    int cpass = pbis->S16Read();
    if (cpass > 0) {
        do {
            CStackFrame framePass;
            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xD, 4, 0xA, 0, &punpack);
            memset(punpack, 0, 0x20);
            switch (index) {
            case 0:
                punpack->w[0] |= 1;
                if (cpass == 1)
                    punpack->w[0] |= 8;
                if (pload->field_0x8 == 2)
                    punpack->w[0] |= 0x400;
                break;
            case 1:
                punpack->w[0] = 2;
                break;
            }
            punpack->w[1] = base;
            SHD *pshd = PshdFromIndex(pbis->U16Read());
            int cvtx = pbis->U8Read();
            int cpos = pbis->U8Read();
            VECTOR *apos = (VECTOR *)PvAllocStack(cpos * sizeof(VECTOR));
            int ipos;
            int ivtx;
            for (ipos = 0; ipos < cpos; ipos++)
                pbis->ReadVector(&apos[ipos]);
            unsigned char *aweight;
            int cweight = MinInt(pglob->cweight, 4);
            if (pglob->cweight != 0) {
                for (int slot = 0; slot < 4; slot++)
                    punpack->aweight[slot] = pglob->base + pbis->U8Read() * 4;
                aweight = (unsigned char *)PvAllocStack(cweight * cpos);
                CBinaryInputStream_Read_thunk(pbis, cweight * cpos, aweight);
            } else {
                aweight = 0;
            }
            unsigned char *aipos = (unsigned char *)PvAllocStack(cvtx);
            CBinaryInputStream_Read_thunk(pbis, cvtx, aipos);
            int cbBits = (cvtx + 31) / 32 * 4;
            unsigned int *abits = (unsigned int *)PvAllocStack(cbBits);
            CBinaryInputStream_Read_thunk(pbis, cbBits, abits);
            unsigned int *pbits = abits;
            unsigned int mask = 1;
            int cursor = base;
            for (int ishd = 0; ishd < pshd->cpart; ishd++) {
                punpack->ashd[ishd] = cursor;
                cursor += func_001EC688(pshd, ishd, cursor, &vifs);
            }
            cursor++;
            punpack->w[8] = cursor;
            cursor += cvtx * 2;
            punpack->w[9] = cursor;
            punpack->w[2] = cvtx;
            AddVifStcycl__4VIFSii(&vifs, 1, 2);
            if (pglob->cweight != 0) {
                if (cweight < 4) {
                    AddVifStrow__4VIFSP2QW(&vifs, B_002DEB60);
                    AddVifStmask__4VIFSUi(&vifs, D_002BE540[cweight]);
                }
                UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, D_002BE558[cweight], cvtx, punpack->w[8], 0, &pweights);
                if (cweight < 4)
                    AddVifStmask__4VIFSUi(&vifs, 0);
            }
            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, 0xC, cvtx, punpack->w[8] + 1, 0, &pvtx);
            AddVifStcycl__4VIFSii(&vifs, 1, 1);
            for (ivtx = 0; ivtx < cvtx; ivtx++) {
                ipos = aipos[ivtx];
                SetVertexPos(&pvtx[ivtx], apos[ipos]);
                if (*pbits & mask)
                    pvtx[ivtx].w = 8421376.0f;
                else
                    pvtx[ivtx].w = 8417280.0f;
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
                    CopyAb(pweights + ivtx * cweight, aweight + ipos * cweight, cweight);
                }
            }
            AddVifMscal__4VIFSPv(&vifs, VU1_START_0);
            AddVifMscal__4VIFSPv(&vifs, D_00001910);
            AddVifMscal__4VIFSPv(&vifs, D_00001A68);
            index++;
        } while (index < cpass);
    }
    EndDmaCnt__4DMAS(&vifs);
    AddDmaRet__4DMAS(&vifs);
    DMAS_DetachCopyPermanent(&vifs, &pglob->dma, &dmaOut, &pglobi->dma);
    func_001699E8(pv, pglob, pglobi, arg4, arg5, 0, 0, 0, pbis);
}
