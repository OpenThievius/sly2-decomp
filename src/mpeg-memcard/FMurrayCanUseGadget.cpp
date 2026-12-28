// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "carry.h"
#include "stepguard.h"
struct JT;
extern "C" s32 bevy_player_p15_binoc_active(JT *pjt);
struct JMP;
extern "C" int FJmpAllowsGadget(JMP *pjmp, int gadget);
struct ATTACH;
extern "C" int FAttachAllowsGadget(ATTACH *pattach, int gadget);
struct JTPIPE;
extern "C" int FPipeAllowsGadget(JTPIPE *ppipe, int gadget);
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" int FActiveCplcy(void *);
extern "C" char B_002DE2E0[];
extern int g_2dfbc0;

// Jumping, attached and on a pipe, that part of the player is asked first; carrying, only gadgets 3 and 0x13 are allowed,
// the second only for a carried object of class 0x38.
extern "C" int FMurrayCanUseGadget(MURRAY *pmurray, int gadget)
{
    if (bevy_player_p15_binoc_active(pmurray) != 0)
        return 0;
    int allowed;
    switch (pmurray->state) {
    case MURRAYS_Stand: case MURRAYS_Run: case 9: case 10:
        goto checkGadget;
    case MURRAYS_Jump:
        allowed = FJmpAllowsGadget((JMP *)pmurray->PvJmp(), gadget);
        break;
    case MURRAYS_Carry:
        goto carrying;
    case MURRAYS_Attach:
        allowed = FAttachAllowsGadget((ATTACH *)pmurray->PvAttach(), gadget);
        break;
    case MURRAYS_Pipe:
        allowed = FPipeAllowsGadget((JTPIPE *)pmurray->PvPipe(), gadget);
        break;
    default:
        return 0;
    }
    if (allowed != 0)
        goto checkGadget;
    return 0;
carrying:
    if (gadget == 3)
        goto allow;
    if (gadget == 0x13) {
        if (FIsBasicDerivedFrom(((CARRY *)pmurray->ploCarried)->pso, CID_STEPGUARD))
            return 1;
    }
    return 0;
checkGadget:
    switch (gadget) {
    case 1: case 2: case 0xf: case 0x10: case 0x14: case 0x15:
        goto allow;
    case 3: {
        int result = 0;
        if (pmurray->fGadgetsAllowed != 0) {
            if ((g_2dfbc0 & 2) != 0)
                result = FActiveCplcy(B_002DE2E0) == 0;
        }
        return result;
    }
    case 0x16: {
        int jmps = pmurray->field_0x2C4;
        int result = 0;
        if (jmps != 0) {
            if (jmps != 0xb)
                result = jmps != -1;
        }
        return result;
    }
    default:
        return 0;
    }
allow:
    return 1;
}
