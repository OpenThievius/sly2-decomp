#include "stepguard.h"

extern "C" void SetGuardAnimrefs(void *pguard, unsigned grfAref, int oid, int grf, ANIMREF *aaref);

extern "C" void UseGuardAnimrefsC(char *guard, int grfAref, int oid, int grf) {
    SetGuardAnimrefs(guard, grfAref, oid, grf, ((STEPGUARD *)guard)->aarefC);
}
