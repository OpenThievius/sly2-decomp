#include "sly2.h"
#include "emitter.h"
extern "C" EMITPARAMS *PemitripEnsureSuv(EMITTER *, int);
extern "C" int GetSuvRipt(EMITTER *pemitter)
{
    return PemitripEnsureSuv(pemitter, 0)->kind;
}
