#include "types.h"
extern "C" s64 GrfsgsFromSgs(int);
int FIsSgsInGrfsgs(s64 grfsgs, int sgs)
{
    return (grfsgs & GrfsgsFromSgs(sgs)) != 0;
}
