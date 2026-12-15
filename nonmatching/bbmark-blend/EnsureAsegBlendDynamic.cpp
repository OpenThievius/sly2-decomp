// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"
#include "alloc.h"
#include "xf.h"

struct MRSGC;
struct ASEGBL : ASEG {
    u8 unknown_0xB8[8];
    s32 cbBl;
    s32 cbl;
    char *abl;
    s32 cmrsgc;
    MRSGC *pamrsgc;
    s32 dominant;
    ASEG *pasegEvents;
};
struct BLENDENTRY { f32 w; ASEG *paseg; };
struct BLACR {
    void *pvt;
    ASEG *paseg;
    void *padof;
    s32 *an;
    QW dof;
};
struct BLDOF { s32 n0; s32 n4; void *p8; };
extern "C" {
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
LO *PloNew(int, ALO *, int, int);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *PvAllocSwClearImpl__Fi(ALLOCREQ *);
void *PvAllocStackClearImpl__Fi(ALLOCREQ *);
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
void BindAsegChn(ASEG *, ALO *, ASEGCHN *, SO **, XF **);
QW GetXfDofValue(XF *, XF *);
void CFramePtr_Assign(void *, void *);
void ReblendAsegbl(ASEGBL *);
BLACR *PacrNew(int);
BLACR *PacpNew__F4ACVK(int);
}
static inline void *AllocBlend(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 16;
    return PvAllocSwImpl__Fi(&req);
}
static inline void *AllocBlendClear(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 16;
    return PvAllocSwClearImpl__Fi(&req);
}
static inline void *AllocBlendStack(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 16;
    return PvAllocStackClearImpl__Fi(&req);
}
static inline void *CopyBlend(int cb, void *pv)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 16;
    return PvAllocSwCopyImpl__FiPv(&req, pv);
}
static inline BLENDENTRY *BlendEntry(void *abl, int cb, int i)
{
    return (BLENDENTRY *)((char *)abl + i * cb);
}
static inline BLACR *EnsureBlendCurve(ASEGBL *pbl, ALO *palo, ASEGCHN *pchn, int cbl)
{
    BLACR *pacr = (BLACR *)pchn->panim;
    if (pacr == 0) {
        pacr = PacrNew(5);
        SO *pso;
        XF *pxf;
        BindAsegChn(pbl, palo, pchn, &pso, &pxf);
        pacr->dof = GetXfDofValue(pxf, pxf);
        pacr->paseg = pbl;
        pacr->padof = (char *)pbl->pamrsgc;
        pacr->an = (s32 *)AllocBlendClear(cbl * 4);
        pchn->panim = (ASEGANIM *)pacr;
    }
    return pacr;
}
static inline BLACR *EnsureBlendPosition(ASEGBL *pbl, ASEGCHN *pchn, int cbl)
{
    BLACR *pacr = (BLACR *)pchn->panim;
    if (pacr == 0) {
        pacr = PacpNew__F4ACVK(2);
        pacr->paseg = pbl;
        pacr->padof = (char *)pbl->pamrsgc;
        pacr->an = (s32 *)AllocBlendClear(cbl * 4);
        pchn->panim = (ASEGANIM *)pacr;
        pchn->grf |= 0x80000000;
    }
    return pacr;
}
extern "C" void EnsureAsegBlendDynamic(ALO *palo, int cb, int cbl, void *abl, int cdof, int *an0, int *an4, ASEGBL **ppbl)
{
    ASEG *first = 0;
    ASEG *frame = 0;
    ASEG *events = 0;
    for (int i = 0; i < cbl; i++) {
        ASEG *pseg = BlendEntry(abl, cb, i)->paseg;
        if (pseg != 0) {
            if (first == 0)
                first = pseg;
            if (events == 0 && (pseg->cevent || pseg->wordsA8[0] || pseg->iea))
                events = pseg;
            if (frame == 0 && pseg->pframe != 0)
                frame = pseg;
        }
    }
    if (first == 0) {
        *ppbl = 0;
        return;
    }
    char stackFrame[16];
    CStackFrame_Construct(stackFrame);
    ASEGBL *pbl = (ASEGBL *)PloNew(0x6E, palo, -1, -1);
    pbl->Remove();
    pbl->cbBl = cb;
    pbl->cbl = cbl;
    pbl->abl = (char *)abl;
    pbl->cmrsgc = cdof;
    BLDOF *dof = (BLDOF *)AllocBlend(cdof * sizeof(BLDOF));
    pbl->pamrsgc = (MRSGC *)dof;
    for (int i = 0; i < cdof; i++) {
        dof[i].n0 = an0[i];
        dof[i].n4 = an4[i];
        dof[i].p8 = AllocBlend(dof[i].n4 * 8);
    }
    if (events != 0) {
        pbl->cevent = events->cevent;
        pbl->aevent = events->aevent;
        pbl->iea = events->iea;
        pbl->paea = (float *)CopyBlend(events->iea * 16, events->paea);
        pbl->wordsA8[0] = events->wordsA8[0];
        pbl->wordsA8[1] = events->wordsA8[1];
    }
    int cent = 0;
    for (int i = 0; i < cbl; i++) {
        ASEG *pseg = BlendEntry(abl, cb, i)->paseg;
        if (pseg != 0)
            cent += pseg->cchn;
    }
    pbl->achn = (ASEGCHN *)AllocBlendStack(cent * sizeof(ASEGCHN));
    pbl->cchn = 0;
    for (int i = 0; i < cbl; i++) {
        ASEG *pseg = BlendEntry(abl, cb, i)->paseg;
        if (pseg == 0)
            continue;
        for (int j = 0; j < pseg->cchn; j++) {
            ASEGCHN *chn = &pseg->achn[j];
            if (chn->grf & 0x40000000)
                continue;
            ASEGCHN *dst;
            int k;
            for (k = 0; k < pbl->cchn; k++) {
                dst = &pbl->achn[k];
                if ((chn->grf & 0x3FFFFFFF) == (dst->grf & 0x3FFFFFFF))
                    break;
            }
            if (k == pbl->cchn) {
                dst = &pbl->achn[pbl->cchn++];
                dst->grf = (dst->grf & 0xFFF00000) | (chn->grf & 0xFFFFF);
                dst->grf = (dst->grf & 0xC00FFFFF) | (chn->grf & 0x3FF00000);
            }
            BLACR *curve;
            if (chn->grf & 0x80000000)
                curve = EnsureBlendPosition(pbl, dst, cbl);
            else
                curve = EnsureBlendCurve(pbl, palo, dst, cbl);
            curve->an[i] = (s32)chn->panim;
        }
    }
    pbl->achn = (ASEGCHN *)CopyBlend(pbl->cchn * sizeof(ASEGCHN), pbl->achn);
    pbl->priorityAct = first->priorityAct;
    pbl->svtMaster = first->svtMaster;
    pbl->dominant = -1;
    if (frame != 0)
        CFramePtr_Assign(pbl, frame->pframe);
    for (int i = 0; i < cbl; i++) {
        BLENDENTRY *entry = BlendEntry(abl, cb, i);
        entry->w = entry->paseg == first ? 1.0f : 0.0f;
    }
    ReblendAsegbl(pbl);
    *ppbl = pbl;
    CStackFrame_Destructor(stackFrame, 2);
}
