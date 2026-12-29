// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "po.h"
#include "jt.h"
#include "sw.h"
extern "C" {
extern "C" CRef SetSaveValueByName(const CRef &value, const char *first, ...);
PO *PpoSwFocus(SW *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void UpdateSwTargetList(SW *psw, JT *pjt, int ctgt, TGT *atgt);
void UpdateSwFocusFollowers(SW *);
extern const char RO_002A76F8[];
}
extern "C" void SetSwFocusBase(SW *psw, PO *ppo)
{
    PO *ppoOld = PpoSwFocus(psw);
    PO *ppoNew = psw->ppoFocusOverride;
    if (ppoNew == 0)
        ppoNew = ppo;
    if (ppoOld != ppoNew && ppoOld != 0)
        ppoOld->OnActive(0);
    psw->ppoFocusBase = ppo;
    if (ppoOld != ppoNew && ppoNew != 0)
        ppoNew->OnActive(1);
    if (ppo != 0) {
        if (FIsBasicDerivedFrom(ppo, CID_JT)) {
            SetSaveValueByName(CRef(ppo->oid, TAGK_S32), RO_002A76F8, 0);
        }
    }
    UpdateSwTargetList(psw, 0, 0, 0);
    UpdateSwFocusFollowers(psw);
}
