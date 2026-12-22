// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "gadgetobj.h"
extern "C" int bevy_player_p15_binoc_active(JT *pjt);
extern "C" int FJmpAllowsGadget(void *pjmp, int gadget);
extern "C" int FAttachAllowsGadget(void *pattach, int gadget);
extern "C" int func_0019EEF0(void *p, int gadget);
extern "C" int FActiveCplcy(void *);
extern "C" int FCanLease(int lease);
extern "C" int FGadgetObjActive(GADGETOBJ *pgadget);
extern "C" void *PleaseFindBest(int pool, int gradeMin);
extern "C" char *func_0018D6F8(char *base, int kind);
extern "C" char B_002DE2E0[];
extern "C" float B_FLT_002DDEEC;
extern "C" const float D_FLT_002BF3EC;
extern "C" const float D_FLT_002BF3F0;
extern int g_2dfbc0;

struct SLOT { int gadget; int pool; GADGETOBJ *pgadget; };

extern "C" int FJtAllowsGadget(SLY *psly, int gadget)
{
    if (bevy_player_p15_binoc_active(psly) != 0)
        return 0;
    if (gadget == 0x1D || gadget == 0x2A) {
        if (psly->jts == 4)
            return 0;
        float rate = B_FLT_002DDEEC;
        if (rate == 1.0f)
            return 1;
        if (gadget == 0x1D)
            return rate == D_FLT_002BF3EC;
        return rate == D_FLT_002BF3F0;
    }
    int allowed;
    switch (psly->jts) {
    case 0: case 1: case 5: case 10: case 12:
        goto second;
    case 2:
        allowed = FJmpAllowsGadget(psly->PvJmp(), gadget);
        goto check;
    case 7:
        allowed = FAttachAllowsGadget(psly->PvAttach(), gadget);
        goto check;
    case 8:
        allowed = func_0019EEF0(psly->PvPipe(), gadget);
    check:
        if (allowed != 0)
            goto second;
        return 0;
    case 3:
        if (gadget == 3)
            goto second;
        return 0;
    case 23:
        if ((unsigned)(psly->field_0x11B4 - 4) < 3) {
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
second:
    switch (gadget) {
    case 0x17: {
        int lease = *(int *)((char *)psly + 0x2010);
        return lease != 0 && FCanLease(lease) != 0;
    }
    case 0x18:
        return psly->jts == 5;
    case 0x1B:
        return psly->jts == 2;
    case 0x1A: case 0x25: case 0x26: case 0x29: {
        SLOT *pslot = (SLOT *)func_0018D6F8((char *)psly, gadget);
        if (pslot->pgadget != 0) {
            if (FGadgetObjActive(pslot->pgadget) != 0)
                return 1;
            break;
        }
        if (pslot->pool != 0 && PleaseFindBest(pslot->pool, 2) != 0)
            return 1;
        return 0;
    }
    case 3: {
        int result = 0;
        if (psly->fGadgetsAllowed != 0) {
            if ((g_2dfbc0 & 2) != 0)
                result = FActiveCplcy(B_002DE2E0) == 0;
        }
        return result;
    }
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
