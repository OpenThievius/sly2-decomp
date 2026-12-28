#include "cm.h"
#include "sw.h"
extern "C" {
extern CM g_cm;
extern SW g_sw;
s128 PosLoWorld(LO *plo);
PO *PpoSwFocus(SW *psw);
QW bevy_classes_k30_cam_150780(K30CAM *self) {
    QW position;
    int target = self->field_0x10;
    if (target != 0) {
        position = PosLoWorld((LO *)target);
    } else {
        PO *focus = PpoSwFocus(&g_sw);
        if (focus != 0) {
            position = PosLoWorld((LO *)focus);
            ((float *)&position)[2] += 150.0f;
        } else {
            position = g_cm.mat.row[3];
        }
    }
    return position;
}
}
