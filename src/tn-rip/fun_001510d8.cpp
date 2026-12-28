#include "cplcy.h"

extern "C" int FFloatsNear__Ffff(float, float, float);

extern "C" int func_001510D8(K30CAM *self) {
    float minDistance = self->minDistance;
    return minDistance < 0.0f || FFloatsNear__Ffff(self->distance, minDistance, 0.01f);
}
