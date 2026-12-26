// SPDX-License-Identifier: GPL-3.0-or-later
#include "joy.h"
#include "matrix3q.h"
#include "po.h"
#ifndef __mips__
#include "cm.h" /* host: the camera manager's matrix is read as a member */
#endif

extern "C" {
extern int g_2dfbc0;
extern JOY B_002DFC00;
extern JOY B_002E0D00;
#ifdef __mips__
extern MATRIX3Q g_2ddfa0;
#else
#define g_2ddfa0 (*(MATRIX3Q *)&B_002DDF40.mat)
#endif
void ResetVjoy(JOY *pvjoy);
MATRIX3Q LoadRotateMatrixPanTilt(float pan, float tilt);
void DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1(MATRIX3Q *pmat, float *ppan, float *ptilt);
void UpdateVjoyStick(float pan, JOY *pvjoy, float *px, float *py, float *pdx, float *pdy, float *pout);
void UpdateVjoyPressTimes(JOY *pvjoy);
}

// Choices: LoadRotateMatrixPanTilt returns the matrix by value (retail copies into the hidden pointer in $a0 and returns it), as MATRIX3Q,
// whose copy is lq/sq where MATRIX3's is a memcpy; `pan = tilt = 0.0f` gives retail's store order.
extern "C" void UpdateVjoy(JOY *pvjoy)
{
    float pan;
    float tilt;

    pan = tilt = 0.0f;

    switch (pvjoy->vjoym) {
    case 0:
        ResetVjoy(pvjoy);
        break;
    case 1: {
        JOY *pconfig = (g_2dfbc0 & 2) ? &B_002DFC00 : &B_002E0D00;
        pvjoy->xLeft = pconfig->xStick;
        pvjoy->yLeft = pconfig->yStick;
        pvjoy->field_0x20 = pconfig->xStickRight;
        pvjoy->field_0x24 = pconfig->yStickRight;
        pvjoy->grfbtn = (pconfig->grfbtnLatest & ~pconfig->grfbtnHeld) | ((PO *)pvjoy->field_0x7C)->grfbtnForced;
        DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1(&g_2ddfa0, &pan, &tilt);
        break;
    }
    }
    *(MATRIX3Q *)pvjoy->mat = LoadRotateMatrixPanTilt(pan, tilt);
    UpdateVjoyStick(pan, pvjoy, &pvjoy->xLeft, &pvjoy->yLeft, &pvjoy->radStick, &pvjoy->uStick, &pvjoy->field_0x70);
    UpdateVjoyStick(pan, pvjoy, &pvjoy->field_0x20, &pvjoy->field_0x24, &pvjoy->field_0x28, &pvjoy->field_0x2C, &pvjoy->field_0x74);
    UpdateVjoyPressTimes(pvjoy);
}
