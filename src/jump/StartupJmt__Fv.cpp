#include "dl.h"
extern "C" void InitDl__FP2DLi(DL *, int);
/* The constructor-list entry of the garbage collector's screen list (g_gc, a CGc: its first member is the DL): the elements link through 0x14. */
extern "C" DL *StartupJmt__Fv(DL *pdl)
{
    InitDl__FP2DLi(pdl, 0x14);
    return pdl;
}
