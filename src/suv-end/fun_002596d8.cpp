#include "sly2.h"
#include "emitter.h"
extern "C" EMITPARAMS *func_002593B8(EMITTER *, int);
extern "C" int func_002596D8(EMITTER *pemitter)
{
    return func_002593B8(pemitter, 0)->kind;
}
