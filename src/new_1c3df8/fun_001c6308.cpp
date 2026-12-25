// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "rip.h"
#include "cm.h"
#include "sw.h"
#include "clock.h"
#include "vu0inline.h"
struct DPSPOT : SO {
    u8 unknown_0x150[0x50];
    f32 chance;
    u8 unknown_0x1A4[0x4];
    SO *ptarget;
    u8 unknown_0x1AC[0x4];
    SO *psoA;
    u8 unknown_0x1B4[0x4];
    SO *psoB;
    s32 flag;
    f32 tLast;
};
struct RIPSPOT : RIP {
    SO *pso;
};
extern "C" {
float GRandInRange(float, float);
RIP *CreateEffect(SW *, int, void *);
QW PosLoWorld(void *);
QW bevy_camera_follow_track_heading_weight(DPSPOT *, int, QW);
extern SW B_003DD490;
extern CM B_002DDF40;
extern const QW D_002C0D80;
extern const float D_FLT_002C0D90;
}
extern "C" void func_001C6308(DPSPOT *pdp)
{
    if (pdp->ptarget == 0)
        return;
    if (pdp->chance <= 0.0f)
        return;
    float zero = 0.0f;
    int flag = 1;
    QW heading = bevy_camera_follow_track_heading_weight(pdp, 0, D_002C0D80);
    CM *pcm = &B_002DDF40;
    if (LaneXMoved(DotProduct(heading, pcm->mat.row[1])) < zero) {
    } else
        flag = 0;
    if (flag != pdp->flag) {
        float roll = GRandInRange(zero, 1.0f);
        if (roll < pdp->chance) {
            if (g_2dded0.t - pdp->tLast > D_FLT_002C0D90) {
                SO *pso;
                if (LaneXMoved(DotProduct(heading, pcm->mat.row[0])) < zero)
                    pso = pdp->psoA;
                else
                    pso = pdp->psoB;
                if (pso != 0) {
                    RIPSPOT *prip = (RIPSPOT *)CreateEffect(&B_003DD490, 4, 0);
                    if (prip != 0) {
                        pdp->tLast = g_2dded0.t;
                        float one = 1.0f;
                        prip->Slot1(PosLoWorld(pso), one, 0);
                        prip->palo = (ALO *)pdp->ptarget;
                        prip->pso = pso;
                        QW vel = pdp->pxfAngular->vel;
                        float z = ((float *)&vel)[2];
                        float magnitude = z < 0.0f ? -z : z;
                        float divisor = magnitude > one ? magnitude : one;
                        prip->dtLifetime = 1.5f / divisor;
                    }
                }
            }
        }
        pdp->flag = flag;
    }
}
