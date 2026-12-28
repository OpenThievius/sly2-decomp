// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stgswitch.h"
/* a touch the world reports to the switch: who touched it, the hit kind and the flag bits (upper word at 0x44) */
struct CONTACT { LO *toucher; u8 unknown_0x4[0x8]; int hit; u8 unknown_0x10[0x30]; union { u64 grf; struct { u32 grfLow; u32 grfHigh; }; }; };
extern "C" int FStgSwitchDone(STGSWITCH *);
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
extern "C" void SetStgSwitchHitter(STGSWITCH *pstgswitch, LO *plo, int kind);
extern "C" int FAbsorbStgSwitchWkr(STGSWITCH *pstg, CONTACT *pcontact)
{
    if (FStgSwitchDone(pstg))
        return 0;
    if (pcontact->grfHigh == 0)
        return 0;
    if ((pcontact->grf & 0xC00000000UL) != 0x800000000UL)
        return 1;
    if (pstg->cclass != 0 && pcontact->toucher != pstg) {
        int icls = 0;
        while (icls < pstg->cclass) {
            if (FIsBasicDerivedFrom(pcontact->toucher, pstg->aclass[icls].cid))
                break;
            icls++;
        }
        if (!(icls < pstg->cclass))
            return 0;
    }
    SetStgSwitchHitter(pstg, pcontact->toucher, pcontact->hit);
    return 1;
}
