#include "goals.h"
extern "C" {
void func_001EEF68();
void func_00145010(GOALPARTNERFOLLOW *obj) {
    func_001EEF68();
    obj->state = -1;
    obj->field_0x68 = 0.25f;
    obj->dMin = 250.0f;
    obj->dMax = 350.0f;
    obj->svtNear = 1.0f;
    obj->svtFar = 1.2f;
}
}
