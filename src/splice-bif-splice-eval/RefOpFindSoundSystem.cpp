/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cref.h"
extern char g_sndsystem[];
extern "C" CRef *SetScriptValueObject(CRef *, BASIC *);
extern "C" CRef RefOpFindSoundSystem()
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    SetScriptValueObject(&ref, (BASIC *)g_sndsystem);
    return ref;
}
