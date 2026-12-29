#include "sw.h"
#include "cref.h"
extern SW g_sw;
extern "C" CRef *ConstructScriptValueObject(CRef *, BASIC *);

// Script built-in: the current job.
extern "C" CRef *GetScriptCurrentJob(CRef *result)
{
    ConstructScriptValueObject(result, (BASIC *)g_sw.pjobCurrent);
    return result;
}
