#include "cplcy.h"
#include "nearqw.h"

extern "C" int FK30CamAtTarget(K30CAM *self)
{
    QW a = self->target;
    QW b = bevy_classes_k30_cam_1507f8(self);
    return Near3(a, b);
}
