#include "cplcy.h"
extern "C" void ActivateCplcy(CPPOLICY *, int, CPHOLDER *);
extern "C" void bevy_camera_policy_activate(CPPOLICY *self, int unused, CPHOLDER *holder)
{
    ActivateCplcy(self, unused, holder);
    self->holder = holder;
    holder->object->Activate();
}
