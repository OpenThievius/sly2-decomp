#include "emitter.h"
#include "bytes8.h"
#include "bytes12.h"
extern "C" {
EMITPARAMS *func_002593B8(EMITTER *, int);
extern const BYTES8 D_002BDE50;
extern const int g_2bde58;
extern const BYTES12 D_002BDE60;
}
extern "C" void func_00259608(EMITTER *pemitter, int ript)
{
    EMITPARAMS *pript = func_002593B8(pemitter, 1);
    if (pript->kind == ript || pript->kind != -1)
        return;
    pript->kind = ript;
    switch (ript) {
    case 2:
        *(BYTES8 *)&pript->payload = D_002BDE50;
        break;
    case 3:
        pript->payload = g_2bde58;
        break;
    case 8:
        *(BYTES12 *)&pript->payload = D_002BDE60;
        break;
    }
}
