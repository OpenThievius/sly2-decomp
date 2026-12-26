#include "emitter.h"
extern "C" void SetEmitterEmitok(EMITTER *, int);
int * func_00258AC8(EMITTER *pemitter, int ensk)
{
    if (ensk == 1)
        SetEmitterEmitok(pemitter, 0);
    return &pemitter->pemitb->emitok;
}
