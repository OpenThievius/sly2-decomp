#include "cplcy.h"
#include "nearqw.h"

extern "C" int func_00150F58(K30CAM *self)
{
    QW a = self->position;
    QW b = bevy_classes_k30_cam_150780(self);
    return Near3(a, b);
}
