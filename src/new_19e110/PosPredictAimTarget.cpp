// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "lo.h"
#include "xf.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
/* what a jump aims at: an object with its target interface, or a fixed position under a fixed transform */
struct AIMTARGET {
    /* 0x00 */ LO *plo;
    /* 0x04 */ TGTDEF *ptgtdef;
    /* 0x08 */ XF **ppxfFixed;
    u8 unknown_0xC[0x4];
    /* 0x10 */ QW pos;
};
extern "C" {
QW ConvertXfPos(XF *, XF *, QW);
void PredictXfTransform(void *pxfFirst, void *pxfLast, float dt, float *pmat, float *pmatRate);

/* The aim point dt from now, carried along its transform; without a target interface it is taken relative to the player */
QW PosPredictAimTarget(JT *pjt, AIMTARGET *paim, float dt)
{
    struct { QW aim; MATRIX4 mat; } frame;
    QW posLocal;
    XF *pxf;
    if (paim->ptgtdef != 0) {
        paim->ptgtdef->GetIndicatorPos(pjt, &frame.aim, 0, *(float *)&paim->pos);
        pxf = (XF *)paim->plo->Slot32(0);
        posLocal = ConvertXfPos(0, pxf, frame.aim);
    } else {
        pxf = 0;
        if (paim->ppxfFixed != 0)
            pxf = *paim->ppxfFixed;
        posLocal = paim->pos;
    }
    QW posWorld;
    if (pxf != 0 && dt > 0.0f) {
        PredictXfTransform(pxf, 0, dt, (float *)&frame.mat, 0);
        posWorld = TransformPoint(posLocal, frame.mat.row[0], frame.mat.row[1], frame.mat.row[2], frame.mat.row[3]);
    } else {
        posWorld = VectorFromQuad(ConvertXfPos(pxf, 0, posLocal));
    }
    if (paim->ptgtdef == 0)
        posWorld = VectorSub(posWorld, pjt->posLocal);
    return GeneralFromVector(posWorld);
}
}
