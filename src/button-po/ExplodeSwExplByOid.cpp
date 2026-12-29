// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "swfind.h"
#include "expl.h"
extern "C" void ExplodeSwExplByOid(SW *psw, int oid, int oidTarget, int oidExtra, LO *ploContext, LO *ploUnused, float g)
{
    EXPL *pexpl = (EXPL *)PloFindSwObject_thunk(psw, 4, oid, ploContext);
    if (!pexpl)
        return;
    EXPLSO explso;
    explso.grfexpl = 0;
    if (oidTarget != -1) {
        LO *ploTarget = PloFindSwObject_thunk(psw, 4, oidTarget, ploContext);
        if (ploTarget) {
            explso.palo = (ALO *)ploTarget;
            explso.grfexpl |= 1;
        }
    }
    if (!(explso.grfexpl & 1)) {
        explso.grfexpl |= 1;
        explso.palo = (ALO *)pexpl;
    }
    if (oidExtra != -1) {
        LO *ploExtra = PloFindSwObject_thunk(psw, 4, oidExtra, ploContext);
        if (ploExtra) {
            explso.field_0x30 = (sptr)ploExtra;
            explso.grfexpl |= 0x20;
        }
    }
    if (g != 1.0f) {
        explso.grfexpl |= 0x18;
        explso.g = g;
    }
    pexpl->ExplodeExplso(&explso);
}
