#include "jt.h"
#include "safept.h"
void *memset(void *, int, unsigned int);
extern "C" void WarpJtToSafePoint(JT *, SAFEPT *);
extern "C" void WarpJtToPoint(JT *pjt, QW pos)
{
    SAFEPT safe;
    memset(&safe, 0, sizeof(safe));
    safe.pos = pos;
    WarpJtToSafePoint(pjt, &safe);
}
