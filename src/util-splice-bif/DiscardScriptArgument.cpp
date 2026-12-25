#include "sly2.h"
#include "cref.h"

// Script built-in: does nothing. No value.
CRef *DiscardScriptArgument(CRef *result)
{
    CRef unused;
    unused.m_tagk = TAGK_Nil;
    result->SetTag(TAGK_Void);
    return result;
}
