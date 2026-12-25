// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "cm.h"
#include "cref.h"

extern "C" CRef *ConstructScriptValueVectorByValue(CRef *, QW);

static inline QW TransformPosition(const MATRIX4 *pmat, QW pos)
{
    return TransformPoint(pos, pmat->row[0], pmat->row[1], pmat->row[2], pmat->row[3]);
}

/* the centre of the camera's near clip plane, in world space */
extern "C" CRef *RefOpNearClipCenter(CRef *prefReturn)
{
    VECTOR posLocal; /* retail stores the camera-space point and never reads it back */
    *(QW *)&posLocal = VectorFromFloats3(B_002DDF40.sNearClip, 0.0f, 0.0f);
    ConstructScriptValueVectorByValue(prefReturn, TransformPosition(&B_002DDF40.mat, *(QW *)&posLocal));
    return prefReturn;
}
