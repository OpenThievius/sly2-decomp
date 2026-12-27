/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cref.h"
#include "cm.h"

extern "C" CRef *SetScriptValueObject(CRef *, BASIC *);
extern "C" CRef RefOpFindCameraObject()
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    SetScriptValueObject(&ref, (BASIC *)&B_002DDF40);
    return ref;
}
