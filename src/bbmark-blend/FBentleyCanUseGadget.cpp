// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "gadgetobj.h"
struct CLONELEASE;
extern "C" {
int bevy_player_p15_binoc_active(JT *pjt);
int FJmpAllowsGadget(void *pjmp, int gadget);
int FAttachAllowsGadget(void *pattach, int gadget);
int func_0019EEF0(void *p, int gadget);
int FActiveCplcy(void *);
int FGadgetObjActive(GADGETOBJ *pgadget);
CLONELEASE *PleaseFindBest(void *ppool, int gradeMin);
BENTLEYSLOT *PslotBentleyGadget(BENTLEY *, int);
extern char B_002DE2E0[];
}
extern int g_2dfbc0;

extern "C" int FBentleyCanUseGadget(BENTLEY *pbentley, int gadget)
{
    if (pbentley->field_0x1818 != 0 || pbentley->field_0x181C != 0 || bevy_player_p15_binoc_active(pbentley) != 0)
        return 0;
    int allowed;
    switch (pbentley->state) {
    case 0: case 1: case 5: case 7:
        goto second;
    case 2:
        allowed = FJmpAllowsGadget(pbentley->PvJmp(), gadget);
        goto check;
    case 3:
        allowed = FAttachAllowsGadget(pbentley->PvAttach(), gadget);
        goto check;
    case 13:
        allowed = func_0019EEF0(pbentley->PvPipe(), gadget);
    check:
        if (allowed != 0)
            goto second;
        return 0;
    case 12:
        if ((unsigned)(pbentley->field_0x11B4 - 4) < 3) {
            switch (gadget) {
            case 4: case 7: case 9: case 11: case 13:
                if (pbentley->pgadgetLeased->gadget == gadget)
                    return 1;
                break;
            }
        }
        return 0;
    default:
        return 0;
    }
second:
    switch (gadget) {
    case 4: case 5: case 7: case 9: case 11: case 13: {
        BENTLEYSLOT *pslot = PslotBentleyGadget(pbentley, gadget);
        if (pslot->plo != 0) {
            if (FGadgetObjActive((GADGETOBJ *)pslot->plo) != 0)
                return 1;
            break;
        }
        if (pslot->ppool != 0 && PleaseFindBest(pslot->ppool, 2) != 0)
            return 1;
        return 0;
    }
    case 3: {
        int result = 0;
        if (pbentley->fGadgetsAllowed != 0) {
            if ((g_2dfbc0 & 2) != 0)
                result = FActiveCplcy(B_002DE2E0) == 0;
        }
        return result;
    }
    case 1: case 2: case 8: case 10: case 12: case 14:
        goto one;
    }
    return 0;
one:
    return 1;
}
