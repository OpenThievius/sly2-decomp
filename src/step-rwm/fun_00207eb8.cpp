#include "guard.h"
extern "C" void ResetAnimref(void *, void *);
extern "C" void func_00207EB8(void *pguard, unsigned grfAref, int oid, int grf, ANIMREF *aaref)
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
