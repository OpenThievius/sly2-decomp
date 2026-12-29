#include "sly2.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void AttachPt_GetAimPos(void *pattach, void *unused, QW *ppos)
{
    if (ppos != 0)
        *ppos = PosLoWorld((LO *)pattach);
}
