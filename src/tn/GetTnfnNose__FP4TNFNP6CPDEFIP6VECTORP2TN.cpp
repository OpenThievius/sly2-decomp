// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "cm.h"
#include "tn.h"
#include "tnfn.h"

extern "C" void ComputeCameraZoneRailCoordinates(TN *tunnel, QW position, QW *localPosition, QW *direction);
void CalculateTnPos(TN *, VECTOR *, float, float, CLQ *, LM *, FTND, VECTOR *);

// The point the camera looks from its step at: between the focus and its adjusted position, and in a tunnel scaled toward the curve.
void GetTnfnNose(TNFN *step, CPDEFI *definition, VECTOR *nose, TN *tunnel)
{
    struct Frame { QW offset; CLQ curves[3]; QW direction; } frame;
    float adjusted = step->uAdjust;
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
        int fCylinder = tunnel->fCylinder; // the nose's offset is taken in plain coordinates, whatever the tunnel's shape
        tunnel->fCylinder = 0;
        ComputeCameraZoneRailCoordinates(tunnel, *(QW *)nose, &frame.offset, &frame.direction);
        CalculateTnPos(tunnel, (VECTOR *)&frame.offset, tunnel->sClosest, 0.0f, frame.curves, step->alm, FTND_FORWARD, nose);
        tunnel->fCylinder = fCylinder;
    }
}
