// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "emitter.h"
#include "emitmesh.h"
#include "alloc.h"
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" EMITB *PemitbEnsureEmitter(EMITTER *, int);
static inline sptr Alloc(int size)
{
    ALLOCREQ request;
    request.cb = size;
    request.cbAlign = 0x10;
    return (sptr)AllocateZeroedFrontMemory(&request);
}
extern "C" void SetEmitterEmitok(EMITTER *emitter, int emitok)
{
    int current = emitter->pemitb->emitok;
    if (current != emitok) {
        if (current == EMITOK_POINT) {
            EMITB *pemitb = PemitbEnsureEmitter(emitter, 1);
            pemitb->emitok = emitok;
            switch (emitok) {
            case EMITOK_BOX:
                pemitb->field_0x30 = Alloc(sizeof(EMITBBOX));
                break;
            case EMITOK_CURVE:
                pemitb->field_0x30 = -1;
                break;
            case EMITOK_MESH:
                pemitb->field_0x30 = Alloc(sizeof(EMITMESH));
                break;
            }
        }
    }
}
