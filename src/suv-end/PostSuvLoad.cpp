#include "sly2.h"
#include "emitter.h"
int memcmp(const void *, const void *, unsigned int);
#include "alloc.h"
struct SW;
extern "C" void PostLoLoad(LO *plo);
extern "C" {
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
EMITB *PemitbEnsureSuv(EMITTER *emitter, s32 ensk);
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern SW g_sw;
extern char D_002CE4B8[];
}
extern "C" void PostSuvLoad(EMITTER *emitter)
{
    void *apinfo[5];
    PostLoLoad(emitter);
    int oidReference = emitter->pemitb->oidReference;
    int oidCurve = -1;
    if (emitter->pemitb->emitok == EMITOK_CURVE)
        oidCurve = emitter->pemitb->field_0x30;
    memset(apinfo, 0, sizeof(apinfo));
    if (oidReference != -1)
        apinfo[0] = PloFindSwObject_thunk(&g_sw, 4, oidReference, emitter);
    if (oidCurve != -1) {
        apinfo[1] = PloFindSwObject_thunk(&g_sw, 4, oidCurve, emitter);
        apinfo[0] = 0;
    }
    EMITB *emitb = emitter->pemitb;
    int emitpk = emitb->emitpk;
    if (emitpk != EMITPK_BLIP) {
        if (emitpk == EMITPK_RIP) {
            int oidA = emitb->params.oidA;
            int oidB = emitb->params.oidB;
            int oidC = emitb->params.oidC;
            if (oidA != -1)
                apinfo[2] = PloFindSwObject_thunk(&g_sw, 4, oidA, emitter);
            if (oidB != -1)
                apinfo[3] = PloFindSwObject_thunk(&g_sw, 4, oidB, emitter);
            if (oidC != -1)
                apinfo[4] = PloFindSwObject_thunk(&g_sw, 4, oidC, emitter);
        }
    } else {
        int oid = emitb->params.oidSpline;
        if (oid != -1)
            apinfo[2] = PloFindSwObject_thunk(&g_sw, 4, oid, emitter);
    }
    if (emitter->pemitb->pinfo == 0)
        emitter->pemitb->pinfo = (EMITBINFO *)D_002CE4B8;
    if (memcmp(emitter->pemitb->pinfo, apinfo, sizeof(apinfo)) != 0) {
        PemitbEnsureSuv(emitter, 1);
        ALLOCREQ req;
        ALLOCREQ *preq = &req;
        preq->cb = sizeof(apinfo);
        preq->cbAlign = 0x10;
        emitter->pemitb->pinfo = (EMITBINFO *)PvAllocSwCopyImpl__FiPv(preq, apinfo);
    }
}
