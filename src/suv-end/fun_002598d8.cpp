#include "sly2.h"
#include "emitter.h"
extern "C" EMITPARAMS *func_00259330(EMITTER *, int);
extern "C" int func_002598D8(EMITTER *pemitter)
{
    return func_00259330(pemitter, 0)->kind;
}
