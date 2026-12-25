// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"

// Makes the value a float and drops what it held.
CRef &CRef::SetF32(f32 value)
{
    Decref();
    m_tag.m_g = value;
    m_tagk = TAGK_F32;
    return *this;
}
