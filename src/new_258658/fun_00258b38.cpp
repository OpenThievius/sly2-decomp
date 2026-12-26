#include "emitter.h"
extern "C" void SetEmitterEmitok(EMITTER *, int);
int * func_00258B38(EMITTER *pemitter, int ensk)
{
    if (ensk == 1)
        SetEmitterEmitok(pemitter, 2);
    return &pemitter->pemitb->emitok;
}
