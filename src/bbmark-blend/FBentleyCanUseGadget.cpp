// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "gadgetobj.h"
struct CLONELEASE;
extern "C" {
int bevy_player_p15_binoc_active(JT *pjt);
struct JMP;
int FJmpAllowsGadget(JMP *pjmp, int gadget);
struct ATTACH;
int FAttachAllowsGadget(ATTACH *pattach, int gadget);
struct JTPIPE;
int FPipeAllowsGadget(JTPIPE *ppipe, int gadget);
int FActiveCplcy(void *);
int FGadgetObjActive(GADGETOBJ *pgadget);
struct CLONEPOOL;
CLONELEASE *PleaseFindBest(CLONEPOOL *pool, int gradeMin);
BENTLEYSLOT *PslotBentleyGadget(BENTLEY *, int);
extern char B_002DE2E0[];
}
extern int g_2dfbc0;

extern "C" int FBentleyCanUseGadget(BENTLEY *pbentley, int gadget)
{
    if (pbentley->field_0x1818 != 0 || pbentley->field_0x181C != 0 || bevy_player_p15_binoc_active(pbentley) != 0)
        return 0;
    switch (pbentley->state) {
    case 0: case 1: case 5: case 7:
        goto checkGadget;
    case 2:
        if (FJmpAllowsGadget((JMP *)pbentley->PvJmp(), gadget) != 0)
            goto checkGadget;
        return 0;
    case 3:
        if (FAttachAllowsGadget((ATTACH *)pbentley->PvAttach(), gadget) != 0)
            goto checkGadget;
        return 0;
    case 13:
        if (FPipeAllowsGadget((JTPIPE *)pbentley->PvPipe(), gadget) != 0)
            goto checkGadget;
        return 0;
    case 12:
        if (pbentley->field_0x11B4 >= 4 && pbentley->field_0x11B4 <= 6) {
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
checkGadget:
    switch (gadget) {
    case 4: case 5: case 7: case 9: case 11: case 13: {
        BENTLEYSLOT *pslot = PslotBentleyGadget(pbentley, gadget);
        if (pslot->plo != 0) {
            if (FGadgetObjActive((GADGETOBJ *)pslot->plo) != 0)
                return 1;
            break;
        }
        if (pslot->ppool != 0 && PleaseFindBest((CLONEPOOL *)pslot->ppool, 2) != 0)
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
