#include "cref.h"
struct CFrame;

// Script built-in: takes a value to print and does nothing with it. No value.
extern "C" CRef *IgnoreScriptArgument(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    result->SetTag(TAGK_Void);
    return result;
}
