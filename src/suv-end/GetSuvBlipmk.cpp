#include "sly2.h"
#include "emitter.h"
extern "C" EMITPARAMS *PemitblipEnsureSuv(EMITTER *, int);
extern "C" int GetSuvBlipmk(EMITTER *pemitter)
{
    return PemitblipEnsureSuv(pemitter, 0)->kind;
}
