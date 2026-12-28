// SPDX-License-Identifier: GPL-3.0-or-later
#include "crefboxes.h"

extern SLOTHEAP g_slotheapVectorBox;

// Makes the value a copy of a vector, in a counted box, and drops what it held.
extern "C" CRef *SetScriptValueVector(CRef *self, VECTOR *vector)
{
    self->Decref();
    self->m_tagk = TAGK_Vector;
    VECTORBOX *box = (VECTORBOX *)PvAllocSlotheapImpl(&g_slotheapVectorBox);
    box->cref = 0;
    self->m_tag.m_pvector = &box->vector;
    box->cref++;
    *self->m_tag.m_pvector = *vector;
    return self;
}
