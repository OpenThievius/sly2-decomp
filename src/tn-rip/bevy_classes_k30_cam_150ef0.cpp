#include "cplcy.h"

extern "C" {
void bevy_classes_k30_cam_150ef0(K30CAM *camera) {
    camera->position = bevy_classes_k30_cam_150780(camera);
    camera->target = bevy_classes_k30_cam_1507f8(camera);
    if (camera->minDistance >= 0.0f) {
        camera->distance = camera->minDistance;
    }
    camera->previousPosition = camera->currentPosition;
    camera->previousTarget = camera->currentTarget;
    camera->previousDistance = camera->currentDistance;
}

}
