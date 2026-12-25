// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
extern "C" void CRef_AddRef(CRef *);

// CRef's copy constructor: the same tag and payload, the payload's reference counted.
extern "C" CRef *CRef_CopyConstruct(CRef *self, CRef *source)
{
    self->m_tagk = source->m_tagk;
    self->m_tag = source->m_tag;
    CRef_AddRef(self);
    return self;
}
