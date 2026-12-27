#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "pzo_hide.h"
/* the live rider of any group nearest to pos (squared xyz distance), 0 when there is none */
extern "C" SWARMRIDER *Swarm_PriderNearest(SWARM *pswarm, QW pos)
{
    float best = 3.402823466e+38f;
    SWARMRIDER *nearest = 0;
    int cgroup = pswarm->cgroup;
    for (int igroup = 0; igroup < cgroup; igroup++) {
        SWARMGROUP *pgroup = &pswarm->agroup[igroup];
        SWARMRIDER *prider = (SWARMRIDER *)pgroup->dl.head;
        if (prider != 0) {
            QW target = VectorFromQuad(pos);
            for (; prider != 0; prider = (SWARMRIDER *)prider->dle.next) {
                float distance = LaneXInGeneralRegister(SquaredLength(VectorSub(prider->pos, target)));
                if (distance < best) {
                    best = distance;
                    nearest = prider;
                }
            }
        }
    }
    return nearest;
}
