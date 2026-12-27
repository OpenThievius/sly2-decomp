/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cref.h"
extern char B_003DD040[];
extern "C" CRef *SetScriptValueObject(CRef *, BASIC *);
extern "C" CRef func_00124690()
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    SetScriptValueObject(&ref, (BASIC *)B_003DD040);
    return ref;
}
