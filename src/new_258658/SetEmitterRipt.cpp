// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "bytes8.h"
#include "bytes12.h"
#include "emitter.h"
extern "C" {
EMITRIP *PemitripEnsureEmitter(EMITTER *, int);
extern const BYTES8 g_ript2PayloadDefault;
extern const int g_2bde58;
extern const BYTES12 g_ript8PayloadDefault;
}
extern "C" void SetEmitterRipt(void *pemitter, int ript)
{
    EMITRIP *pemitrip = PemitripEnsureEmitter((EMITTER *)pemitter, 1);
    if (pemitrip->ript == ript || pemitrip->ript != -1)
        return;
    pemitrip->ript = ript;
    switch (ript) {
    case 2:
        *(BYTES8 *)&pemitrip->radiusBounce = g_ript2PayloadDefault;
        break;
    case 3:
        *(int *)&pemitrip->radiusBounce = g_2bde58;
        break;
    case 8:
        *(BYTES12 *)&pemitrip->radiusBounce = g_ript8PayloadDefault;
        break;
    }
}
