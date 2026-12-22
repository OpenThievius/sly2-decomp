// SPDX-License-Identifier: GPL-3.0-or-later
#include "cm.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct OBSERVE {
    u8 unknown_0x0[0x80];
    float sRadiusXy;   /* 0x80 */
    int fCheckInner;   /* 0x84 */
    int fCheckRadius;  /* 0x88 */
    int fCheckLine;    /* 0x8C */
};

extern CM B_002DDF40;
extern "C" const float RO_002BE5B8, RO_002BE5BC, RO_002BE5C0, RO_002BE5C4, RO_002BE5C8;
extern "C" QW ConvertCmWorldToScreen(CM *, QW);
extern "C" int FInScreenBox(QW, float);
extern "C" int PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, int, int);

// steer-ok: the camera pointer is a parameter, so its row offset stays in the load (cse folds it into the address when written inline)
static inline VECTOR *PposCm(CM *pcm)
{
    return (VECTOR *)&pcm->mat.row[3];
}
extern "C" int func_00173768(OBSERVE *self, QW pos, int cpso, int apso, float radius)
{
    union {
        QW q;
        VECTOR v;
    } target;
    QW camPos;
    *(VECTOR *)&camPos = *PposCm(&B_002DDF40);
    QW diff = VectorSubByReference(pos, camPos);
    if (radius * RO_002BE5B8 < LaneX(SqrtX(DotProductByReference(diff, diff))))
        return 0;
    QW screen = ConvertCmWorldToScreen(&B_002DDF40, pos);
    float depth = LaneZInGeneralRegister(screen);
    if (depth < RO_002BE5BC)
        return 0;
    if (FInScreenBox(screen, RO_002BE5C0) == 0)
        return 0;
    if (self->fCheckInner != 0 && FInScreenBox(screen, RO_002BE5C4) == 0)
        return 1;
    if (self->fCheckRadius != 0) {
        int fOutside = self->sRadiusXy < LaneX(SqrtX(SquaredLengthXy(diff)));
        if (fOutside)
            return 2;
    }
    if (self->fCheckLine != 0) {
        target.q = pos;
        target.v.z += RO_002BE5C8;
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, camPos, target.q, cpso, apso, 0) != 0)
            return 3;
    }
    return 0;
}
