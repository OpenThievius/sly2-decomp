#include "stepguard.h"

extern "C" void func_00207EB8(void *, int, int, int, char *);

extern "C" void func_00207FF8(char *guard, int grfAref, int oid, int grf) {
    func_00207EB8(guard, grfAref, oid, grf, (char *)((STEPGUARD *)guard)->aarefC);
}
