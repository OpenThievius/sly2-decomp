// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "cg.h"

extern "C" float g_sPcgtEpsilon; /* the tolerance: a point this near to a line is tried on both sides */

/* the face of the graph that holds the point in the xy plane, or 0 */
extern "C" CGF *PcgtPointInCgSafe(CG *pcg, CGE *pcge, QW pos, int grf)
{
    CGE *pcgeNode = pcge;
    CGE *acge = pcg->acge;
    CGE *pcgeMax = acge + pcg->ccge;
    QW probe = VectorFromFloats3(LaneX(pos), LaneYInGeneralRegister(pos), -1.0f);
    VECTOR vecProbe;
    *(QW *)&vecProbe = probe; /* stored and not read */
    int grfLeaf = CGE_LEAF_INSIDE;
    if (grf & CG_ALL_LEAVES)
        grfLeaf = CGE_LEAF;
    while (pcgeNode != pcgeMax) {
        float dist = LaneX(DotProduct(*(QW *)pcgeNode, probe));
        int icge;
        if (dist < -g_sPcgtEpsilon) {
            icge = pcgeNode->aicge[0];
        } else if (g_sPcgtEpsilon < dist) {
            icge = pcgeNode->aicge[1];
        } else {
            icge = pcgeNode->aicge[1];
            if (icge & CGE_LEAF) {
                if (icge & grfLeaf) {
                    icge &= CGE_LEAF_FACE;
                    return pcg->acgf + icge;
                }
            } else {
                CGE *pcgeFront = acge + icge;
                if (pcgeFront != pcgeMax) {
                    CGF *pcgt = PcgtPointInCgSafe(pcg, pcgeFront, pos, grf);
                    if (pcgt != 0)
                        return pcgt;
                }
            }
            icge = pcgeNode->aicge[0];
        }
        if (icge & CGE_LEAF) {
            if (icge & grfLeaf) {
                icge &= CGE_LEAF_FACE;
                return pcg->acgf + icge;
            }
            break;
        }
        pcgeNode = acge + icge;
    }
    return 0;
}
