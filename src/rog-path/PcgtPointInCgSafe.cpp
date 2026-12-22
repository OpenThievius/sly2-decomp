// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "cg.h"

extern "C" float D_002C0C00; /* the tolerance: a point this near to a line is tried on both sides */

/* the face of the graph that holds the point in the xy plane, or 0 */
extern "C" CGF *PcgtPointInCgSafe(CG *pcg, CGE *pcge, QW pos, int grf)
{
    CGE *pnode = pcge;
    CGE *anode = pcg->acge;
    CGE *pnodeMax = anode + pcg->ccge;
    QW posPlane = VectorFromFloats3(LaneX(pos), LaneYInGeneralRegister(pos), -1.0f);
    VECTOR vecPlane;
    *(QW *)&vecPlane = posPlane; /* retail stores it and never reads it back */
    int grfLeaf = 0x4000;
    if (grf & 1)
        grfLeaf = 0x8000;
    while (pnode != pnodeMax) {
        float dist = LaneX(DotProduct(*(QW *)pnode, posPlane));
        int ichild;
        if (dist < -D_002C0C00) {
            ichild = pnode->icgeBack;
        } else if (D_002C0C00 < dist) {
            ichild = pnode->icgeFront;
        } else {
            ichild = pnode->icgeFront;
            if (ichild & 0x8000) {
                if (ichild & grfLeaf) {
                    ichild &= 0x3FFF;
                    return pcg->acgf + ichild;
                }
            } else {
                CGE *pnodeFront = anode + ichild;
                if (pnodeFront != pnodeMax) {
                    CGF *pcgt = PcgtPointInCgSafe(pcg, pnodeFront, pos, grf);
                    if (pcgt != 0)
                        return pcgt;
                }
            }
            ichild = pnode->icgeBack;
        }
        if (ichild & 0x8000) {
            if (ichild & grfLeaf) {
                ichild &= 0x3FFF;
                return pcg->acgf + ichild;
            }
            break;
        }
        pnode = anode + ichild;
    }
    return 0;
}
