#include "emitter.h"
extern "C" EMITRIP D_002BDE10;
extern "C" EMITRIP B_002DE720;
extern "C" EMITB *PemitbEnsureEmitter(EMITTER *, int);

extern "C" EMITRIP *PemitblipEnsureEmitter(EMITTER *pemitter, int ensk)
{
    EMITB *pemitb = PemitbEnsureEmitter(pemitter, ensk);
    if (ensk == 1 && pemitb->emitpk == EMITPK_NONE) {
        pemitb->emitpk = EMITPK_BLIP;
        pemitb->emitrip = D_002BDE10;
    }
    if (pemitb->emitpk != EMITPK_BLIP)
        return &B_002DE720;
    return &pemitb->emitrip;
}
