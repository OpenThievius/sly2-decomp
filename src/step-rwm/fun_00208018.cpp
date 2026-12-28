#include "stepguard.h"

extern "C" void func_00207F50(void *, int, int, int, char *);

extern "C" void func_00208018(char *guard, int grfAref, int oid, int grf) {
    func_00207F50(guard, grfAref, oid, grf, (char *)((STEPGUARD *)guard)->aarefC);
}
