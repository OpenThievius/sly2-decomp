#include "sly2.h"
#include "guard.h"
struct STEPGUARD;
extern "C" void ResetAnimref(struct ANIMREF *ref, struct STEPGUARD *pguard);
extern "C" void BindAnimref(ANIMREF *, STEPGUARD *);
extern "C" void SetAnimrefArrayOidAndBind(STEPGUARD *guard, unsigned grfAref, int oid, int grf, ANIMREF *aaref)
{
    unsigned mask = 1;
    for (int iaref = 0; iaref < 26; iaref++) {
        if (grfAref & mask) {
            ResetAnimref(&aaref[iaref], guard);
            aaref[iaref].oid = oid;
            aaref[iaref].grf = grf;
            BindAnimref(&aaref[iaref], guard);
        }
        mask <<= 1;
    }
}
