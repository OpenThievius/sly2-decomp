// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goalpost.h"
#include "sw.h"
#include "goals.h"
extern SW B_003DD490;
extern "C" {
int FIsBasicDerivedFrom(void *, int);
void *PpoSwFocusBase(SW *);
int func_00177D20(GOALBRAIN *);
int func_00177D70(GOALBRAIN *);
int func_00208B38(void *, void *);
float func_00208BB0(void *);
QW PosLoWorld(void *);
void *SpawnSwHitFx(SW *, int, QW, void *);
void GoalBrain_SetCommand(GOALBRAIN *, GOALCMD *);
}
void GoalBrain_ChooseNextCommand(GOALBRAIN *pgoal)
{
    GOALCMD cmd;
    memset(&cmd, 0, 0x70);
    if (FIsBasicDerivedFrom(((STEPGUARD *)pgoal->pstep), 0x3B) != 0 && ((STEPGUARDPOSTS *)pgoal->pstep)->cpost > 0) {
        cmd.type = 0xD;
        cmd.args.arg = PpoSwFocusBase(&B_003DD490);
    } else if (((STEPGUARD *)pgoal->pstep)->mode == 0x15) {
        cmd.type = 0x12;
        cmd.args.arg = PpoSwFocusBase(&B_003DD490);
        cmd.args.argf = 3.4028235e38f;
    } else if (func_00177D20(pgoal) != 0) {
        cmd.type = 0xC;
    } else if (func_00177D70(pgoal) != 0) {
        cmd.type = 0xF;
    } else {
        void *target = ((STEPGUARD *)pgoal->pstep)->Slot88();
        if (target != 0) {
            if (func_00208B38(((STEPGUARD *)pgoal->pstep), target) != 0) {
                cmd.type = 0x12;
                cmd.args.arg = target;
                cmd.args.argf = func_00208BB0(((STEPGUARD *)pgoal->pstep));
            } else {
                cmd.type = 4;
                cmd.args.arg = target;
            }
        } else {
            int running = pgoal->cmd.type;
            if (running < 0xB) {
                if (running > 5) {
                    cmd.type = 2;
                    cmd.args.arg = SpawnSwHitFx(&B_003DD490, 0, PosLoWorld(((STEPGUARD *)pgoal->pstep)), ((STEPGUARD *)pgoal->pstep));
                } else
                    cmd.type = 1;
            } else
                cmd.type = 1;
        }
    }
    GoalBrain_SetCommand(pgoal, &cmd);
}
