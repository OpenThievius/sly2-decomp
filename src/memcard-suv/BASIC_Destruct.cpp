// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "sidebag.h"
#include "splicenodes.h"

struct SLOTHEAP;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
void VarbPtr_Destructor(VARB **ppvarb, int grf);
struct CRef;
void CRef_Destruct(CRef *pref);
void UnlinkVarbNode(VARB *);
void UnlinkSidebagNode(SIDEBAG *);
void CFrame_DeletingDestructor(CFrame *pframe, unsigned grf);
void __builtin_delete(void *);
extern char B_004520D0[];
extern char B_00452148[];
}

/* Drops the object's counted references to its sidebag and its frame, freeing what nothing else holds, and deletes the object when
   bit 0 of flags is set. */
extern "C" void BASIC_Destruct(BASIC *pbasic, int flags)
{
    SIDEBAG *psidebag = (SIDEBAG *)pbasic->psidebag;
    if (psidebag != 0) {
        if (--psidebag->node.cref == 0) {
            VARB *pvarb = psidebag->pvarb;
            if (pvarb != 0) {
                if (--pvarb->node.cref == 0) {
                    VarbPtr_Destructor(&pvarb->pvarbNext, 2);
                    CRef_Destruct(&pvarb->ref);
                    UnlinkVarbNode(pvarb);
                    FreeSlotheapPv((SLOTHEAP *)B_004520D0, pvarb);
                }
            }
            UnlinkSidebagNode(psidebag);
            FreeSlotheapPv((SLOTHEAP *)B_00452148, psidebag);
        }
    }
    CFrame *pframe = pbasic->pframe;
    if (pframe != 0) {
        if (--pframe->node.cref == 0) CFrame_DeletingDestructor(pframe, 3);
    }
    if (flags & 1) __builtin_delete(pbasic);
}
