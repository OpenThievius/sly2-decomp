#include "cplcy.h"

extern "C" int FFloatsNear(float a, float b, float tolerance);

extern "C" int FK30CamAtDistance(K30CAM *self) {
    float minDistance = self->minDistance;
    return minDistance < 0.0f || FFloatsNear(self->distance, minDistance, 0.01f);
}
