#include "sly2.h"
#include "emitter.h"
extern "C" EMITPARAMS D_002BDE10;
extern "C" EMITPARAMS B_002DE720;
extern "C" EMITB *PemitbEnsureSuv(EMITTER *, int);

extern "C" EMITPARAMS *PemitblipEnsureSuv(EMITTER *pemitter, int ensk)
{
    EMITB *pemitb = PemitbEnsureSuv(pemitter, ensk);
    if (ensk == 1 && pemitb->emitpk == EMITPK_NONE) {
        pemitb->emitpk = EMITPK_BLIP;
        pemitb->params = D_002BDE10;
    }
    if (pemitb->emitpk != EMITPK_BLIP)
        return &B_002DE720;
    return &pemitb->params;
}
