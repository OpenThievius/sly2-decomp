/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cref.h"

void CRef_AddRef(CRef *);
void CRef_Destruct(CRef *);

// CRef's assignment: counts the source's payload before dropping the old one, so assigning a value to itself is safe.
CRef *__as__4CRefRC4CRef(CRef *self, CRef *source) {
    CRef_AddRef(source);
    CRef_Destruct(self);
    self->m_tagk = source->m_tagk;
    self->m_tag = source->m_tag;
    return self;
}
