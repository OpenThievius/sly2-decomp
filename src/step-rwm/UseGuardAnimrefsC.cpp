#include "stepguard.h"

extern "C" void SetGuardAnimrefs(STEPGUARD *pguard, unsigned grfAref, int oid, int grf, ANIMREF *aaref);

extern "C" void UseGuardAnimrefsC(char *guard, int grfAref, int oid, int grf) {
    SetGuardAnimrefs((STEPGUARD *)guard, grfAref, oid, grf, ((STEPGUARD *)guard)->aarefC);
}
