#include "so.h"
extern "C" int FIgnoreSoIntersection(SO *a, SO *b)
{
    if (((a->grfso & 0x4000000) != 0 || a->FIsLocked() != 0) && b->FIsLocked() != 0)
        return 1;
    return 0;
}
