// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
int memcmp(const void *, const void *, unsigned int);
#include "alloc.h"
#include "emitter.h"
extern "C" void PostLoLoad(LO *plo);
extern "C" {
struct LO;
void *PloFindSwObject_thunk(void *, int, int, void *);
EMITB *PemitbEnsureEmitter(EMITTER *emitter, s32 ensk);
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern char B_003DD490[];
extern EMITBINFO D_002CE4A0;
}
extern "C" void BindEmitter(EMITTER *emitter)
{
    void *apobj[5]; /* the objects an EMITBINFO holds */
    PostLoLoad(emitter);
    int oidReference = emitter->pemitb->oidReference;
    int oidCurve = -1;
    if (emitter->pemitb->emitok == EMITOK_CURVE)
        oidCurve = emitter->pemitb->oidCurve;
    memset(apobj, 0, sizeof(apobj));
    if (oidReference != -1)
        apobj[0] = PloFindSwObject_thunk(B_003DD490, 4, oidReference, emitter);
    if (oidCurve != -1) {
        apobj[1] = PloFindSwObject_thunk(B_003DD490, 4, oidCurve, emitter);
        apobj[0] = 0;
    }
    EMITB *emitb = emitter->pemitb;
    int emitpk = emitb->emitpk;
    if (emitpk != EMITPK_BLIP) {
        if (emitpk == EMITPK_RIP) {
            int oidA = emitb->params.oidA;
            int oidB = emitb->params.oidB;
            int oidC = emitb->params.oidC;
            if (oidA != -1)
                apobj[2] = PloFindSwObject_thunk(B_003DD490, 4, oidA, emitter);
            if (oidB != -1)
                apobj[3] = PloFindSwObject_thunk(B_003DD490, 4, oidB, emitter);
            if (oidC != -1)
                apobj[4] = PloFindSwObject_thunk(B_003DD490, 4, oidC, emitter);
        }
    } else {
        int oid = emitb->params.oidSpline;
        if (oid != -1)
            apobj[2] = PloFindSwObject_thunk(B_003DD490, 4, oid, emitter);
    }
    if (emitter->pemitb->pinfo == 0)
        emitter->pemitb->pinfo = &D_002CE4A0;
    if (memcmp(emitter->pemitb->pinfo, apobj, sizeof(apobj)) != 0) {
        PemitbEnsureEmitter(emitter, 1);
        ALLOCREQ req;
        ALLOCREQ *preq = &req;
        preq->cb = sizeof(apobj);
        preq->cbAlign = 0x10;
        emitter->pemitb->pinfo = (EMITBINFO *)PvAllocSwCopyImpl__FiPv(preq, apobj);
    }
}
