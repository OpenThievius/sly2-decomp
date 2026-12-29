#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "stepguard.h"
#include "goals.h"
#include "crv.h"
#include "phys.h"
#include "link.h"


/* the kind of curve the goal can turn off to (a CRV subclass) */
struct CRVBUSY : CRV {
    u8 unknown_0x180[0x58];
    /* 0x1D8 */ s32 busy;      /* while set the goal does not follow it */
};


extern "C" {
struct CONSTR;
void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
void GoalFollowCrv_Steer(GOALFOLLOWCRV *);
struct LO;
s128 PosLoWorld(LO *plo);
float SDiffCrv(struct CRV *curve, float from, float to);
struct OBSTACLE;
int func_001BD718(QW, PATHZONE *, void *, CRV *, float, int, OBSTACLE **, float *);
extern CONSTR B_003DD020;
void GoalFollowCrv_Update(GOALFOLLOWCRV *goal) {
    float closest;
    QW pos;
    Goal_Update(goal);
    GoalFollowCrv_Steer(goal);
    pos = PosLoWorld(goal->pstep);
    unsigned statePrevious;
    do {
        statePrevious = goal->state;
        switch (statePrevious) {
        case 0:
        case 2:
        case 3: {
            if (goal->field_0x40 == 0) {
                PHYS *pphys = GOAL_GUARD(goal)->pphys;
                LINK *plink = 0;
                if (pphys) plink = pphys->plink;
                PATHZONE *pzone = 0;
                if (plink) pzone = plink->zone;
                unsigned result = func_001BD718(pos, pzone, GOAL_GUARD(goal)->pphys->plink->region, goal->pcrv, goal->s, goal->reverse == 0, (OBSTACLE **)&goal->pcrvLast, &goal->diff);
                goal->result = result;
                switch (result) {
                case 0:
                    break;
                case 3:
                case 4:
                    goal->SetState(3);
                    break;
                case 1:
                case 2:
                    FindCrvClosestPointAll(goal->pcrvLast, pos, &B_003DD020, 0, 0, 0, &closest);
                    if (__builtin_fabsf(SDiffCrv(goal->pcrvLast, closest, goal->diff)) > 80.0f) {
                        goal->hint = closest;
                        goal->SetState(1);
                        break;
                    }
                    goal->result = 0;
                    break;
                }
            }
            if (goal->result == 0) {
                float limit;
                if (goal->state == 0)
                    limit = goal->nearDist;
                else
                    limit = goal->farDist;
                float dist = LaneX(SqrtX(SquaredLengthXy(VectorSub(pos, goal->posGoal))));
                int fFar = dist > limit;
                if (fFar)
                    goal->SetState(0);
                else
                    goal->SetState(2);
            }
            break;
        }
        case 1:
        case 4: {
            CRVBUSY *crv = (CRVBUSY *)goal->pcrvLast;
            if (((int)(crv->grfo >> 60) & 1) == 0 || crv->busy != 0) {
                goal->SetState(0);
            } else {
                if (__builtin_fabsf(SDiffCrv(crv, goal->hint, goal->diff)) < 80.0f) {
                    goal->SetState(0);
                } else {
                    float limit;
                    if (goal->state == 1)
                        limit = goal->nearDist;
                    else
                        limit = goal->farDist;
                    float dist = LaneX(SqrtX(SquaredLengthXy(VectorSub(pos, goal->posGoal))));
                    int fFar = dist > limit;
                    if (fFar)
                        goal->SetState(1);
                    else
                        goal->SetState(4);
                }
            }
            break;
        }
        }
    } while (goal->state != statePrevious);
}
}
