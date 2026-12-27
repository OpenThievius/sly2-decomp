#include "alloc.h"
#include "bomb.h"
extern "C" {
void PostSoLoad(SO *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);

void CBomb_PostLoad(BOMB *bomb)
{
    ALLOCREQ req __attribute__((aligned(16)));

    PostSoLoad(bomb);
    if (bomb->fCustom != 0) {
        req.cb = 4 * sizeof(BOMBXP);
        req.cbAlign = 0x10;
        bomb->axp = (BOMBXP *)PvAllocSwImpl__Fi(&req);
    }
}
}
