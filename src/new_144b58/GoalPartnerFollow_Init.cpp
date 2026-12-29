#include "goals.h"
extern "C" {
void Goal_Init(GOAL *pgoal);
void GoalPartnerFollow_Init(GOALPARTNERFOLLOW *pgoal) {
    Goal_Init(pgoal);
    pgoal->state = GOALPARTNERFOLLOWSTATE_Nil;
    pgoal->field_0x68 = 0.25f;
    pgoal->dMin = 250.0f;
    pgoal->dMax = 350.0f;
    pgoal->svtNear = 1.0f;
    pgoal->svtFar = 1.2f;
}
}
