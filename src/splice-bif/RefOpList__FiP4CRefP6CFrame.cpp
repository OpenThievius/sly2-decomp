#include "cref.h"
extern "C" CRef *CRef_CopyConstruct(CRef *, CRef *);

// Script built-in: its arguments as a list. The caller already gathered them into one, so it is returned as it is.
CRef *RefOpList__FiP4CRefP6CFrame(CRef *result, int count, CRef *arguments)
{
    CRef_CopyConstruct(result, arguments);
    return result;
}
