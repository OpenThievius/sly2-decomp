#include "sly2.h"
#include "cref.h"

// Script built-in: does nothing. No value.
CRef *IgnoreScriptArguments(CRef *result)
{
    result->SetTag(TAGK_Void);
    return result;
}
