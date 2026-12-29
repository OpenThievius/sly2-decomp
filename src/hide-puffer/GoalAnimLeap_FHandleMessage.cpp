// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "sw.h"
#include "asegmsg.h"
#include "expl.h"
#include "asega.h"
/* message 0xC (a hit): the hit's flags and strength */
struct MSGHIT {
    u8 unknown_0x0[0xC];
    /* 0xC */ s32 grfHit;
    /* 0x10 */ s32 cHit;
    u8 unknown_0x14[0x30];
    /* 0x44 */ s32 grfHitFx;
};
extern "C" int g_aoidLeapLabel[];
extern "C" int g_aoidLeapExpl[];
struct ANIMEVENTMSG;
extern "C" int GoalAnim_FHandleMessage(GOALANIM *goal, int message, ANIMEVENTMSG *data);
struct ASEGA;
struct ANIMREF;
extern "C" ASEGA *PasegaFromAnimref(ANIMREF *pref);
struct ANIMREF;
extern "C" int FDoneAnimref(ANIMREF *ref);
struct ANIMREF;
extern "C" void StopAnimref(ANIMREF *ref);
extern "C" void StartAnimref(void *, void *, unsigned, float);
extern "C" ASEGEVENT *PeaFindAsegLabel(ASEG *, int);
extern "C" void SeekAsega(ASEGA *pasega, int seek, float dtLocal, float svtLocal);
extern "C" void GoalAnimLeap_SetState(GOALGRAB *, int);
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" HITFX *PhitfxSpawn(HITFXDEF *pdef, QW pos, LO *ploTarget);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern SW g_sw;
extern "C" int GoalAnimLeap_FHandleMessage(GOALGRAB *pgoal, int message, void *pargs)
{
    int chit, ilabel, total;
    float seek;
    EXPL *pexpl;
    if (GoalAnim_FHandleMessage(pgoal, message, (ANIMEVENTMSG *)pargs))
        return 1;
    switch (message) {
    case 9:
        if (pgoal->panimref == 0)
            return 0;
        if (PasegaFromAnimref(pgoal->panimref) != ((ASEGMSG *)pargs)->pasega)
            return 0;
        if (((ASEGMSG *)pargs)->event == 0x3D) {
            pgoal->chit = 0;
            goto notHandled;
        }
        return 0;
    case 0xC:
        break;
    default:
        return 0;
    }
    if (((MSGHIT *)pargs)->grfHit != 0x200000)
        return 0;
    if ((((MSGHIT *)pargs)->grfHitFx & 8) == 0)
        return 0;
    if (pgoal->phase == 0)
        return 0;
    if (FDoneAnimref(pgoal->panimref)) {
        StopAnimref(pgoal->panimref);
        StartAnimref(pgoal->panimref, pgoal->pstep, pgoal->panimref->grf | 1, 0.0f);
    }
    chit = pgoal->chit + 1;
    pgoal->chit = chit;
    seek = 0.0f;
    ilabel = 4;
    if (chit < 4)
        ilabel = chit;
    for (; ilabel > 0; ilabel--) {
        ASEGEVENT *plabel = PeaFindAsegLabel((ASEG *)pgoal->panimref->pdata, g_aoidLeapLabel[ilabel]);
        if (plabel) {
            seek = plabel->tLocal;
            break;
        }
    }
    SeekAsega((ASEGA *)pgoal->panimref->pinst, 0, seek, 1.0f);
    GoalAnimLeap_SetState(pgoal, 0);
    pexpl = (EXPL *)PloFindSwObject_thunk(&g_sw, 5, g_aoidLeapExpl[ilabel], 0);
    if (pexpl) {
        EXPLSO explso;
        memset(&explso, 0, sizeof(explso));
        explso.grfexpl = 5;
        explso.pos = PosLoWorld(pgoal->pstep);
        pexpl->ExplodeExplso(&explso);
    }
    total = ((STEPGUARD *)pgoal->pstep)->field_0x33C + ((MSGHIT *)pargs)->cHit;
    ((STEPGUARD *)pgoal->pstep)->field_0x33C = total > 4 ? total : 5;
    PhitfxSpawn((HITFXDEF *)g_sw.field_0x4028, PosLoWorld(pgoal->pstep), pgoal->pstep);
    return 1;
notHandled:
    return 0;
}
