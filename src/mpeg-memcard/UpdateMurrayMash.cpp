// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "murray.h"
struct SW;
extern "C" SW g_sw;
extern "C" int g_aoidMurrayMashA[][5];
extern "C" int g_aoidMurrayMashB[][5];
extern "C" const float RO_002C0900;

struct PO;
extern "C" PO *PpoSwFocusBase(SW *psw);
extern "C" s32 FSwHandsOff(SW *psw);
struct SMA;
extern "C" int GetSmaCur(SMA *psma);
extern "C" int GetSmaGoal(SMA *psma);
struct JOY;
extern "C" s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
extern "C" void SetSmaGoal__FP3SMA3OID(SMA *psma, int oid);

extern "C" void UpdateMurrayMash(MURRAY *pmurray)
{
    if (PpoSwFocusBase(&g_sw) == pmurray && FSwHandsOff(&g_sw) == 0) {
        int oidGoal = GetSmaCur((SMA *)pmurray->field_0x1034);
        if (oidGoal == GetSmaGoal((SMA *)pmurray->field_0x1034) && oidGoal < 0x1D0 && oidGoal >= 0x1CB) {
            pmurray->tMashLeft -= g_2dded0.dt;
            if (FButtonPressedWithin(pmurray->pjoy, 0xF0, 0.0f)) {
                pmurray->cMashLeft -= 1;
                pmurray->field_0x1528 = pmurray->tMashLeft;
            }
            if (pmurray->tMashLeft <= 0.0f) {
                if (pmurray->cMashLeft <= 0)
                    oidGoal = g_aoidMurrayMashA[pmurray->iMashLevel][oidGoal - 0x1CB];
                else
                    oidGoal = g_aoidMurrayMashB[pmurray->iMashLevel][oidGoal - 0x1CB];
            } else if (RO_002C0900 < pmurray->field_0x1528 - pmurray->tMashLeft) {
                oidGoal = 0x1CA;
            }
            if (pmurray->psmaPartner != 0)
                SetSmaGoal__FP3SMA3OID(pmurray->psmaPartner, oidGoal);
            SetSmaGoal__FP3SMA3OID((SMA *)pmurray->field_0x1034, oidGoal);
        }
    }
}
