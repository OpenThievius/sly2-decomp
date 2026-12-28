#include "stepguard.h"
extern "C" void SetGuardAnimrefs(void *pguard, unsigned grfAref, int oid, int grf, ANIMREF *aaref);

extern "C" void UseGuardAnimrefsA(int guard, int grfAref, int oid, int grf)
{
    SetGuardAnimrefs((STEPGUARD *)guard, grfAref, oid, grf, ((STEPGUARD *)guard)->aarefA);
}
