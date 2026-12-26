// SPDX-License-Identifier: GPL-3.0-or-later
#include "joy.h"
#include "matrix3q.h"
#ifndef __mips__
#include "cm.h" /* host: the camera manager's matrix is read as a member */
#endif

struct TARGET {
    char field0[0x154];
    int field154;
};

struct VJOY {
    char field0[0x10];
    float field10;
    float field14;
    float field18;
    float field1C;
    float field20;
    float field24;
    float field28;
    float field2C;
    int field30;
    char field34[0x40 - 0x34];
    MATRIX3Q matrix;
    float field70;
    float field74;
    int field78;
    TARGET *field7C;
    int field80;
};

extern "C" {
extern int g_2dfbc0;
extern JOY B_002DFC00;
extern JOY B_002E0D00;
#ifdef __mips__
extern MATRIX3Q g_2ddfa0;
#else
#define g_2ddfa0 (*(MATRIX3Q *)&B_002DDF40.mat)
#endif
void ResetVjoy(VJOY *pvjoy);
MATRIX3Q LoadRotateMatrixPanTilt(float pan, float tilt);
void DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1(MATRIX3Q *pmat, float *ppan, float *ptilt);
void UpdateVjoyStick(float pan, VJOY *pvjoy, float *px, float *py, float *pdx, float *pdy, float *pout);
void UpdateVjoyPressTimes(VJOY *pvjoy);
}

// Choices: LoadRotateMatrixPanTilt returns the matrix by value (retail copies into the hidden pointer in $a0 and returns it), as MATRIX3Q,
// whose copy is lq/sq where MATRIX3's is a memcpy; `pan = tilt = 0.0f` gives retail's store order.
extern "C" void UpdateVjoy(VJOY *pvjoy)
{
    float pan;
    float tilt;

    pan = tilt = 0.0f;

    switch (pvjoy->field80) {
    case 0:
        ResetVjoy(pvjoy);
        break;
    case 1: {
        JOY *pconfig = (g_2dfbc0 & 2) ? &B_002DFC00 : &B_002E0D00;
        pvjoy->field10 = pconfig->xStick;
        pvjoy->field14 = pconfig->yStick;
        pvjoy->field20 = pconfig->xStickRight;
        pvjoy->field24 = pconfig->yStickRight;
        pvjoy->field30 = (pconfig->grfbtnLatest & ~pconfig->grfbtnHeld) | pvjoy->field7C->field154;
        DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1(&g_2ddfa0, &pan, &tilt);
        break;
    }
    }
    pvjoy->matrix = LoadRotateMatrixPanTilt(pan, tilt);
    UpdateVjoyStick(pan, pvjoy, &pvjoy->field10, &pvjoy->field14, &pvjoy->field18, &pvjoy->field1C, &pvjoy->field70);
    UpdateVjoyStick(pan, pvjoy, &pvjoy->field20, &pvjoy->field24, &pvjoy->field28, &pvjoy->field2C, &pvjoy->field74);
    UpdateVjoyPressTimes(pvjoy);
}
