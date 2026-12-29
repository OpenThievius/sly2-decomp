#include "types.h"
#include "sly2.h"
#include "recon.h"
#include "cm.h"
#include "vu0inline.h"
#include "ps2inline.h"

struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void FadeAloIn(SO *palo, float dt);
extern "C" void FadeAloOut(LO *, float);

void UpdateReconLinkFades(BINOCRECON *pbinocrecon)
{
    for (int itarget = 0; itarget < pbinocrecon->ctarget; itarget++) {
        RECON *precon = pbinocrecon->aptarget[itarget];
        if (precon->plink != 0) {
            QW pos = PosLoWorld(precon);
            QW posCamera = g_cm.mat.row[3];
            float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(pos, posCamera))));
            if (precon->range < distance && ((precon->plink->grfo >> 60) & 1) == 0)
                FadeAloIn((SO *)precon->plink, 0.25f);
            else if (distance <= precon->range && ((precon->plink->grfo >> 60) & 1) == 1)
                FadeAloOut(precon->plink, 0.25f);
        }
    }
}
