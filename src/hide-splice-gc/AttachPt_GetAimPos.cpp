#include "sly2.h"
extern "C" QW PosLoWorld(void *);
extern "C" void AttachPt_GetAimPos(void *pattach, void *unused, QW *ppos)
{
    if (ppos != 0)
        *ppos = PosLoWorld(pattach);
}
