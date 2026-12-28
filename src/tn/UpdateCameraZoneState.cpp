// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "tn.h"
#include "po.h"
#include "jt.h"
#include "sw.h"

struct CGT;

extern SW B_003DD490;
extern int B_002DE240;
extern "C" PO *PpoSwFocus(SW *psw);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
struct LO;
extern "C" QW ConvertAloPos(LO *from, LO *to, QW position);
extern "C" CGT *PcgtPointInCbspQuick__FP4CBSPP6VECTOR(void *, int, QW);
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void SetTnTns__FP2TN3TNS(TN *, int);

// Turns the tunnel on while the focused object is inside its BSP, or as the override says. A player in the air changes nothing unless
// the tunnel allows it (fAir).
extern "C" void UpdateCameraZoneState(TN *tunnel, int unused)
{
    PO *focus = PpoSwFocus(&B_003DD490);
    if (focus == 0)
        return;
    if (focus != tunnel->psoFocus) {
        SetTnTns__FP2TN3TNS(tunnel, TNS_OFF);
        tunnel->psoFocus = focus;
    }
    int tns;
    if (tunnel->tnsOverride != TN_NO_OVERRIDE) {
        tns = tunnel->tnsOverride;
    } else {
        QW world = PosLoWorld(focus);
        QW local = ConvertAloPos(0, tunnel, world);
        tns = PcgtPointInCbspQuick__FP4CBSPP6VECTOR(tunnel->pcbsp, 0x7FFFFFFF, local) != 0;
    }
    if (tunnel->fAir != 0 || !FIsBasicDerivedFrom(focus, CID_JT) || ((JT *)focus)->jmpState == -1 || B_002DE240 != 0
        || tunnel->tnsOverride != TN_NO_OVERRIDE)
        SetTnTns__FP2TN3TNS(tunnel, tns);
}
