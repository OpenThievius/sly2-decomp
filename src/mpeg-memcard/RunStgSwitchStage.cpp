// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "sw.h"
#include "stgswitch.h"
#include "expl.h"
#include "types.h"
struct DIFFICULTY;
struct CM;

/* the STGENTK actions that happen only on a stage's first hit, and those that act on an object found by oid */
#define GRFSTGENTK_FIRST_HIT_ONLY 0x3F

extern "C" {
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
struct SO;
void ShowAloGlob(SO *pso, int oid);
struct SO;
void HideAloGlob(SO *pso, s32 oid);
struct SO;
void EnableAloPart(SO *pso, int alo);
struct SO;
void DisableAloPart(SO *pso, int alo);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void JoltCm(CM *pcm, int nJolt);
void StartPadRecordPattern(JOY *joy, s32 rumk, f32 duration);
s128 PosLoWorld(LO *plo);
void OnDifficultyBreak(DIFFICULTY *pdiff, QW pos, int cprize, int dPrize, SO *pso);
void ApplyTaskStateRequests(void *unused, s32 crequest, struct TASKSTATEREQUEST *arequest, struct LO *ploContext);
extern SW g_sw;
extern CM g_cm[];
extern JOY g_joy[];
extern DIFFICULTY g_difficulty[];
extern char g_jobmgr[];

void RunStgSwitchStage(STGSWITCH *psw, STGNODE *pnode)
{
    LO *ploLast = 0;
    for (int index = 0; index < pnode->count; index++) {
        STGENT *ent = &pnode->aent[index];
        if ((psw->fPending > 0 || pnode->fForward <= 0) && ((GRFSTGENTK_FIRST_HIT_ONLY >> ent->kind) & 1))
            continue;
        LO *plo = 0;
        if ((GRFSTGENTK_OBJECT >> ent->kind) & 1) {
            plo = PloFindSwObject_thunk(&g_sw, 1, ent->arg, psw);
            if (plo == 0)
                continue;
        }
        switch (ent->kind) {
        case STGENTK_SelectObject:
            ploLast = plo;
            break;
        case STGENTK_AddObject: plo->Add(); break;
        case STGENTK_RemoveObject: plo->Remove(); break;
        case STGENTK_ShowGlob: ShowAloGlob(psw, ent->arg); break;
        case STGENTK_HideGlob: HideAloGlob(psw, ent->arg); break;
        case STGENTK_EnablePart: EnableAloPart(psw, ent->arg); break;
        case STGENTK_DisablePart: DisableAloPart(psw, ent->arg); break;
        case STGENTK_ExplodeObject:
            if (FIsBasicDerivedFrom(plo, 0x1E)) {
                EXPLSO explso;
                explso.grfexpl = 1;
                explso.palo = (ALO *)(ploLast ? ploLast : plo);
                ((EXPL *)plo)->ExplodeExplso(&explso);
            }
            break;
        case STGENTK_JoltCamera:
            if (psw->grfFx & GRFSTGFX_Jolt)
                JoltCm(g_cm, ent->arg);
            break;
        case STGENTK_RumblePad:
            if (psw->grfFx & GRFSTGFX_Rumble)
                StartPadRecordPattern(g_joy, ent->arg, 0.3f);
            break;
        case STGENTK_DifficultyBreak:
            if (psw->grfFx & GRFSTGFX_Break) {
                QW pos;
                if (ploLast)
                    pos = PosLoWorld(ploLast);
                else
                    pos = PosLoWorld(psw);
                OnDifficultyBreak(g_difficulty, pos, ent->arg, -100, psw);
            }
            break;
        case STGENTK_SpliceEvent: {
            void *apv[1];
            apv[0] = &ent->arg;
            psw->HandleSpliceEvent(4, 0, 1, (sptr)apv, 0);
            break;
        }
        case STGENTK_TaskStates:
            ApplyTaskStateRequests(g_jobmgr, 1, (struct TASKSTATEREQUEST *)ent->arg, psw);
            break;
        }
    }
}
}
