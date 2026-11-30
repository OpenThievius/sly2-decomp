#include "sly2.h"
#include "so.h"
#include "xf.h"
/* Points *ref, an XF of src's transforms (or of its parent's), at the XF of the same index in so's (or so's parent's), and
   re-points that XF's ptMin and ptMax at its own tMin and tMax when they pointed at the source's. */
extern "C" void func_001F4CA0(SO *so, SO *src, XF **ref)
{
    XF *old = *ref;
    if (old == 0) return;
    XF *nw = 0;
    int idx = (int)(old - src->axf);
    if (idx >= 0 && idx < so->cxf) {
        nw = so->axf + idx;
    } else {
        SO *srcparent = src->psoParent;
        idx = (int)(old - srcparent->axf);
        if (idx >= 0 && idx < srcparent->cxf)
            nw = so->psoParent->axf + idx;
    }
    if (nw->ptMin == &old->tMin)
        nw->ptMin = &nw->tMin;
    if (nw->ptMax == &old->tMax)
        nw->ptMin = &nw->tMax;
    *ref = nw;
}
