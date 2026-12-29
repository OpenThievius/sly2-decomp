#include "types.h"
extern "C" u64 GrfsgsFromSgs(int sgs);
extern "C" int FIsSgsInGrfsgs(s64 grfsgs, int sgs)
{
    return (grfsgs & GrfsgsFromSgs(sgs)) != 0;
}
