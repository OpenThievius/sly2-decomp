// SPDX-License-Identifier: GPL-3.0-or-later
// Pull the camera's goal back along the view and, while the carried object is being thrown, aim from the goal at its anchor.
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorops.h"
#include "carrythrow.h"
/* what the camera policy hands over: the goal position and the vector from it to what it looks at */
struct CAMGOAL { QW unknown_0x0; QW pos; QW reach; };
extern float g_2c4108;
extern float g_2c410c;
extern MATRIX4 g_2ddfa0;
extern QW g_2a2dd0;
/* a quadword and the vector it holds */
union VU_SCALE { QW q; VECTOR v; };

/* *presult = `vector` made `sLength` long; `fallback` stands for its direction when it is shorter than 0.0001 */
static inline void ScaleToLength(QW *presult, const float &sLength, QW vector, const QW &fallback)
{
    VU_SCALE stored;
    QW scale = stored.q = VectorFromMemory(sLength);
    QW length = SqrtX(SquaredLength(vector));
    QW substitute = fallback;
    if (LaneX(length) < 0.0001f)
        length = substitute;
    else
        length = ScaleByReciprocalX(vector, length);
    *presult = VectorScaleX(length, scale);
}

extern "C" void CarryThrow_AdjustCameraGoal(CARRYTHROW *pcarry, CAMGOAL *pcam)
{
    float back = g_2c4108;
    pcam->pos = ScaleAddX(pcam->pos, g_2ddfa0.row[1], VectorHolderFromFloat(back).m_q);
    int state = pcarry->state;
    if (state < 7) {
        if (state < 4)
            return;
        VECTORMEM offset;
        offset = ScaleAddTwoX(pcarry->cameraAnchor.q, pcam->pos, ScaleFromFloat(-1.0f), g_2ddfa0.row[1], ScaleFromFloat(-back));
        offset.ag[2] = 0.0f;
        ScaleToLength(&pcam->reach, g_2c410c, offset, g_2a2dd0);
    }
}
