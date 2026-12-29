// SPDX-License-Identifier: GPL-3.0-or-later
#include "emitter.h"
#include "alloc.h"
extern "C" {
EMITB *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, EMITB *);
EMITB *PemitbEnsureSuv(EMITTER *emitter, s32 ensk) {
    if (ensk == 1) {
        emitter->ensured = ensk;
        EMITB *pemitb = emitter->pemitb;
        if (pemitb->cref >= 2) {
            pemitb->cref--;
            ALLOCREQ request;
            request.cb = 0x100;
            request.cbAlign = 0x10;
            EMITB *pemitbOwn = PvAllocSwCopyImpl__FiPv(&request, emitter->pemitb);
            emitter->pemitb = pemitbOwn;
            pemitbOwn->cref = ensk;
        }
    }
    return emitter->pemitb;
}
}
