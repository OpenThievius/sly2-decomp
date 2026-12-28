#include "stepguard.h"

extern "C" void func_00207EB8(void *pguard, unsigned grfAref, int oid, int grf, ANIMREF *aaref);

extern "C" void func_00207FF8(char *guard, int grfAref, int oid, int grf) {
    func_00207EB8(guard, grfAref, oid, grf, ((STEPGUARD *)guard)->aarefC);
}
