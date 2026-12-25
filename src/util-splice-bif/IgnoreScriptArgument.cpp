#include "cref.h"
struct CFrame;
extern "C" CRef *SetTag__4CRef4TAGK(CRef *, int);

// Script built-in: takes a value to print and does nothing with it. No value.
extern "C" CRef *IgnoreScriptArgument(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    SetTag__4CRef4TAGK(result, TAGK_Void);
    return result;
}
