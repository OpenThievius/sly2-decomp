// SPDX-License-Identifier: GPL-3.0-or-later
#include "cplcy.h"
extern "C" {
void DeactivateCplcy();
void SetResetFlag__FP2CM(struct CM *);
extern struct CM B_002DDF40;

void bevy_camera_policy_deactivate(struct CPPOLICY *policy, s32 unused, struct CPSOURCE *source) {
    DeactivateCplcy();
    if (source->field_0xC != 0) {
        SetResetFlag__FP2CM(&B_002DDF40);
    }
    policy->holder->object->Deactivate();
    policy->holder = 0;
}

}
