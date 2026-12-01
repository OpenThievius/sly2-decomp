// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "lo.h"
#include "xf.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
/* the aim record func_0019F3F8 reads (the jump code passes the address at 0x1D0 of its state): an object, a target interface, a fixed
   transform and a fixed position (one reader, so a local struct) */
struct AIMTARGET {
    /* 0x00 */ LO *plo;
    /* 0x04 */ TGTDEF *ptgtdef;
    /* 0x08 */ XF **ppxfFixed;
    u8 unknown_0xC[0x4];
    /* 0x10 */ QW pos;
};
extern "C" {
QW ConvertXfPos(XF *, XF *, QW);
void PredictXfTransform(XF *, XF *, MATRIX4 *, int, float);

QW func_0019F3F8(JT *pjt, AIMTARGET *paim, float dt)
{
    struct { QW aim; MATRIX4 mat; QW local; } frame;
    XF *pxf;
    if (paim->ptgtdef != 0) {
        paim->ptgtdef->GetIndicatorPos(pjt, &frame.aim, 0, *(float *)&paim->pos);
        pxf = (XF *)paim->plo->Slot32(0);
        frame.local = ConvertXfPos(0, pxf, frame.aim);
    } else {
        pxf = 0;
        if (paim->ppxfFixed != 0)
            pxf = *paim->ppxfFixed;
        frame.local = paim->pos;
    }
    QW posWorld;
    if (pxf != 0 && dt > 0.0f) {
        PredictXfTransform(pxf, 0, &frame.mat, 0, dt);
        posWorld = TransformPoint(frame.local, frame.mat.row[0], frame.mat.row[1], frame.mat.row[2], frame.mat.row[3]);
    } else {
        posWorld = VectorFromQuad(ConvertXfPos(pxf, 0, frame.local));
    }
    if (paim->ptgtdef == 0)
        posWorld = VectorSub(posWorld, pjt->posLocal);
    return GeneralFromVector(posWorld);
}
}
