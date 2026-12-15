// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "clock.h"
#include "geom.h"
#include "matrix3q.h"
#include "oxa.h"
#include "sw.h"
#include "vu0inline.h"

extern SW B_003DD490;
void SleepXf(ALO *, XF *);
extern "C" {
VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *, QW);
void LoadRotateMatrix(MATRIX3Q *, QW);
void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);
void func_001F38A8(GEOM *);
void func_001F3900(SO *);
void func_001F4D50(SO *);
}

extern "C" void SleepSo(SO *pso)
{
    XF *linear = pso->pxfLinear;
    XF *angular = pso->pxfAngular;
    VECTOR *linearVel = (VECTOR *)&linear->vel;
    VECTOR *angularVel = (VECTOR *)&angular->vel;
    SleepXf((ALO *)pso, linear);
    SleepXf((ALO *)pso, angular);

    QW scale = VectorHolderFromFloat(g_2dded0.dt * -0.5f).m_q;
    QW position = ScaleAddX(linear->mat.row[3], *(QW *)linearVel, scale);
    __as__6VECTORG9VU_VECTOR((VECTOR *)&linear->mat.row[3], position);
    linear->mat.mat[3][3] = 1.0f;
    linear->generation = ++B_003DD490.generation;
    linearVel->y = 0.0f;
    linearVel->z = 0.0f;
    linearVel->x = 0.0f;

    QW angularScale = VectorHolderFromFloat(g_2dded0.dt * -0.5f).m_q;
    MATRIX3Q rotation;
    LoadRotateMatrix(&rotation, VectorScaleX(*(QW *)angularVel, angularScale));
    MATRIX3Q rotated;
    rotated.row[0] = TransformVector(angular->mat.row[0], rotation.row[0], rotation.row[1], rotation.row[2]);
    rotated.row[1] = TransformVector(angular->mat.row[1], rotation.row[0], rotation.row[1], rotation.row[2]);
    rotated.row[2] = TransformVector(angular->mat.row[2], rotation.row[0], rotation.row[1], rotation.row[2]);
    NormalizeRotateMatrix3__FP7MATRIX3(&rotated);
    angular->mat.row[0] = rotated.row[0];
    angular->mat.row[1] = rotated.row[1];
    angular->mat.row[2] = rotated.row[2];
    angular->mat.mat[1][3] = 0.0f;
    angular->mat.mat[2][3] = 0.0f;
    angular->mat.mat[0][3] = 0.0f;
    angular->generation = ++B_003DD490.generation;
    angularVel->y = 0.0f;
    angularVel->z = 0.0f;
    angularVel->x = 0.0f;
    pso->UpdateXfWorldHierarchy();
    func_001F3900(pso);
    OXA *oxa = pso->poxa;
    if (oxa) {
        GEOM *geom = (GEOM *)oxa->dlGeom.head;
        while (geom) {
            if (!(geom->grf & (1UL << 50)))
                func_001F38A8(geom);
            geom = geom->pgeomNext;
        }
    }
    func_001F4D50(pso);
}
