#include "cref.h"
extern char B_003DA0C0[];
extern "C" CRef *SetScriptValueObject(CRef *, BASIC *);
extern "C" CRef func_00125690()
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    SetScriptValueObject(&ref, (BASIC *)B_003DA0C0);
    return ref;
}
