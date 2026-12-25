// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "cref.h"

// Makes a new value that holds a game object, telling the object (OnAdd).
extern "C" CRef *ConstructScriptValueObject(CRef *self, BASIC *object)
{
    if (object != 0) {
        object->OnAdd();
    }
    self->m_tag.m_pbasic = object;
    self->m_tagk = TAGK_Basic;
    return self;
}
