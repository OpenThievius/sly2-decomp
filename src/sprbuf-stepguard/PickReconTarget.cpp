// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cm.h"
#include "jt.h"
#include "recon.h"
#include "binoc.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
int FReconTargetPickable(RECON *);
int FInsideCmFrustrum(CM *, QW, QW);
void ProbeReconTargetVisibility(BINOCRECON *, RECON *);
}

/* Makes the nearest target that the camera sees, and that nothing hides, the one being looked at */
extern "C" void PickReconTarget(BINOCRECON *pbinocrecon)
{
    RECON *preconBest = 0;
    pbinocrecon->pbinoc->pjt->Slot97((float *)&pbinocrecon->posEye);
    ((VECTOR *)&pbinocrecon->posEye)->z += 20.0f;
    float sBest = 3.4028235e38f;
    int itarget = 0;
    if (itarget < pbinocrecon->ctarget) {
        RECON **pprecon = pbinocrecon->aptarget;
        do {
            RECON *precon = *pprecon;
            if (FReconTargetPickable(precon)) {
                QW posTarget = PosLoWorld(precon);
                if (FInsideCmFrustrum(&B_002DDF40, VectorSub(posTarget, B_002DDF40.mat.row[3]), VectorHolderLoadWord((u32 *)&precon->radius).m_q)) {
                    float t;
                    if (FInsideCmMrd(&B_002DDF40, PosLoWorld(precon), &t, precon->LO::radius)) {
                        float s = LaneXMoved(SqrtX(SquaredLengthXy(VectorSub(posTarget, B_002DDF40.mat.row[3]))));
                        if (s < sBest) {
                            ProbeReconTargetVisibility(pbinocrecon, precon);
                            if (precon->vis != RECONVIS_Hidden) {
                                preconBest = precon;
                                sBest = s;
                            }
                        }
                    }
                }
            }
            itarget++;
            pprecon++;
        } while (itarget < pbinocrecon->ctarget);
    }
    if (preconBest != pbinocrecon->precon) {
        pbinocrecon->precon = preconBest;
        bevy_ui_binoc_recon_202768(pbinocrecon, 2);
    }
}
