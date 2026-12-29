// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "emitter.h"
struct B16 { char b[16]; };
extern "C" EMITPARAMS *PemitblipEnsureSuv(EMITTER *, int);
extern float g_2bde00;
extern B16 g_blipmkPayloadDefault;
extern "C" void SetSuvBlipmk(EMITTER *emitter, int blipmk)
{
    EMITPARAMS *pparams = PemitblipEnsureSuv(emitter, 1);
    if (pparams->kind == blipmk || emitter->pemitb->params.kind != 0)
        return;
    pparams->kind = blipmk;
    if (blipmk != 1) {
        if (blipmk == 2)
            *(B16 *)&pparams->payload = g_blipmkPayloadDefault;
    } else {
        pparams->payloadFloat = g_2bde00;
    }
}
