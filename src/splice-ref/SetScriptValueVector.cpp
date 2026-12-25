// SPDX-License-Identifier: GPL-3.0-or-later
#include "crefboxes.h"

extern SLOTHEAP B_00452188;

// Makes the value a copy of a vector, in a counted box, and drops what it held.
extern "C" CRef *SetScriptValueVector(CRef *self, VECTOR *vector)
{
    self->Decref();
    self->m_tagk = TAGK_Vector;
    VECTORBOX *box = (VECTORBOX *)PvAllocSlotheapImpl(&B_00452188);
    box->cref = 0;
    self->m_tag.m_pvector = &box->vector;
    box->cref = box->cref + 1;
    *self->m_tag.m_pvector = *vector;
    return self;
}
