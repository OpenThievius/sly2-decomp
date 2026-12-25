// SPDX-License-Identifier: GPL-3.0-or-later
#include "crefboxes.h"

extern SLOTHEAP B_00452188;

// SetScriptValueVector for a vector passed by value.
extern "C" CRef *SetScriptValueVectorByValue(CRef *self, QW vector)
{
    self->Decref();
    self->m_tagk = TAGK_Vector;
    VECTORBOX *box = (VECTORBOX *)PvAllocSlotheapImpl(&B_00452188);
    box->cref = 0;
    self->m_tag.m_pvector = &box->vector;
    box->cref = box->cref + 1;
    *(QW *)self->m_tag.m_pvector = vector;
    return self;
}
