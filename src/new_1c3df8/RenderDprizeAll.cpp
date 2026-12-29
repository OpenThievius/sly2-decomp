// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"

struct SO;
extern "C" void RenderSoSelf(SO *pso);
struct LO;
struct MATRIX4;
extern "C" void ApplyLoWorldMatrix(LO *lo, MATRIX4 *world, float uAlpha, float uAlphaOther);
extern "C" void LoadMatrixFromPosRotScale(MATRIX4 *, QW, MATRIX3 *, float *);
struct ASEGCHN;
struct ASEG;
struct SO;
extern "C" ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" MATRIX4 *PmatLoWorld(LO *plo);
// Draws the prize, scaled by its animation's scale channel when it has one; a hidden prize is not drawn
extern "C" void RenderDprizeAll(DPRIZE *pdprize)
{
    float scale[4];
    MATRIX4 matCopy;
    MATRIX4 matBuilt;
    if (pdprize->dprizes != DPRIZES_HIDDEN) {
        SMA *psma = pdprize->psma;
        ASEGA *pasega;
        if (psma != 0 && (pasega = psma->pasega) != 0) {
            ASEGCHN *pchn = PchnFindAseg(pasega->paseg, pdprize, 0xC, 1);
            if (pchn != 0) {
                pchn->panim->GetValues(pasega->tLocal, pasega->svtLocal, scale, 0);
                MATRIX4 *pmat = &matBuilt;
                QW pos = PosLoWorld(pdprize);
                LoadMatrixFromPosRotScale(pmat, pos, (MATRIX3 *)PmatLoWorld(pdprize), scale);
                matCopy = matBuilt;
                ApplyLoWorldMatrix(pdprize, &matCopy, pdprize->uFade, pdprize->uFade);
            } else {
                RenderSoSelf(pdprize);
            }
        } else {
            RenderSoSelf(pdprize);
        }
    }
}
