// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "clock.h"
#include "gadgetobj.h"
#include "joy.h"
extern "C" {
int FAsegaGone(void *);
s32 FVjoyButtonHeld(struct JOY *pjoy, u32 grfbtn);
struct JT;
unsigned GrfbtnJtGadget(JT *pjt, int gadget);
void ReleaseBentleyGadget(BENTLEY *);
void SetBentleyGadgetAnim(BENTLEY *, int);
void SetJmpState(void *, int, int, int);
void StickGadgetObj(GADGETOBJ *, int);
}
void UpdateBentleyGadget(BENTLEY *pbentley)
{
    int state;
    for (;;) {
        state = pbentley->field_0x16B0;
        switch (state) {
        case 0:
            if (FAsegaGone(pbentley->field_0x1030))
                SetBentleyGadgetAnim(pbentley, 1);
            break;
        case 1:
        case 2: {
            GADGETOBJ *pgadget = (GADGETOBJ *)pbentley->ploGadget;
            int gadgetStatus = pgadget->field_0x158;
            if (gadgetStatus == 2) {
                StickGadgetObj(pgadget, pgadget->field_0x1A0);
                ReleaseBentleyGadget(pbentley);
                SetJmpState(pbentley->PvJmp(), 0xB, 0, 0);
            } else if (gadgetStatus == 4 || !FVjoyButtonHeld(pbentley->pjoy, GrfbtnJtGadget(pbentley, pbentley->pslotActive->gadget) | 0x10)) {
                pgadget->SetState(1);
                ReleaseBentleyGadget(pbentley);
                SetJmpState(pbentley->PvJmp(), 0xB, 0, 0);
            } else if (g_2dded0.t - pbentley->tJump > 0.1f) {
                SetBentleyGadgetAnim(pbentley, 2);
            } else {
                SetBentleyGadgetAnim(pbentley, 1);
            }
            break;
        }
        }
        if (pbentley->field_0x16B0 == state || pbentley->state != 6)
            break;
    }
}
