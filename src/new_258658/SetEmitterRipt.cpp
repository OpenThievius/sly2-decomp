// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "bytes8.h"
#include "bytes12.h"
struct RIPT { int ript; u8 unknown_0x4[0x2C]; BYTES12 payload; };
extern "C" {
RIPT *PemitripEnsureEmitter(void *, int);
extern const BYTES8 D_002BDE50;
extern const int g_2bde58;
extern const BYTES12 D_002BDE60;
}
extern "C" void SetEmitterRipt(void *pemitter, int ript)
{
    RIPT *pript = PemitripEnsureEmitter(pemitter, 1);
    if (pript->ript == ript || pript->ript != -1)
        return;
    pript->ript = ript;
    switch (ript) {
    case 2:
        pript->payload.first = D_002BDE50;
        break;
    case 3:
        *(int *)&pript->payload = g_2bde58;
        break;
    case 8:
        pript->payload = D_002BDE60;
        break;
    }
}
