// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "gadgetobj.h"
extern "C" {
struct JT;
void HandleJtMessage(JT *pjt, int msg, void *pv);
struct CLONEPOOL;
LO *PloLeaseCloneObject(CLONEPOOL *ppool, int fTakeInWorld);
void LockLeaseOfPlo(CLONEPOOL *pool, LO *plo);
void ThrowBentleyBomb(BENTLEY *pbentley, int grfGeom);
void HandleLookRigMessage(LOOKRIG *plookrig, s32 msgid, s32 *pv);
void SetGadgetSlotLo(void *, void *, int);
}
extern "C" void HandleBentleyMessage(BENTLEY *pbentley, int msgid, int *pv)
{
    HandleJtMessage(pbentley, msgid, pv);
    switch (msgid) {
    case 9:
        if (((void **)pv)[0] == pbentley->field_0x1030) {
            if (pv[2] == 0x216) {
                LO *plo = (LO *)PloLeaseCloneObject((CLONEPOOL *)pbentley->pslotActive->ppool, 0);
                pbentley->ploGadget = plo;
                LockLeaseOfPlo((CLONEPOOL *)pbentley->pslotActive->ppool, plo);
                ((GADGETOBJ *)pbentley->ploGadget)->gadget = pbentley->pslotActive->gadget;
                GADGETOBJ *pgadget = (GADGETOBJ *)pbentley->ploGadget;
                pgadget->SetState(0);
            }
        } else if (pv[0] == pbentley->field_0x16CC) {
            if (pv[2] == 0x243)
                ThrowBentleyBomb(pbentley, 0x80000);
        } else {
            HandleLookRigMessage((LOOKRIG *)pbentley->PvLookRig(), 9, pv);
        }
        break;
    case 1:
        BENTLEYSLOT *pslot = pbentley->aslot;
        for (int islot = 5; islot >= 0; islot--, pslot++) {
            if (pslot->plo == (LO *)pv)
                SetGadgetSlotLo(pbentley, pslot, 0);
        }
        break;
    }
}
