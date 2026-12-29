// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
/* the goal of class 0xA9 */
struct GOALA9 { u8 unknown_0x0[0x4C]; s32 field_0x4C; };
extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
s32 FIsGuardInSgs(struct STEPGUARD *pguard, s32 sgs);
int FIsGuardSpecialClass(STEPGUARD *);
struct GOAL *FindStepGoal(struct STEPGUARD *pguard, s32 type);
int FCanSetGuardMode(STEPGUARD *guard, int mode)
{
    if (mode == -1) return 1;
    if (FIsGuardInSgs(guard, 7) != 0) return 0;
    GOALA9 *pgoal = (GOALA9 *)FindStepGoal(guard, GOALCID_Script);
    if (pgoal != 0 && pgoal->field_0x4C != 0) return 0;
    switch (mode - 8) {
    case 0:
    case 5:
    case 6:
        return 1;
    case 13:
        return !FIsBasicDerivedFrom(guard, 0x3E) && !FIsBasicDerivedFrom(guard, 0x42) && !FIsBasicDerivedFrom(guard, 0x43);
    case 26:
    case 29:
        return FIsGuardSpecialClass(guard) == 0;
    case 3:
        return !FIsBasicDerivedFrom(guard, 0x3B) && !FIsBasicDerivedFrom(guard, 0x3D) && !FIsBasicDerivedFrom(guard, 0x40) &&
               !FIsBasicDerivedFrom(guard, 0x3E) && !FIsBasicDerivedFrom(guard, 0x41) && !FIsBasicDerivedFrom(guard, 0x3F) &&
               !FIsBasicDerivedFrom(guard, 0x3C) && !FIsBasicDerivedFrom(guard, 0x42) && !FIsBasicDerivedFrom(guard, 0x43);
    default:
        return 0;
    }
}
}
