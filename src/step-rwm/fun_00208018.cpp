#include "stepguard.h"

extern "C" void func_00207F50(STEPGUARD *guard, unsigned grfAref, int oid, int grf, ANIMREF *aaref);

extern "C" void func_00208018(char *guard, int grfAref, int oid, int grf) {
    func_00207F50((STEPGUARD *)guard, grfAref, oid, grf, ((STEPGUARD *)guard)->aarefC);
}
