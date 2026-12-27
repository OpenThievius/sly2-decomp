#include "sly2.h"
#include "so.h"
#include "xf.h"
/* Points *ref, an XF of src's transforms (or of its parent's), at the XF of the same index in so's (or so's parent's), and
   re-points that XF's ptMin and ptMax at its own tMin and tMax when they pointed at the source's. */
extern "C" void func_001F4CA0(SO *so, SO *src, XF **ref)
{
    XF *pxfOld = *ref;
    if (pxfOld == 0) return;
    XF *pxfNew = 0;
    int index = (int)(pxfOld - src->axf);
    if (index >= 0 && index < so->cxf) {
        pxfNew = so->axf + index;
    } else {
        SO *srcparent = src->psoParent;
        index = (int)(pxfOld - srcparent->axf);
        if (index >= 0 && index < srcparent->cxf)
            pxfNew = so->psoParent->axf + index;
    }
    if (pxfNew->ptMin == &pxfOld->tMin)
        pxfNew->ptMin = &pxfNew->tMin;
    // Bug: sets ptMin to the copy's tMax instead of setting ptMax, so ptMax keeps pointing into the source.
    if (pxfNew->ptMax == &pxfOld->tMax)
        pxfNew->ptMin = &pxfNew->tMax;
    *ref = pxfNew;
}
