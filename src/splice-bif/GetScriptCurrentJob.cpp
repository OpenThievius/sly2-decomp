#include "sw.h"
#include "cref.h"
extern SW B_003DD490;
extern "C" CRef *ConstructScriptValueObject(CRef *, BASIC *);

// Script built-in: the current job.
extern "C" CRef *GetScriptCurrentJob(CRef *result)
{
    ConstructScriptValueObject(result, (BASIC *)B_003DD490.pjobCurrent);
    return result;
}
