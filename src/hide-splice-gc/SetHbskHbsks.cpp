#include "types.h"
#include "matrix3q.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "so.h"
#include "xf.h"
#include "hbsk.h"
#include "rows3.h"
#include "jt.h"

extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
struct LO;
void AttachLo(LO *plo, LO *ploParent, int grf);
struct ALO;
void SetSoCnstrForce(SO *pso, int cnstr);
void SetSoCnstrTorque(SO *pso, int cnstr);
void func_001F68A8(SO *pso, int value);
struct SW;
void UpdateSwActiveRoots(SW *psw);
struct LO;
MATRIX4 *PmatLoWorld(LO *plo);
void TiltMatUpright__FP7MATRIX3N20(void *, void *, ROWS3 *);
MATRIX3 *ConvertXfMat(MATRIX3 *pmatConverted, XF *pxfFrom, XF *pxfTo, const MATRIX3Q *pmat);
QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
QW ConvertXfPos(XF *pxfFrom, XF *pxfTo, QW pos);
extern char g_sw;
extern QW g_2a2dd0;
extern QW g_2be8f0;
}

extern "C" void SetHbskHbsks(HBSK *phbsk, int hbsks)
{
    ROWS3 mat;
    int hbsksOld = phbsk->hbsks;
    if (hbsksOld != hbsks) {
        if (hbsksOld == 2) {
            if (phbsk->fLocked != 0) {
                AttachLo(phbsk, 0, 0xF);
                SetXfKind((SO *)phbsk, phbsk->pxfLinear, 1);
                phbsk->pxfLinear->sub = 0;
                SetXfKind((SO *)phbsk, phbsk->pxfAngular, 1);
                phbsk->pxfAngular->sub = 0;
                phbsk->Slot35(g_2a2dd0);
                SetSoCnstrForce(phbsk, 0);
                SetSoCnstrTorque(phbsk, 0);
                func_001F68A8(phbsk, 0);
            }
            phbsk->HandleSpliceEvent(6, 0, 0, 0, 0);
            UpdateSwActiveRoots((SW *)&g_sw);
            phbsk->pjt = 0;
        }
        if (hbsks == 2) {
            if (phbsk->fLocked != 0) {
                SetSoCnstrForce(phbsk, 1);
                SetSoCnstrTorque(phbsk, 1);
                JT *pjt = phbsk->pjt;
                XF *pxf = pjt->pxfHbsk;
                if (pxf == 0)
                    pxf = pjt->pxfRoot;
                phbsk->SetParent(pjt, pxf, 3);
                TiltMatUpright__FP7MATRIX3N20(PmatLoWorld(phbsk), 0, &mat);
                ROWS3 converted;
                ConvertXfMat((MATRIX3 *)&converted, 0, phbsk->pxfAngular->pxfParent, (const MATRIX3Q *)&mat);
                mat = converted;
                QW euler = DecomposeRotateMatrixEuler((MATRIX3 *)&mat);
                SetXfKind((SO *)phbsk, phbsk->pxfAngular, 7);
                VECTOR *peuler = (VECTOR *)&phbsk->pxfAngular->posGoal;
                peuler->x = 0.0f;
                peuler->z = LaneZInGeneralRegister(euler);
                peuler->y = 0.0f;
                phbsk->pxfAngular->sub = hbsks;
                QW position = ConvertXfPos(0, phbsk->pxfLinear->pxfParent, VectorAdd(pxf->matWorld.row[3], g_2be8f0));
                SetXfKind((SO *)phbsk, phbsk->pxfLinear, 7);
                phbsk->pxfLinear->posGoal = position;
                phbsk->pxfLinear->sub = hbsks;
                func_001F68A8(phbsk, 1);
            }
            phbsk->HandleSpliceEvent(5, 0, 0, 0, 0);
            phbsk->hbsks = hbsks;
        } else {
            phbsk->hbsks = hbsks;
        }
        phbsk->uFade = g_2dded0.t;
    }
}
