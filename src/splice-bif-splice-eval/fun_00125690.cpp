#include "cref.h"
extern char g_hudlabel[];
extern "C" CRef *SetScriptValueObject(CRef *, BASIC *);
extern "C" CRef func_00125690()
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    SetScriptValueObject(&ref, (BASIC *)g_hudlabel);
    return ref;
}
