/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "crefboxes.h"

extern struct SLOTHEAP g_slotheapClqBox;

// Makes a new value that holds a copy of a quadratic, in a counted box.
CRef *ConstructScriptValueQuadratic(CRef *self, struct CLQ *quadratic) {
    struct CLQBOX *box;

    self->m_tagk = TAGK_Clq;
    box = PvAllocSlotheapImpl(&g_slotheapClqBox);
    box->cref = 0;
    self->m_tag.m_pclq = &box->clq;
    box->cref += 1;
    *self->m_tag.m_pclq = *quadratic;
    return self;
}
