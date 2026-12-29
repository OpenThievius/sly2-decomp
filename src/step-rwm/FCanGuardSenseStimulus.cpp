// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "stackframe.h"
#include "hitfx.h"
struct VOLUME;
extern "C" {
struct SENSORENTRY;
struct SENSOR;
struct LO;
SENSORENTRY *PentryFindSensorLo(SENSOR *psensor, LO *plo);
struct LO;
s128 PosLoWorld(LO *plo);
int FHitFxCoversPos(HITFX *, QW);
int FVolumeContainsPoint(VOLUME *, QW);
void bevy_camera_follow_push_out(void *, QW, QW, void *, OXA *, int *, int *);
void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, int, int);
struct OXA;
struct GEOM;
s32 FFilterOxaBasic(OXA *poxaIgnore, GEOM *pgeom);
extern char g_sw[];
}
extern "C" int FCanGuardSenseStimulus(STEPGUARD *guard, HITFX *phitfx)
{
    if (FIsGuardSensing(guard) == 0) return 0;
    if (phitfx->level < guard->field_0xE68) return 0;
    if (phitfx->ploTarget != 0 && phitfx->ploTarget == guard) return 0;
    if (phitfx->level == 4) {
        LO *source = phitfx->source;
        void *entry = PentryFindSensorLo(guard->psensor, source);
        if (source != guard && entry == 0) return 0;
    }
    HITFXDEF *pdef = phitfx->pdef;
    QW posGuard = PosLoWorld(guard);
    int fSense = pdef->fSense;
    QW posHitfx = phitfx->pos;
    if (fSense != 0) {
        if (fSense != 1)
            return 0;
    } else {
        return FHitFxCoversPos(phitfx, PosLoWorld(guard));
    }
    LO *pvolume = (LO *)guard->psensor->pvolume;
    if (pvolume == 0) return 0;
    if (((pvolume->grfo >> 60) & 1) == 0) return 0;
    if (FVolumeContainsPoint((VOLUME *)pvolume, posHitfx) == 0) return 0;
    struct { char frame[4]; int cpso; int apso; } l;
    CStackFrame_Construct(&l);
    bevy_camera_follow_push_out(g_sw, posGuard, posHitfx, (void *)FFilterOxaBasic, guard->poxa, &l.cpso, &l.apso);
    if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posGuard, posHitfx, l.cpso, l.apso, 0) != 0) {
        CStackFrame_Destructor(&l, 2);
        return 0;
    }
    CStackFrame_Destructor(&l, 2);
    return 1;
}
