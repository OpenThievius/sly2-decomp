/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "goal.h"
#include "stepguard.h"
#include "goals.h"
#include "asega.h"
#include "clock.h"
struct SW;

extern "C" {
GOAL *FindStepGoal(STEPGUARD *, int);
ASEGA *PasegaFromAnimref(ANIMREF *);
void SetAsegaMasterSpeed(ASEGA *, f32);
void RemoveGuardPriorityClass(STEPGUARD *, int);
void AddGuardPriorityClass(STEPGUARD *, int);
void RemoveGuardIgnoredSpecialClasses(STEPGUARD *);
void AddGuardIgnoredSpecialClasses(STEPGUARD *pguard);
struct LOOKATGOAL;
void SetAct1Target(LOOKATGOAL *plookat, QW pos);
PO *PpoSwFocusBase(SW *psw);
void SetGuardMode(STEPGUARD *pguard, int mode);
void GoalBrain_ChooseNextCommand(GOALBRAIN *);
extern SW g_sw;
extern QW RO_002A2DE0;
extern QW D_002C3D30;
}

extern "C" void SetGuardMode(STEPGUARD *pguard, int mode)
{
    if (mode == pguard->mode) return;
    if (!FCanSetGuardMode(pguard, mode)) return;

    int modeOld = pguard->mode;
    pguard->mode = mode;
    pguard->tMode = g_2dded0.t;

    switch (modeOld) {
    case 8:
    case 13:
        if (pguard->field_0xFC4 != 0) {
            SetAct1Target((LOOKATGOAL *)pguard->field_0xFC4, RO_002A2DE0);
        }
        break;
    case 34:
    case 37:
        RemoveGuardPriorityClass(pguard, 0x38);
        RemoveGuardIgnoredSpecialClasses(pguard);
        break;
    case 14: {
        GOALANIM *pgoal = (GOALANIM *)FindStepGoal(pguard, GOALCID_Anim);
        if (pgoal != 0) {
            ASEGA *pasega = PasegaFromAnimref(pgoal->panimref);
            if (pasega != 0) {
                SetAsegaMasterSpeed(pasega, pasega->paseg->svtMaster);
            }
        }
        break;
    }
    case 21: {
        GOALBRAIN *pgoal = (GOALBRAIN *)FindStepGoal(pguard, GOALCID_Brain);
        if (pgoal != 0 && pgoal->cmd.type == GOALCMDK_Flee && (void *)pgoal->cmd.args.arg == PpoSwFocusBase(&g_sw) &&
            pgoal->cmd.args.argf == 3.4028235e38f) {
            GoalBrain_ChooseNextCommand(pgoal);
        }
        break;
    }
    }

    switch (mode) {
    case 8:
    case 13:
        if (pguard->field_0xFC4 != 0) {
            SetAct1Target((LOOKATGOAL *)pguard->field_0xFC4, D_002C3D30);
        }
        break;
    case 34:
    case 37:
        AddGuardPriorityClass(pguard, 0x38);
        AddGuardIgnoredSpecialClasses(pguard);
        break;
    case 14: {
        GOALANIM *pgoal = (GOALANIM *)FindStepGoal(pguard, GOALCID_Anim);
        if (pgoal != 0) {
            ASEGA *pasega = PasegaFromAnimref(pgoal->panimref);
            if (pasega != 0) {
                SetAsegaMasterSpeed(pasega, 0.0f);
            }
        }
        f32 *pvel = (f32 *)&pguard->velGoal;
        pvel[2] = 0.0f;
        pvel[1] = 0.0f;
        pvel[0] = 0.0f;
        break;
    }
    case 21: {
        GOALBRAIN *pgoal = (GOALBRAIN *)FindStepGoal(pguard, GOALCID_Brain);
        if (pgoal != 0) {
            switch (pgoal->cmd.type) {
            case GOALCMDK_Idle:
            case GOALCMDK_Search:
            case GOALCMDK_Anim:
            case GOALCMDK_Notice:
            case GOALCMDK_B2:
            case GOALCMDK_GotoTarget:
            case GOALCMDK_Anim9E:
            case GOALCMDK_Flee:
                GoalBrain_ChooseNextCommand(pgoal);
                break;
            }
        }
        break;
    }
    }
}
