// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "xf.h"
#include "phys.h"
#include "sw.h"
#include "cm.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "safept.h"
#include "fade.h"
#include "new_204250_api.h"
struct SAFEPT;
struct SAFEPTLIST;
struct AIMTARGET;

extern CM g_cm;
extern SW g_sw;
extern f32 D_FLT_002BF940;

struct JMP;
extern "C" {
void FindBestSafePoint(SAFEPTLIST *list, SAFEPT *out);
struct PO;
PO *PpoSwFocusBase(SW *psw);
QW PosPredictAimTarget(JT *pjt, AIMTARGET *paim, float dt);
float DtSolveJumpLaunch(QW, QW, float, float, float, float);
void SetResetFlag__FP2CM(void *);
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void JtbsChooseJtLanding(JMP *pjmp, LO *ploForce);
struct LO;
void UpdateSwLoActive(SW *psw, LO *plo);
}

extern "C" void WarpJtToSafePoint(JT *pjt, SAFEPT *ppoint)
{
    SAFEPT point;
    QW launch;
    if (ppoint == 0) {
        FindBestSafePoint((SAFEPTLIST *)pjt->PvPart9E0(), &point);
        ppoint = &point;
        if (pjt == PpoSwFocusBase(&g_sw)) {
            launch = PosPredictAimTarget(pjt, (AIMTARGET *)&point, 0.0f);
            QW toLaunch = VectorSub(launch, pjt->pxfLinear->matWorld.row[3]);
            float dtLaunch = DtSolveJumpLaunch(toLaunch, pjt->pphys->dvGravity, 1000.0f, -1000.0f, 1.0f, -1.0f);
            if (dtLaunch > D_FLT_002BF940) {
                QW offset = VectorSub(launch, pjt->posLocal);
                s32 saved9E4 = pjt->field_0x9E4;
                pjt->TranslateToPos(offset);
                pjt->field_0x9E4 = saved9E4;
                SetStepRadTargetDir(pjt, g_cm.mat.row[0]);
                pjt->Slot30(&pjt->matHeading);
                SetResetFlag__FP2CM(&g_cm);
                SetJmpState((JMP *)pjt->PvJmp(), 0xB, 0, 0);
                if (point.pmember != 0 &&
                    (FIsBasicDerivedFrom(point.plo, 0x13) || FIsBasicDerivedFrom(point.plo, 0xB) ||
                     FIsBasicDerivedFrom(point.plo, 0xD) || FIsBasicDerivedFrom(point.plo, 0x27) ||
                     FIsBasicDerivedFrom(point.plo, 0xC) || FIsBasicDerivedFrom(point.plo, 0x22) ||
                     FIsBasicDerivedFrom(point.plo, 0x26))) {
                    UpdateSwLoActive(&g_sw, point.plo);
                    JtbsChooseJtLanding((JMP *)pjt->PvJmp(), point.plo);
                }
                StartFade(g_sw.pfade);
                return;
            }
        }
    }
    pjt->field_0x490 = *(QW *)ppoint;
    pjt->field_0x4A0 = ppoint->pos;
    SetJmpState((JMP *)pjt->PvJmp(), 0xA, 0, 0);
}
