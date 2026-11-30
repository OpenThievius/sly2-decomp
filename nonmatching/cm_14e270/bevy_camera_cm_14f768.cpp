// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cm.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
void __as__6VECTORG9VU_VECTOR(void *, QW);
void CombineEyeLookAtProj(const MATRIX4 *eye, const MATRIX4 *proj, MATRIX4 *out);
}
extern "C" void bevy_camera_cm_14f768(CM *cm, int eye, const MATRIX4 *proj, MATRIX4 *out, MATRIX4 *view)
{
    float stereo = 0.0f;
    switch (eye) {
    case 1:
        stereo = cm->sStereo;
        break;
    case 2:
        stereo = -cm->sStereo;
        break;
    }
    QW axis = cm->mat.row[1];
    QW origin = cm->mat.row[3];
    QW position = ScaleAddX(origin, axis, VectorHolderFromFloat(stereo).m_q);
    __as__6VECTORG9VU_VECTOR(&view->row[3], position);
    const MATRIX4 *rotation = &cm->mat;
    view->row[0] = rotation->row[0];
    view->row[1] = rotation->row[1];
    view->row[2] = rotation->row[2];
    view->mat[1][3] = 0.0f;
    view->mat[2][3] = 0.0f;
    view->mat[0][3] = 0.0f;
    view->mat[3][3] = 1.0f;
    CombineEyeLookAtProj(view, proj != 0 ? proj : &cm->matProj, out);
}
