// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cm.h"
#include "jt.h"
#include "recon.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
QW PosLoWorld(LO *);
int FReconTargetPickable(RECON *);
int FInsideCmFrustrum(CM *, QW, QW);
int FInsideCmMrd(CM *, QW, float *, float);
void ProbeReconTargetVisibility(BINOCRECON *, RECON *);
void bevy_ui_binoc_recon_202768(BINOCRECON *, int);
}

/* Makes the nearest target that the camera sees, and that nothing hides, the one being looked at */
extern "C" void PickReconTarget(BINOCRECON *pbinoc)
{
    RECON *preconBest = 0;
    ((JT *)*pbinoc->pplo)->Slot97((float *)&pbinoc->posEye);
    ((VECTOR *)&pbinoc->posEye)->z += 20.0f;
    float sBest = 3.4028235e38f;
    int itarget = 0;
    if (itarget < pbinoc->ctarget) {
        RECON **pprecon = pbinoc->aptarget;
        do {
            RECON *precon = *pprecon;
            if (FReconTargetPickable(precon)) {
                QW posTarget = PosLoWorld(precon);
                if (FInsideCmFrustrum(&B_002DDF40, VectorSub(posTarget, B_002DDF40.mat.row[3]), VectorHolderLoadWord((u32 *)&precon->radius).m_q)) {
                    float t;
                    if (FInsideCmMrd(&B_002DDF40, PosLoWorld(precon), &t, precon->LO::radius)) {
                        float s = LaneXMoved(SqrtX(SquaredLengthXy(VectorSub(posTarget, B_002DDF40.mat.row[3]))));
                        if (s < sBest) {
                            ProbeReconTargetVisibility(pbinoc, precon);
                            if (precon->vis != 2) {
                                preconBest = precon;
                                sBest = s;
                            }
                        }
                    }
                }
            }
            itarget++;
            pprecon++;
        } while (itarget < pbinoc->ctarget);
    }
    if (preconBest != pbinoc->precon) {
        pbinoc->precon = preconBest;
        bevy_ui_binoc_recon_202768(pbinoc, 2);
    }
}
