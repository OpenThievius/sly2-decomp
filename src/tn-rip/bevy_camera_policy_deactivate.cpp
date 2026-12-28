// SPDX-License-Identifier: GPL-3.0-or-later
#include "cplcy.h"
#include "so.h"
extern "C" {
void DeactivateCplcy(struct CPLCY *policy, struct SO *pso, struct CPSOURCE *pv);
void SetResetFlag__FP2CM(struct CM *);
extern struct CM g_cm;

void bevy_camera_policy_deactivate(struct CPPOLICY *policy, SO *unused, struct CPSOURCE *source) {
    DeactivateCplcy(policy, unused, source);
    if (source->field_0xC != 0) {
        SetResetFlag__FP2CM(&g_cm);
    }
    policy->holder->object->Deactivate();
    policy->holder = 0;
}

}
