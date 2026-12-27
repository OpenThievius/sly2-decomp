// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "rip.h"
#include "cm.h"
#include "sw.h"
#include "clock.h"
#include "vu0inline.h"
#include "ripkinds.h"
#include "dprize.h"
extern "C" {
float GRandInRange(float, float);
RIP *CreateEffect(SW *world, int kind, RIPG *owner);
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
extern SW B_003DD490;
extern CM B_002DDF40;
extern const QW D_002C0D80;
extern const float D_FLT_002C0D90;
}
static inline float GMax(float a, float b)
{
    return a > b ? a : b;
}

// Makes the prize glint now and then: when the side of the camera its reference direction points to changes, with a chance of field_0x1A0
// and no sooner than D_FLT_002C0D90 after the last glint. The faster the prize spins about z, the shorter the glint
extern "C" void func_001C6308(DPRIZE *pdprize)
{
    if (pdprize->aoidploGlint[0].plo == 0)
        return;
    if (pdprize->field_0x1A0 <= 0.0f)
        return;
    QW heading = bevy_camera_follow_track_heading_weight(pdprize, 0, D_002C0D80);
    CM *pcm = &B_002DDF40;
    int fSide = LaneXMoved(DotProduct(heading, pcm->mat.row[1])) < 0.0f;
    if (fSide != pdprize->fGlintSide) {
        if (GRandInRange(0.0f, 1.0f) < pdprize->field_0x1A0) {
            if (g_2dded0.t - pdprize->tGlint > D_FLT_002C0D90) {
                SO *pso;
                if (LaneXMoved(DotProduct(heading, pcm->mat.row[0])) < 0.0f)
                    pso = (SO *)pdprize->aoidploGlint[1].plo;
                else
                    pso = (SO *)pdprize->aoidploGlint[2].plo;
                if (pso != 0) {
                    GLINT *prip = (GLINT *)CreateEffect(&B_003DD490, RIPKIND_FACING, 0);
                    if (prip != 0) {
                        pdprize->tGlint = g_2dded0.t;
                        prip->Slot1(PosLoWorld(pso), 1.0f, 0);
                        prip->palo = (ALO *)pdprize->aoidploGlint[0].plo;
                        prip->host = pso;
                        QW vel = pdprize->pxfAngular->vel;
                        float speed = __builtin_fabsf(((VECTOR *)&vel)->z);
                        prip->dtLifetime = 1.5f / GMax(speed, 1.0f);
                    }
                }
            }
        }
        pdprize->fGlintSide = fSide;
    }
}
