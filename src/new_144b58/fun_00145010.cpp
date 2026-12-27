#include "goals.h"
extern "C" {
void func_001EEF68(GOAL *);
void func_00145010(GOALPARTNERFOLLOW *pgoal) {
    func_001EEF68(pgoal);
    pgoal->state = GOALPARTNERFOLLOWSTATE_Nil;
    pgoal->field_0x68 = 0.25f;
    pgoal->dMin = 250.0f;
    pgoal->dMax = 350.0f;
    pgoal->svtNear = 1.0f;
    pgoal->svtFar = 1.2f;
}
}
