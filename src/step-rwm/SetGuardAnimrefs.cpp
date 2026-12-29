#include "guard.h"
#include "stepguard.h"
extern "C" void ResetAnimref(struct ANIMREF *ref, struct STEPGUARD *pguard);
extern "C" void SetGuardAnimrefs(STEPGUARD *pguard, unsigned grfAref, int oid, int grf, ANIMREF *aaref)
{
    unsigned mask = 1;
    for (int iaref = 0; iaref < 26; iaref++) {
        unsigned bit = grfAref & mask;
        mask <<= 1;
        if (bit != 0) {
            ResetAnimref(&aaref[iaref], pguard);
            aaref[iaref].oid = oid;
            aaref[iaref].grf = grf;
        }
    }
}
