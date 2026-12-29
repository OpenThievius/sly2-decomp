#include "stepguard.h"
extern "C" void SetAnimrefArrayOidAndBind(STEPGUARD *guard, unsigned grfAref, int oid, int grf, ANIMREF *aaref);
extern "C" void UseGuardAnimSetBImmediate(int guard, int grfAref, int oid, int grf)
{
    SetAnimrefArrayOidAndBind((STEPGUARD *)guard, grfAref, oid, grf, ((STEPGUARD *)guard)->aarefB);
}
