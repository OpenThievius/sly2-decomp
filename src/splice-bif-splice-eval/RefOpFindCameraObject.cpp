/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cref.h"

struct BASIC;
extern "C" CRef *CopyScriptValue(CRef *, CRef *);
extern "C" void CRef_Destruct(CRef *);
extern "C" CRef *SetScriptValueObject(CRef *, BASIC *);
extern BASIC B_002DDF40;
extern "C" CRef *RefOpFindCameraObject(CRef *presult) {
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    SetScriptValueObject(&ref, &B_002DDF40);
    CopyScriptValue(presult, &ref);
    return presult;
}
