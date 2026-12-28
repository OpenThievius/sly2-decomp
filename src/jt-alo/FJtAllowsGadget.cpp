// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "gadgetobj.h"
struct CLONELEASE;
struct CLONEPOOL;
struct JTPIPE;
struct ATTACH;
struct JMP;
extern "C" int bevy_player_p15_binoc_active(JT *pjt);
extern "C" int FJmpAllowsGadget(JMP *pjmp, int gadget);
extern "C" int FAttachAllowsGadget(ATTACH *pattach, int gadget);
extern "C" int FPipeAllowsGadget(JTPIPE *ppipe, int gadget);
extern "C" int FActiveCplcy(void *);
extern "C" int FCanLease(CLONEPOOL *ppool);
extern "C" int FGadgetObjActive(GADGETOBJ *pgadget);
extern "C" CLONELEASE *PleaseFindBest(CLONEPOOL *pool, int gradeMin);
extern "C" char B_002DE2E0[];
extern "C" float B_FLT_002DDEEC;
extern "C" const float D_FLT_002BF3EC;
extern "C" const float D_FLT_002BF3F0;
extern int g_2dfbc0;

extern "C" int FJtAllowsGadget(SLY *psly, int gadget)
{
    if (bevy_player_p15_binoc_active(psly))
        return 0;
    if (gadget == 0x1D || gadget == 0x2A) {
        if (psly->jts == 4)
            return 0;
        float clockRate = B_FLT_002DDEEC;
        if (clockRate == 1.0f)
            return 1;
        if (gadget == 0x1D)
            return clockRate == D_FLT_002BF3EC;
        return clockRate == D_FLT_002BF3F0;
    }
    switch (psly->jts) {
    case 0: case 1: case 5: case 10: case 12:
        break;
    case 2:
        if (!FJmpAllowsGadget((JMP *)psly->PvJmp(), gadget))
            return 0;
        break;
    case 7:
        if (!FAttachAllowsGadget((ATTACH *)psly->PvAttach(), gadget))
            return 0;
        break;
    case 8:
        if (!FPipeAllowsGadget((JTPIPE *)psly->PvPipe(), gadget))
            return 0;
        break;
    case 3:
        if (gadget != 3)
            return 0;
        break;
    case 23:
        if (psly->field_0x11B4 >= 4 && psly->field_0x11B4 <= 6) {
            switch (gadget) {
            case 0x1A: case 0x25: case 0x26: case 0x29:
                if (psly->pgadgetLeased->gadget == gadget)
                    return 1;
                break;
            }
        }
        return 0;
    default:
        return 0;
    }
    switch (gadget) {
    case 0x17: {
        CLONEPOOL *ppool = (CLONEPOOL *)psly->field_0x2010;
        return ppool && FCanLease(ppool);
    }
    case 0x18:
        return psly->jts == 5;
    case 0x1B:
        return psly->jts == 2;
    case 0x1A: case 0x25: case 0x26: case 0x29: {
        GADGETSLOT *pslot = func_0018D6F8(psly, gadget);
        if (pslot->plo) {
            if (FGadgetObjActive((GADGETOBJ *)pslot->plo))
                return 1;
            break;
        }
        if ((sptr)pslot->ppool != 0 && PleaseFindBest((CLONEPOOL *)pslot->ppool, 2) != 0)
            return 1;
        return 0;
    }
    case 3:
        return psly->fGadgetsAllowed && (g_2dfbc0 & 2) && !FActiveCplcy(B_002DE2E0);
    case 0x28:
        if (psly->field_0x1D30 != 0)
            return 0;
        if (psly->focusMode == 4)
            return 0;
        if (psly->jtcs != -1)
            return 0;
        switch (psly->jts) {
        case 0: case 1: case 10: case 12:
            return 1;
        }
        return 0;
    case 1: case 2: case 0x19: case 0x1E: case 0x1F: case 0x21: case 0x22: case 0x23: case 0x27:
        goto one;
    }
    return 0;
one:
    return 1;
}
