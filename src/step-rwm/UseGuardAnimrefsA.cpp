#include "stepguard.h"
extern "C" void SetGuardAnimrefs(STEPGUARD *pguard, unsigned grfAref, int oid, int grf, ANIMREF *aaref);

extern "C" void UseGuardAnimrefsA(STEPGUARD *guard, int grfAref, int oid, int grf)
{
    SetGuardAnimrefs(guard, grfAref, oid, grf, guard->aarefA);
}
