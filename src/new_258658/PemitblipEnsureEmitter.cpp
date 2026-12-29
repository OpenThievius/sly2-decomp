#include "emitter.h"
extern "C" EMITRIP g_blipParamsDefault;
extern "C" EMITRIP B_002DE720;
extern "C" EMITB *PemitbEnsureEmitter(EMITTER *, int);

extern "C" EMITRIP *PemitblipEnsureEmitter(EMITTER *pemitter, int ensk)
{
    EMITB *pemitb = PemitbEnsureEmitter(pemitter, ensk);
    if (ensk == 1 && pemitb->emitpk == EMITPK_NONE) {
        pemitb->emitpk = EMITPK_BLIP;
        pemitb->emitrip = g_blipParamsDefault;
    }
    if (pemitb->emitpk != EMITPK_BLIP)
        return &B_002DE720;
    return &pemitb->emitrip;
}
