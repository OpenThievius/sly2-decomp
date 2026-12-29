#include "emitter.h"
#include "bytes8.h"
#include "bytes12.h"
extern "C" {
EMITPARAMS *PemitripEnsureSuv(EMITTER *, int);
extern const BYTES8 g_ript2PayloadDefault;
extern const int g_2bde58;
extern const BYTES12 g_ript8PayloadDefault;
}
extern "C" void SetSuvRipt(EMITTER *pemitter, int ript)
{
    EMITPARAMS *pparams = PemitripEnsureSuv(pemitter, 1);
    if (pparams->kind == ript || pparams->kind != -1)
        return;
    pparams->kind = ript;
    switch (ript) {
    case 2:
        *(BYTES8 *)&pparams->payload = g_ript2PayloadDefault;
        break;
    case 3:
        pparams->payload = g_2bde58;
        break;
    case 8:
        *(BYTES12 *)&pparams->payload = g_ript8PayloadDefault;
        break;
    }
}
