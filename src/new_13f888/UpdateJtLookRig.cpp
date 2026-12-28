// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "stepguard.h"
#include "sw.h"
#include "xf.h"
#include "xfm.h"
#include "act.h"
#include "clock.h"
#include "lookat.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "vu0class.h"
#include "sdk_api.h"
#include "util_splice_bif_api.h"

extern "C" {
void SetJtLookTarget(JT *, int, LO *);
void GetJtFocusScore(JT *pjt, STEPGUARD *pguard, STEPGUARD **ppguardFocus, float *pscore, float *pdz);
int FCheckLm__FP2LMf(LM *, float);
void AddLookat(struct LOOKAT *plookat);
void RemoveLookat(struct LOOKAT *plookat);
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
float ClampAngleToRange(float *range, float angle);
MATRIX3Q LoadRotateMatrixPanTilt(float, float);
MATRIX3Q LoadRotateMatrixRad(QW, float);
MATRIX3 *ConvertXfMat(MATRIX3 *pmatConverted, XF *pxfFrom, XF *pxfTo, const MATRIX3Q *pmat);
MATRIX3Q InverseOf(const MATRIX3Q &mat) asm("InvertMatrix3"); /* returned by value, as ConvertXfMat.cpp declares it */
QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
void SetAct1Target(LOOKATGOAL *plookat, QW pos);
extern int g_2dd640;
extern SW g_sw;
#ifdef __mips__
extern LOOKSPOT *B_003E1474; /* the head of SW::field_0x3FE4 */
#else
#define B_003E1474 (*(LOOKSPOT **)&g_sw.field_0x3FE4.head)
#endif
extern const float g_2a4d68;
extern QW g_2a2da0;
}
/* the rotation `mat` rolled about its own forward axis first */
// steer-ok: retail keeps the pan-tilt matrix in its own slot and reads it by reference; in the body it scores 36, with a local 41
static inline MATRIX3Q RollFirst(const MATRIX3Q &mat, float radRoll)
{
    return TransformRows3(LoadRotateMatrixRad(g_2a2da0, radRoll), mat);
}
/* Aims the player's look rig: picks the object to look at, turns that into angles, and gives the look-at act the head's rotation */
extern "C" void UpdateJtLookRig(JT *pjt)
{
    MATRIX3Q look;
    MATRIX3Q relative;
    if (pjt->plookat == 0)
        return;
    int fHasRange = 0;
    if (pjt->lmPan.gMin < pjt->lmPan.gMax || pjt->lmTilt.gMin < pjt->lmTilt.gMax)
        fHasRange = 1;
    if (pjt->binocState != -1)
        fHasRange = 0;
    if (pjt->tGlance < g_2dded0.t) {
        if (pjt->fGlance || fHasRange) {
            pjt->fGlance = !pjt->fGlance;
            ScheduleJtGlance(pjt);
        }
    }
    if (pjt->fLookHold == 0) {
        if (g_2dd640) {
            SetJtLookTarget(pjt, -1, 0);
        } else {
            float scoreBest;
            LO *ploBest = pjt->field_0x10DC;
            int kindBest = pjt->focusKind;
            if (ploBest)
                GetJtFocusScore(pjt, (STEPGUARD *)ploBest, (STEPGUARD **)&pjt->ploLook, &scoreBest, 0);
            else
                scoreBest = g_2a4d68;
            for (LOOKSPOT *plookspot = B_003E1474; plookspot; plookspot = (LOOKSPOT *)plookspot->dle.next) {
                float score;
                float dz;
                if (plookspot->kind < kindBest)
                    continue;
                GetJtFocusScore(pjt, (STEPGUARD *)plookspot, (STEPGUARD **)&pjt->ploLook, &score, &dz);
                if (score > plookspot->scoreMax)
                    continue;
                if (!FCheckLm__FP2LMf(&plookspot->lmHeight, dz))
                    continue;
                if (plookspot->kind > kindBest || (plookspot->kind == kindBest && score < scoreBest)) {
                    ploBest = plookspot;
                    scoreBest = score;
                    kindBest = ((LOOKSPOT *)ploBest)->kind;
                }
            }
            if (g_sw.ctgt > 0 && kindBest < 3) {
                LO *ploTarget = g_sw.atgt[0].ploClone;
                if (ploTarget) {
                    float scoreTarget;
                    float dzTarget;
                    GetJtFocusScore(pjt, (STEPGUARD *)ploTarget, (STEPGUARD **)&pjt->ploLook, &scoreTarget, &dzTarget);
                    if (kindBest < 2 || (kindBest == 2 && scoreTarget < scoreBest)) {
                        ploBest = ploTarget;
                        kindBest = 2;
                        scoreBest = scoreTarget;
                    }
                }
            }
            SetJtLookTarget(pjt, kindBest, ploBest);
        }
    }
    float radPan;
    float radTilt;
    float radRoll;
    if (pjt->fLookFixed) {
        AddLookat(pjt->plookat);
        radPan = pjt->radPanFixed;
        radTilt = pjt->radTiltFixed;
        radRoll = pjt->radRollFixed;
    } else {
        if (!pjt->ploLook || !pjt->fGlance || !fHasRange) {
            RemoveLookat(pjt->plookat);
            return;
        }
        AddLookat(pjt->plookat);
        QW pos = ConvertAloPos(0, pjt, PosLoWorld(pjt->ploLook));
        GetVectorAngles(pos, &radPan, &radTilt);
        radPan = ClampAngleToRange((float *)&pjt->lmPan, radPan);
        radTilt = ClampAngleToRange((float *)&pjt->lmTilt, radTilt);
        float panMax = pjt->lmPan.gMax;
        float panMin = pjt->lmPan.gMin;
        float uPan;
        if (panMax == panMin)
            uPan = 0.5f;
        else
            uPan = (radPan - panMin) / (panMax - panMin);
        float uRoll = uPan * fabsf(uPan);
        radRoll = (1.0f - uRoll) * pjt->lmRoll.gMin + uRoll * pjt->lmRoll.gMax;
    }
    look = RollFirst(LoadRotateMatrixPanTilt(radPan, radTilt), radRoll);
    {
        MATRIX3Q inRoot;
        ConvertXfMat((MATRIX3 *)&inRoot, 0, pjt->pxfRoot, (const MATRIX3Q *)&pjt->plookat->pxf->matWorld);
        relative = inRoot;
    }
    relative = TransformRows3(InverseOf(pjt->matLookRest), relative);
    MATRIX3Q goal;
    if (((float *)&look)[0] + ((float *)&relative)[0] < 0.0f && ((float *)&look)[1] * ((float *)&relative)[1] < 0.0f)
        goal = pjt->matLookRest;
    else
        goal = TransformRows3(pjt->matLookRest, look);
    {
        MATRIX3Q inParent;
        ConvertXfMat((MATRIX3 *)&inParent, pjt->pxfRoot, pjt->plookat->pxf->pxfParent, &goal);
        goal = inParent;
    }
    SetAct1Target((LOOKATGOAL *)pjt->plookat, DecomposeRotateMatrixEuler((MATRIX3 *)&goal));
}
