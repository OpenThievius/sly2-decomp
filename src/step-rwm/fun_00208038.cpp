#include "stepguard.h"

extern "C" void func_00207EB8(char *, int, int, int, char *);

extern "C" void func_00208038(char *guard, int grfAref, int oid, int grf) {
    func_00207EB8(guard, grfAref, oid, grf, (char *)((STEPGUARD *)guard)->aarefB);
}
