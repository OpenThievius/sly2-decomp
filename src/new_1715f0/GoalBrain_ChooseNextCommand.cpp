// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goalpost.h"
#include "sw.h"
#include "goals.h"
extern SW B_003DD490;
extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct PO;
PO *PpoSwFocusBase(SW *psw);
s32 func_00177D20(struct GOALBRAIN *goal);
s32 func_00177D70(struct GOALBRAIN *goal);
int func_00208B38(void *, void *);
float func_00208BB0(void *);
struct LO;
s128 PosLoWorld(LO *plo);
void *SpawnSwHitFx(SW *, int, QW, void *);
void GoalBrain_SetCommand(GOALBRAIN *, GOALCMD *);
}
extern "C" void GoalBrain_ChooseNextCommand(GOALBRAIN *pgoal)
{
    GOALCMD cmd;
    memset(&cmd, 0, sizeof(cmd));
    if (FIsBasicDerivedFrom(((STEPGUARD *)pgoal->pstep), 0x3B) != 0 && ((STEPGUARDPOSTS *)pgoal->pstep)->cpost > 0) {
        cmd.type = GOALCMDK_AnimB4;
        cmd.args.arg = PpoSwFocusBase(&B_003DD490);
    } else if (((STEPGUARD *)pgoal->pstep)->mode == 0x15) {
        cmd.type = GOALCMDK_Flee;
        cmd.args.arg = PpoSwFocusBase(&B_003DD490);
        cmd.args.argf = 3.4028235e38f;
    } else if (func_00177D20(pgoal)) {
        cmd.type = GOALCMDK_B2;
    } else if (func_00177D70(pgoal)) {
        cmd.type = GOALCMDK_AnimAE;
    } else {
        void *target = ((STEPGUARD *)pgoal->pstep)->Slot88();
        if (target) {
            if (func_00208B38(((STEPGUARD *)pgoal->pstep), target)) {
                cmd.type = GOALCMDK_Flee;
                cmd.args.arg = target;
                cmd.args.argf = func_00208BB0(((STEPGUARD *)pgoal->pstep));
            } else {
                cmd.type = GOALCMDK_Notice;
                cmd.args.arg = target;
            }
        } else {
            int running = pgoal->cmd.type;
            if (running < GOALCMDK_HitA3) {
                if (running > GOALCMDK_Script) {
                    cmd.type = GOALCMDK_Search;
                    cmd.args.arg = SpawnSwHitFx(&B_003DD490, 0, PosLoWorld(((STEPGUARD *)pgoal->pstep)), ((STEPGUARD *)pgoal->pstep));
                } else
                    cmd.type = GOALCMDK_Idle;
            } else
                cmd.type = GOALCMDK_Idle;
        }
    }
    GoalBrain_SetCommand(pgoal, &cmd);
}
