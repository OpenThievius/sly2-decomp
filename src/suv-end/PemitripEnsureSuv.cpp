#include "sly2.h"
#include "emitter.h"
extern "C" EMITPARAMS g_ripParamsDefault;
extern "C" EMITPARAMS B_002DE720;
extern "C" EMITB *PemitbEnsureSuv(EMITTER *, int);

extern "C" EMITPARAMS *PemitripEnsureSuv(EMITTER *pemitter, int ensk)
{
    EMITB *pemitb = PemitbEnsureSuv(pemitter, ensk);
    if (ensk == 1 && pemitb->emitpk == EMITPK_NONE) {
        pemitb->emitpk = ensk;
        pemitb->params = g_ripParamsDefault;
    }
    if (pemitb->emitpk != EMITPK_RIP)
        return &B_002DE720;
    return &pemitb->params;
}
