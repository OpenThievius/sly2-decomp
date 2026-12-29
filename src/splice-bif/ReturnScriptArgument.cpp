#include "cref.h"
extern "C" CRef *CopyScriptValue(CRef *, CRef *);

// Script built-in: its arguments as a list. The caller already gathered them into one, so it is returned as it is.
extern "C" CRef *ReturnScriptArgument(CRef *result, int count, CRef *arguments)
{
    CopyScriptValue(result, arguments);
    return result;
}
