/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CRefs that start with a tag of their own: the built-ins make their results with them, where cref.h's CRef() leaves the tag unset.
   C++ only. */
#ifndef SLY2_CREFHELPERS_H
#define SLY2_CREFHELPERS_H
#include "cref.h"
/* a value that starts as nil */
struct NilRef : CRef {
    NilRef() { m_tagk = TAGK_Nil; }
};
/* a value that starts through CRef::SetTag */
struct TaggedRef : CRef {
    TaggedRef(TAGK tag) { SetTag(tag); }
};
/* makes *pref a bool of value f */
static inline CRef *SetBoolRef(CRef *pref, int f)
{
    pref->m_tagk = TAGK_Bool;
    pref->m_tag.m_n = f;
    return pref;
}
#endif
