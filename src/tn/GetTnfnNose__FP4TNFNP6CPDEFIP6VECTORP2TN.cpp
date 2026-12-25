// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "cm.h"
#include "tn.h"

/* the camera step's words this function reads */
struct TNFN {
    u8 unknown_0x0[0x40];
    /* 0x40 */ char cameraLimits[0x20];
    /* 0x60 */ float adjustFraction; /* how far the nose moves from the focus to its adjusted position */
    u8 unknown_0x64[0xC];
    /* 0x70 */ float offsetScale[3]; /* how much of its offset in the tunnel's frame the nose keeps, per axis */
};
struct CLQ { float g0, g1, g2, g3; };
struct LM { float a, b; };
enum FTND { FTND_X, FTND_FORWARD };
extern "C" void ComputeCameraZoneRailCoordinates(TN *, QW, void *, void *);
void CalculateTnPos(TN *, VECTOR *, float, float, CLQ *, LM *, FTND, VECTOR *);

// The point the camera looks from its step at: between the focus and its adjusted position, and in a tunnel scaled toward the curve.
void GetTnfnNose(TNFN *step, CPDEFI *definition, VECTOR *nose, TN *tunnel)
{
    struct Frame { QW offset; CLQ curves[3]; QW direction; } frame;
    float adjusted = step->adjustFraction;
    float unadjusted = 1.0f - adjusted;
    QW adjustedScale = VectorFromFloat(adjusted);
    QW unadjustedScale = VectorFromFloat(unadjusted);
    frame.offset = unadjustedScale;
    *(QW *)nose = BlendX(unadjustedScale, definition->pos, adjustedScale, definition->posAdjust);
    frame.offset = adjustedScale;
    if (tunnel) {
        memset(frame.curves, 0, sizeof(frame.curves));
        frame.curves[0].g1 = step->offsetScale[0];
        frame.curves[1].g1 = step->offsetScale[1];
        frame.curves[2].g1 = step->offsetScale[2];
        int cylindrical = tunnel->field_0x120; // the offset is taken as cylindrical while it is set
        tunnel->field_0x120 = 0;
        ComputeCameraZoneRailCoordinates(tunnel, *(QW *)nose, &frame.offset, &frame.direction);
        CalculateTnPos(tunnel, (VECTOR *)&frame.offset, tunnel->sClosest, 0.0f, frame.curves, (LM *)step->cameraLimits, FTND_FORWARD, nose);
        tunnel->field_0x120 = cylindrical;
    }
}
