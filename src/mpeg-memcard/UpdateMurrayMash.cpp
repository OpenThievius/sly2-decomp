#include "clock.h"
#include "murray.h"
extern "C" char B_003DD490[];
extern "C" int D_002C0908[][5];
extern "C" int D_002C0948[][5];
extern "C" const float RO_002C0900;

extern "C" void *PpoSwFocusBase(void *);
extern "C" int FSwHandsOff(void *);
extern "C" int GetSmaCur(void *);
extern "C" int GetSmaGoal(void *);
extern "C" int FButtonPressedWithin(JOY *, int, float);
extern "C" void SetSmaGoal__FP3SMA3OID(void *, int);

void UpdateMurrayMash(MURRAY *pmurray)
{
    float tMashLeft;
    SMA *psmaPartner;
    int oidGoal;

    if (PpoSwFocusBase(B_003DD490) == pmurray && FSwHandsOff(B_003DD490) == 0) {
        oidGoal = GetSmaCur(pmurray->field_0x1034);
        if (oidGoal == GetSmaGoal(pmurray->field_0x1034) && oidGoal < 0x1D0 && oidGoal >= 0x1CB) {
            pmurray->tMashLeft -= g_2dded0.dt;
            if (FButtonPressedWithin(pmurray->pjoy, 0xF0, 0.0f) != 0) {
                pmurray->cMashLeft -= 1;
                pmurray->field_0x1528 = pmurray->tMashLeft;
            }
            tMashLeft = pmurray->tMashLeft;
            if (tMashLeft <= 0.0f) {
                if (pmurray->cMashLeft <= 0)
                    oidGoal = D_002C0908[pmurray->iMashLevel][oidGoal - 0x1CB];
                else
                    oidGoal = D_002C0948[pmurray->iMashLevel][oidGoal - 0x1CB];
            } else if (RO_002C0900 < pmurray->field_0x1528 - tMashLeft) {
                oidGoal = 0x1CA;
            }
            psmaPartner = pmurray->psmaPartner;
            if (psmaPartner != 0)
                SetSmaGoal__FP3SMA3OID(psmaPartner, oidGoal);
            SetSmaGoal__FP3SMA3OID(pmurray->field_0x1034, oidGoal);
        }
    }
}
