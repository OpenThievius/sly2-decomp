// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "emitter.h"
#include "alloc.h"
#include "emitmesh.h"
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" EMITB *PemitbEnsureSuv(EMITTER *, int);
static inline void *Alloc(int size)
{
    ALLOCREQ request;
    request.cb = size;
    request.cbAlign = 0x10;
    return AllocateZeroedFrontMemory(&request);
}
extern "C" void SetSuvSuvs(EMITTER *emitter, int emitok)
{
    int emitokOld = emitter->pemitb->emitok;
    if (emitokOld != emitok) {
        if (emitokOld == EMITOK_POINT) {
            EMITB *emitb = PemitbEnsureSuv(emitter, 1);
            emitb->emitok = emitok;
            switch (emitok) {
            case EMITOK_BOX:
                emitb->pbox = (EMITBBOX *)Alloc(sizeof(EMITBBOX));
                break;
            case EMITOK_CURVE:
                emitb->field_0x30 = -1;
                break;
            case EMITOK_MESH:
                emitb->pemitmesh = (EMITMESH *)Alloc(sizeof(EMITMESH));
                break;
            }
        }
    }
}
