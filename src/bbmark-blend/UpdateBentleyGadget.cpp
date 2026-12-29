// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "clock.h"
#include "gadgetobj.h"
#include "joy.h"
extern "C" {
struct ASEGA;
s32 FAsegaGone(ASEGA *asega);
s32 FVjoyButtonHeld(struct JOY *pjoy, u32 grfbtn);
struct JT;
unsigned GrfbtnJtGadget(JT *pjt, int gadget);
struct BENTLEYVIEW;
void ReleaseBentleyGadget(struct BENTLEYVIEW *pbentley);
void SetBentleyGadgetAnim(BENTLEY *, int);
struct JMP;
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void StickGadgetObj(GADGETOBJ *, int);
}
extern "C" void UpdateBentleyGadget(BENTLEY *pbentley)
{
    int state;
    for (;;) {
        state = pbentley->field_0x16B0;
        switch (state) {
        case 0:
            if (FAsegaGone((ASEGA *)pbentley->field_0x1030))
                SetBentleyGadgetAnim(pbentley, 1);
            break;
        case 1:
        case 2: {
            GADGETOBJ *pgadget = (GADGETOBJ *)pbentley->ploGadget;
            int gadgetStatus = pgadget->field_0x158;
            if (gadgetStatus == 2) {
                StickGadgetObj(pgadget, pgadget->field_0x1A0);
                ReleaseBentleyGadget((struct BENTLEYVIEW *)pbentley);
                SetJmpState((JMP *)pbentley->PvJmp(), 0xB, 0, 0);
            } else if (gadgetStatus == 4 || !FVjoyButtonHeld(pbentley->pjoy, GrfbtnJtGadget(pbentley, pbentley->pslotActive->gadget) | 0x10)) {
                pgadget->SetState(1);
                ReleaseBentleyGadget((struct BENTLEYVIEW *)pbentley);
                SetJmpState((JMP *)pbentley->PvJmp(), 0xB, 0, 0);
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
