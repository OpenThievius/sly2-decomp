#include "guard.h"
#include "cm.h"
extern "C" float atan2f(float, float);

// An angle for the alert: the camera's heading (ALERT::field_0x10 is 0) or the heading of the alert's object (1), else 0.
float GetAlertPan(ALERT *palert)
{
    float rad = 0.0f;
    switch (palert->field_0x10) {
    case 0:
        rad = atan2f(B_002DDF40.mat.mat[0][1], B_002DDF40.mat.mat[0][0]);
        break;
    case 1: {
        MATRIX4 *matY = palert->palo->PmatWorld();
        MATRIX4 *matX = palert->palo->PmatWorld();
        rad = atan2f(matY->mat[0][1], matX->mat[0][0]);
        break;
    }
    case -1:
        break;
    }
    return rad;
}
