#include "emitter.h"
extern "C" EMITRIP D_002BDE70;
extern "C" EMITRIP B_002DE720;
extern "C" EMITB *PemitbEnsureEmitter(EMITTER *, int);

extern "C" EMITRIP *PemitripEnsureEmitter(EMITTER *pemitter, int ensk)
{
    EMITB *pemitb = PemitbEnsureEmitter(pemitter, ensk);
    if (ensk == 1 && pemitb->emitpk == -1) {
        pemitb->emitpk = ensk;
        pemitb->emitrip = D_002BDE70;
    }
    if (pemitb->emitpk != 1)
        return &B_002DE720;
    return &pemitb->emitrip;
}
