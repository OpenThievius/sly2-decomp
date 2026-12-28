#include "alloc.h"
#include "jsg.h"
extern "C" void CLo_Clone(LO *plo, LO *ploBase);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern "C" void CSeq_Clone(JSG *seq, JSG *seqBase)
{
    CLo_Clone(seq, seqBase);
    if (seq->fOwnsAjsge != 0) {
        void *src = seq->ajsge;
        ALLOCREQ req;
        req.cb = seq->cjsgeMax * CB_JSGE;
        req.cbAlign = 0x10;
        seq->ajsge = PvAllocSwCopyImpl__FiPv(&req, src);
    }
}
