// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "new_14d1d0_api.h"
struct JOBMGR;
extern "C" void PrimeSlotheap(SLOTHEAP *);
extern "C" void CreateSwFade(SW *);
extern "C" void InitSwRtbRoot(SW *);
extern "C" void ClearSwRootFrameFlag(SW *);
extern "C" void InitCloneSets(SW *);
extern "C" void InitSwHudBlots(SW *);
extern "C" void InitSwHitFxParms(SW *);
extern "C" void EnsureSwDefaultLight(struct SW *psw);
extern "C" void PostSwPzgraphLoad(SW *);
extern "C" void func_00210940(SW *);
extern "C" void FindTargetIndicatorTemplate(SW *);
extern "C" void ShutdownSplice__Fv(void *);
extern "C" void BuildPzgraphAdjacency(PZGRAPH *);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern "C" char g_gc[], g_cm[], g_jobmgr[];
extern "C" void PostSwLoad(SW *sw)
{
    PrimeSlotheap(&sw->slotheapRipg);
    PrimeSlotheap(&sw->slotheapRip);
    PrimeSlotheap(&sw->slotheapBlipg);
    PrimeSlotheap(&sw->slotheapBlip);
    CreateSwFade(sw);
    InitSwRtbRoot(sw);
    ClearSwRootFrameFlag(sw);
    InitCloneSets(sw);
    InitSwHudBlots(sw);
    InitSwHitFxParms(sw);
    EnsureSwDefaultLight(sw);
    PostSwPzgraphLoad(sw);
    func_00210940(sw);
    FindTargetIndicatorTemplate(sw);
    ShutdownSplice__Fv(g_gc);
    for (;;) {
        UpdateSwCallbacks(sw);
        if (sw->pploPostLoadEnd == sw->pploPostLoadBegin)
            break;
        for (LO **pplo = sw->pploPostLoadBegin; pplo < sw->pploPostLoadEnd;) {
            LO *plo = *pplo++;
            plo->PostLoad();
        }
        sw->pploPostLoadEnd = sw->pploPostLoadBegin;
    }
    sw->pploPostLoadEnd = 0;
    sw->pploPostLoadBegin = 0;
    sw->aoptset = 0;
    sw->adcb = 0;
    BuildPzgraphAdjacency(sw->ppzgraph);
    func_0014D470(g_cm);
    bevy_camera_follow_activity((JOBMGR *)g_jobmgr, 4, 0);
}
