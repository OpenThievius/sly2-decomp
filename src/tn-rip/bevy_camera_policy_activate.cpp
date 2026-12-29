#include "cplcy.h"
extern "C" void ActivateCplcy(CPLCY *self, int fActive, CPHOLDER *pv);
extern "C" void bevy_camera_policy_activate(CPPOLICY *self, int unused, CPHOLDER *holder)
{
    ActivateCplcy(self, unused, holder);
    self->holder = holder;
    holder->object->Activate();
}
