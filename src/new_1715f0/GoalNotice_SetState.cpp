#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "clock.h"
extern "C" {
float GRandInRange(float, float);
void Goal_Pop(GOAL **);
struct LO;
s128 PosLoWorld(LO *plo);
PATHZONE *PpathzoneFindPos(QW, int);
void SetAlertState(ALERT *, int);
void SetGoalTarget(GOALGOTO *, GOALTARGET *);
struct SENSOR;
struct LO;
void SetSensorLoState(SENSOR *sensor, LO *object, s32 state);
struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
void SetGuardAlertObject(struct STEPGUARD *pguard, struct BASIC *pbasicAlert);
void ClearGoalTarget(GOALTARGET *);

void GoalNotice_SetState(GOALNOTICE *goal, unsigned state) {
    GOALTARGET target;
    if (state != goal->state) {
        Goal_Pop(&goal->pgoalChild);
        if (goal->state == 1) {
            GOALREACTRANGE *range = goal->prange;
            float now = g_2dded0.t;
            GOAL_GUARD(goal)->tCooldown = now + GRandInRange(range->lo, range->hi);
            goal->prange = 0;
        }
        goal->state = state;
        goal->tState = g_2dded0.t;
        switch (state) {
        case 0: {
            GOAL *goalB3 = PushStepGoal(GOAL_GUARD(goal), GOALCID_B3);
            goalB3->Activate();
            return;
        }
        case 1: {
            GOALREACT *react = (GOALREACT *)PushStepGoal(GOAL_GUARD(goal), GOALCID_React);
            react->ptarget = goal->ptarget;
            /* the reaction's transform slot carries the notice range here */
            react->pxf = (XF *)goal->prange;
            GOAL_GUARD(goal)->tCooldown = 3.4028235e38f;
            react->Activate();
            SetAlertState(GOAL_GUARD(goal)->palert, 3);
            return;
        }
        case 2: {
            GOALSTAND *stand = (GOALSTAND *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Stand);
            stand->ptarget = goal->ptarget;
            stand->Activate();
            SetAlertState(GOAL_GUARD(goal)->palert, 4);
            return;
        }
        case 3: {
            GOALGOTO *go = (GOALGOTO *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Goto);
            go->fLink = 1;
            go->field_0x38 = 0x1C;
            QW posA = PosLoWorld(goal->ptarget);
            QW posB = PosLoWorld(goal->ptarget);
            ClearGoalTarget(&target);
            target.pos = posB;
            SetGoalTarget(go, &target);
            go->ptarget = goal->ptarget;
            go->field_0xAC = 1;
            go->Activate();
            goal->posLast = posA;
            goal->pzone = PpathzoneFindPos(posA, 1);
            return;
        }
        case 4: {
            GOALANIM *anim = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Anim);
            anim->sgs = 0xD;
            anim->Activate();
            SetSensorLoState(GOAL_GUARD(goal)->psensor, goal->ptarget, 0);
            SetGuardAlertObject(GOAL_GUARD(goal), 0);
            return;
        }
        case 5: {
            GOALANIM *goal9E = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Anim9E);
            goal9E->sgs = 1;
            goal9E->Activate();
            break;
        }
        }
    }
}
}
