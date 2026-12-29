// SPDX-License-Identifier: GPL-3.0-or-later
#include "emitter.h"
#include "alloc.h"
extern "C" {
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *request, void *source);
EMITB *PemitbEnsureEmitter(EMITTER *emitter, s32 ensk) {
    if (ensk == 1) {
        emitter->ensured = ensk;
        EMITB *pemitb = emitter->pemitb;
        if (pemitb->cref >= 2) {
            pemitb->cref--;
            ALLOCREQ request;
            request.cb = sizeof(EMITB);
            request.cbAlign = 0x10;
            EMITB *pemitbCopy = (EMITB *)PvAllocSwCopyImpl__FiPv(&request, emitter->pemitb);
            emitter->pemitb = pemitbCopy;
            pemitbCopy->cref = ensk;
        }
    }
    return emitter->pemitb;
}
}
