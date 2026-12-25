#include "sly2.h"
extern "C" int ReadBufferedStreamBytes(void *, int, void *);
extern "C" void func_002566B0(void *pvec, void *pelem, void *pbis)
{
    ReadBufferedStreamBytes(pbis, 4, pelem);
}
