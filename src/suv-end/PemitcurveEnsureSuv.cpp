#include "emitter.h"
extern "C" void SetSuvSuvs(EMITTER *, int);
extern "C" int * PemitcurveEnsureSuv(EMITTER *pemitter, int ensk)
{
    if (ensk == 1)
        SetSuvSuvs(pemitter, 2);
    return (int *)&pemitter->pemitb->emitok;
}
