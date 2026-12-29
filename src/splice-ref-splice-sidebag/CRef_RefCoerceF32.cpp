// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"

// The value as a float value: a float as it is, an integer converted.
extern "C" CRef CRef_RefCoerceF32(CRef *source)
{
    if (source->m_tagk == TAGK_F32)
        return *source;
    return CRef((f32)source->m_tag.m_n);
}
