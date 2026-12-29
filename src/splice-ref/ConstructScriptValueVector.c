/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "crefboxes.h"

extern struct SLOTHEAP g_slotheapVectorBox;

// Makes a new value that holds a copy of a vector, in a counted box.
CRef *ConstructScriptValueVector(CRef *self, struct VECTOR *vector) {
    struct VECTORBOX *box;

    self->m_tagk = TAGK_Vector;
    box = PvAllocSlotheapImpl(&g_slotheapVectorBox);
    box->cref = 0;
    self->m_tag.m_pvector = &box->vector;
    box->cref += 1;
    *self->m_tag.m_pvector = *vector;
    return self;
}
