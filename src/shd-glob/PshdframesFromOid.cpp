#include "dl.h"
#include "sw.h"
#include "sly2.h"
#include "shdframes.h"
extern SW B_003DD490;
extern "C" {
SHDFRAMES *PshdframesFromOid(int oid)
{
    CListWalk walk(&B_003DD490.slShdframes);
    if (oid == -1) return 0;
    SHDFRAMES *cursor = ((SHDFRAMES *)B_003DD490.slShdframes.pvFirst);
    while (cursor) {
        if (cursor->oid == oid) return cursor;
        cursor = cursor->next;
    }
    return 0;
}
}
