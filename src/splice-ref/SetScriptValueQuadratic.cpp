// SPDX-License-Identifier: GPL-3.0-or-later
#include "crefboxes.h"

extern SLOTHEAP g_slotheapClqBox;

// Makes the value a copy of a quadratic, in a counted box, and drops what it held.
extern "C" CRef *SetScriptValueQuadratic(CRef *self, CLQ *quadratic)
{
    self->Decref();
    self->m_tagk = TAGK_Clq;
    CLQBOX *box = (CLQBOX *)PvAllocSlotheapImpl(&g_slotheapClqBox);
    box->cref = 0;
    self->m_tag.m_pclq = &box->clq;
    box->cref++;
    *self->m_tag.m_pclq = *quadratic;
    return self;
}
