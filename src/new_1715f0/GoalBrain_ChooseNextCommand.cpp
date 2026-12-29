// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goalpost.h"
#include "sw.h"
#include "goals.h"
extern SW g_sw;
extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct PO;
PO *PpoSwFocusBase(SW *psw);
s32 GoalBrain_FHasRefLists(struct GOALBRAIN *goal);
s32 GoalBrain_FHasZoneCommand(struct GOALBRAIN *goal);
int FIsGuardFleeClass(STEPGUARD *self, BASIC *pbasic);
float GRandGuardFleeDuration(void *);
struct LO;
s128 PosLoWorld(LO *plo);
struct HITFX *SpawnSwHitFx(SW *sw, int kind, QW pos, LO *arg);
void GoalBrain_SetCommand(GOALBRAIN *, GOALCMD *);
}
extern "C" void GoalBrain_ChooseNextCommand(GOALBRAIN *pgoal)
{
    GOALCMD cmd;
    memset(&cmd, 0, sizeof(cmd));
    if (FIsBasicDerivedFrom(((STEPGUARD *)pgoal->pstep), 0x3B) != 0 && ((STEPGUARDPOSTS *)pgoal->pstep)->cpost > 0) {
        cmd.type = GOALCMDK_AnimB4;
        cmd.args.arg = PpoSwFocusBase(&g_sw);
    } else if (((STEPGUARD *)pgoal->pstep)->mode == 0x15) {
        cmd.type = GOALCMDK_Flee;
        cmd.args.arg = PpoSwFocusBase(&g_sw);
        cmd.args.argf = 3.4028235e38f;
    } else if (GoalBrain_FHasRefLists(pgoal)) {
        cmd.type = GOALCMDK_B2;
    } else if (GoalBrain_FHasZoneCommand(pgoal)) {
        cmd.type = GOALCMDK_AnimAE;
    } else {
        void *target = ((STEPGUARD *)pgoal->pstep)->Slot88();
        if (target) {
            if (FIsGuardFleeClass(((STEPGUARD *)pgoal->pstep), (BASIC *)target)) {
                cmd.type = GOALCMDK_Flee;
                cmd.args.arg = target;
                cmd.args.argf = GRandGuardFleeDuration(((STEPGUARD *)pgoal->pstep));
            } else {
                cmd.type = GOALCMDK_Notice;
                cmd.args.arg = target;
            }
        } else {
            int running = pgoal->cmd.type;
            if (running < GOALCMDK_HitA3) {
                if (running > GOALCMDK_Script) {
                    cmd.type = GOALCMDK_Search;
                    cmd.args.arg = SpawnSwHitFx(&g_sw, 0, PosLoWorld(((STEPGUARD *)pgoal->pstep)), ((STEPGUARD *)pgoal->pstep));
                } else
                    cmd.type = GOALCMDK_Idle;
            } else
                cmd.type = GOALCMDK_Idle;
        }
    }
    GoalBrain_SetCommand(pgoal, &cmd);
}
