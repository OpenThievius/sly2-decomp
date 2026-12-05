// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "types.h"

extern "C" {
void GetPathPosFromS(void *ppath, float sAlong, QW *pos, int unused);
QW ConvertXfPos(void *pxf, int index, QW pos);
}

struct LASER_END {
    s32 oid;
    s32 kind;
    u8 unknown_0x8[8];
    QW pos;
    u8 unknown_0x20[0x80];
};

struct LASER_BEAM {
    LASER_END aend[2];
};

struct LASER {
    u8 unknown_0x0[0x60];
    void *pxfRoot;
};

void GetLaserBeamPoints(LASER *plaser, LASER_BEAM *pbeam, QW *apos, float *psLength)
{
    for (unsigned iend = 0; iend < 2; iend++) {
        LASER_END *pend = &pbeam->aend[iend];
        switch (pend->kind) {
        case 0:
            apos[iend] = ConvertXfPos(plaser->pxfRoot, 0, pend->pos);
            break;
        case 1:
            GetPathPosFromS(*(void **)&pend->pos, *(float *)((u8 *)pend + 0x14), &apos[iend], 0);
            break;
        }
    }
    if (psLength != 0) {
        QW pointStart = apos[0];
        QW pointEnd = apos[1];
        *(u32 *)psLength = VectorWordX(SqrtX(SquaredLength(VectorSub(pointEnd, pointStart))));
    }
}
