// SPDX-License-Identifier: GPL-3.0-or-later
#include "blip.h"
#include "cm.h"
#include "alloc.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
extern char g_2dea28[];
extern MATRIX4 RO_002A2D00;
extern MATRIX4 RO_002A2D30;
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
int FIsLoInWorld(LO *);
int CPvDl__FP2DL(DL *);
QW PosLoWorld(LO *);
MATRIX4 *PmatLoWorld(LO *);
int FInsideCmFrustrum(CM *, QW, QW);
int FInsideCmMrd(CM *, QW, float *, float);
void func_0013A688(BLIPG *);
void *OnGameLoad__FP4GAME();
void AddDmaCnt__4DMAS(void *);
void AddDmaRet__4DMAS(void *);
void EndDmaCnt__4DMAS(void *);
void AddVifUnpack__4VIFS3UPKiPvi(void *, int, int, void *, int);
void AddVifUnpackRefs__4VIFS3UPKiPviPPPv(void *, int, int, void *, int, void *);
void AddVifStcycl__4VIFSii(void *, int, int);
void AddVifMscal__4VIFSPv(void *, void *);
void AddVifFlush__4VIFS(void *);
}
struct BLIPDRAW { MATRIX4 mat; };
struct BLIPPACK { int count; int zero; void *cursor; };
struct BLIPUNPACK { u16 addr; u16 end; u16 count; };
extern "C" void DrawBlipg(BLIPG *pblipg)
{
    char frame[16] __attribute__((aligned(16)));
    CStackFrame_Construct(frame);
    EMITTER *source = (EMITTER *)pblipg->ploSource;
    BLIPDRAW *draw = 0;
    int count = 0;
    if (source == 0 || source->dlSrc.head == 0) {
        QW offset = VectorSub(pblipg->center, B_002DDF40.mat.row[3]);
        if (FInsideCmFrustrum(&B_002DDF40, offset, QuadFromFloat(pblipg->radius))) {
            count = 1;
            draw = (BLIPDRAW *)&RO_002A2D30;
        }
    } else {
        ALLOCREQ req;
        req.cb = CPvDl__FP2DL(&source->dlSrc) * sizeof(BLIPDRAW);
        req.cbAlign = 16;
        draw = (BLIPDRAW *)PvAllocStackImpl__Fi(&req);
        for (EMITTER *src = (EMITTER *)source->dlSrc.head; src; src = *(EMITTER **)((char *)src + source->dlSrc.ibDle)) {
            if (!FIsLoInWorld(src))
                continue;
            LO *parent = src->pemitb->pinfo->plo;
            QW pos = PosLoWorld(parent ? parent : (LO *)src);
            LO *basis = parent ? parent : (LO *)src->psoParent;
            MATRIX4 *mat = basis ? PmatLoWorld(basis) : &RO_002A2D00;
            QW world = VectorAdd(TransformVector(pblipg->center, mat->row[0], mat->row[1], mat->row[2]), pos);
            QW offset = VectorSub(world, B_002DDF40.mat.row[3]);
            float t;
            if (FInsideCmFrustrum(&B_002DDF40, offset, QuadFromFloat(pblipg->radius)) &&
                FInsideCmMrd(&B_002DDF40, offset, &t, src->radius)) {
                BLIPDRAW *entry = &draw[count++];
                entry->mat.row[0] = mat->row[0];
                entry->mat.row[1] = mat->row[1];
                entry->mat.row[2] = mat->row[2];
                entry->mat.row[3] = pos;
                entry->mat.mat[0][3] = 0.0f;
                entry->mat.mat[1][3] = 0.0f;
                entry->mat.mat[2][3] = 0.0f;
                entry->mat.mat[3][3] = 1.0f;
            }
        }
    }
    if (count != 0) {
        BLIPPACK *pack = (BLIPPACK *)OnGameLoad__FP4GAME();
        pack->count = 12;
        pack->zero = 0;
        void *cursor = ((void **)g_2dea28)[3];
        AddDmaCnt__4DMAS(g_2dea28);
        int prepared = 0;
        for (BLIP *blip = (BLIP *)pblipg->dlBlips.head; blip; blip = (BLIP *)blip->dle.next) {
            BLIPBUF *buf = &blip->buffers[blip->iblipfLatest];
            for (int i = 0; i < count; i++) {
                if (prepared < 2) {
                    ++prepared;
                    func_0013A688(pblipg);
                }
                BLIPUNPACK unpack;
                unpack.addr = 0x34;
                unpack.end = blip->cblipe * 10 + 0x34;
                unpack.count = blip->cblipe;
                AddVifUnpack__4VIFS3UPKiPvi(g_2dea28, 9, 1, &unpack, 0);
                AddVifUnpack__4VIFS3UPKiPvi(g_2dea28, 0xC, 4, &draw[i], 7);
                AddVifStcycl__4VIFSii(g_2dea28, 1, 10);
                if (pblipg->blipok == 1)
                    AddVifUnpackRefs__4VIFS3UPKiPviPPPv(g_2dea28, 0xC, blip->cblipe, buf->vel, 0, 0);
                AddVifUnpackRefs__4VIFS3UPKiPviPPPv(g_2dea28, 0xC, blip->cblipe, buf->row, 0, 0);
                AddVifUnpackRefs__4VIFS3UPKiPviPPPv(g_2dea28, 0xC, blip->cblipe, buf->pos, 0, 0);
                AddVifStcycl__4VIFSii(g_2dea28, 1, 1);
                if (pblipg->blipok == 0)
                    AddVifMscal__4VIFSPv(g_2dea28, 0);
                else if (pblipg->blipok == 1)
                    AddVifMscal__4VIFSPv(g_2dea28, (void *)0x390);
                else if (pblipg->blipok == 2)
                    AddVifMscal__4VIFSPv(g_2dea28, (void *)0x870);
                AddVifFlush__4VIFS(g_2dea28);
            }
        }
        EndDmaCnt__4DMAS(g_2dea28);
        AddDmaRet__4DMAS(g_2dea28);
        pack->cursor = cursor;
    }
    CStackFrame_Destructor(frame, 2);
}
