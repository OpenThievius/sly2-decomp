// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "cref.h"

// Makes the value a game object, telling the object (OnAdd), and drops what it held.
CRef &CRef::SetBasic(BASIC *object)
{
    if (object != 0) {
        object->OnAdd();
    }
    Decref();
    m_tag.m_pbasic = object;
    m_tagk = TAGK_Basic;
    return *this;
}
