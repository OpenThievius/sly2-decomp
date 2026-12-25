#include "sw.h"
#include "cref.h"
extern SW B_003DD490;
extern "C" CRef *CRef_ConstructBasic(CRef *, BASIC *);

// Script built-in: the current job.
extern "C" CRef *func_00123AD0(CRef *result)
{
    CRef_ConstructBasic(result, (BASIC *)B_003DD490.pjobCurrent);
    return result;
}
