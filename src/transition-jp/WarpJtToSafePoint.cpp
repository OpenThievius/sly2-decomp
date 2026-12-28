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

extern CM B_002DDF40;
extern SW B_003DD490;
extern f32 D_FLT_002BF940;

struct JMP;
extern "C" {
void FindBestSafePoint(void *, void *);
struct PO;
PO *PpoSwFocusBase(SW *psw);
QW func_0019F3F8(void *, void *, float);
float DtSolveJumpLaunch(QW, QW, float, float, float, float);
void SetResetFlag__FP2CM(void *);
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void JtbsChooseJtLanding(void *, void *);
struct LO;
void func_00148300(SW *psw, LO *plo);
}

extern "C" void WarpJtToSafePoint(JT *pjt, SAFEPT *ppoint)
{
    SAFEPT point;
    QW launch;
    if (ppoint == 0) {
        FindBestSafePoint(pjt->PvPart9E0(), &point);
        ppoint = &point;
        if (pjt == PpoSwFocusBase(&B_003DD490)) {
            launch = func_0019F3F8(pjt, &point, 0.0f);
            QW toLaunch = VectorSub(launch, pjt->pxfLinear->matWorld.row[3]);
            float dtLaunch = DtSolveJumpLaunch(toLaunch, pjt->pphys->dvGravity, 1000.0f, -1000.0f, 1.0f, -1.0f);
            if (dtLaunch > D_FLT_002BF940) {
                QW offset = VectorSub(launch, pjt->posLocal);
                s32 saved9E4 = pjt->field_0x9E4;
                pjt->TranslateToPos(offset);
                pjt->field_0x9E4 = saved9E4;
                SetStepRadTargetDir(pjt, B_002DDF40.mat.row[0]);
                pjt->Slot30(&pjt->matHeading);
                SetResetFlag__FP2CM(&B_002DDF40);
                SetJmpState((JMP *)pjt->PvJmp(), 0xB, 0, 0);
                if (point.pmember != 0 &&
                    (FIsBasicDerivedFrom(point.plo, 0x13) || FIsBasicDerivedFrom(point.plo, 0xB) ||
                     FIsBasicDerivedFrom(point.plo, 0xD) || FIsBasicDerivedFrom(point.plo, 0x27) ||
                     FIsBasicDerivedFrom(point.plo, 0xC) || FIsBasicDerivedFrom(point.plo, 0x22) ||
                     FIsBasicDerivedFrom(point.plo, 0x26))) {
                    func_00148300(&B_003DD490, point.plo);
                    JtbsChooseJtLanding(pjt->PvJmp(), point.plo);
                }
                StartFade(B_003DD490.pfade);
                return;
            }
        }
    }
    pjt->field_0x490 = *(QW *)ppoint;
    pjt->field_0x4A0 = ppoint->pos;
    SetJmpState((JMP *)pjt->PvJmp(), 0xA, 0, 0);
}
