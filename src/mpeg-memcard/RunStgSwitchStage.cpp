// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "sw.h"
#include "stgswitch.h"
#include "expl.h"
struct DIFFICULTY;
struct CM;

/* the STGENTK actions that happen only on a stage's first hit, and those that act on an object found by oid */
#define GRFSTGENTK_FIRST_HIT_ONLY 0x3F

extern "C" {
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
struct SO;
void func_001F6978(SO *pso, int oid);
struct SO;
void func_001F69F8(SO *pso, s32 oid);
struct SO;
void func_001F6AC8(SO *pso, int alo);
struct SO;
void func_001F6B48(SO *pso, int alo);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void JoltCm(CM *pcm, int nJolt);
void StartPadRecordPattern(JOY *joy, s32 rumk, f32 duration);
s128 PosLoWorld(LO *plo);
void OnDifficultyBreak(DIFFICULTY *pdiff, QW pos, int cprize, int dPrize, void *pso);
void ApplyTaskStateRequests(void *, int, int, void *);
extern SW B_003DD490;
extern CM B_002DDF40[];
extern JOY B_002DFC00[];
extern DIFFICULTY B_002DE578[];
extern char B_002DEB30[];

void RunStgSwitchStage(STGSWITCH *psw, STGNODE *pnode)
{
    LO *ploLast = 0;
    for (int index = 0; index < pnode->count; index++) {
        STGENT *ent = &pnode->aent[index];
        if ((psw->fPending > 0 || pnode->fForward <= 0) && ((GRFSTGENTK_FIRST_HIT_ONLY >> ent->kind) & 1))
            continue;
        LO *plo = 0;
        if ((GRFSTGENTK_OBJECT >> ent->kind) & 1) {
            plo = PloFindSwObject_thunk(&B_003DD490, 1, ent->arg, psw);
            if (plo == 0)
                continue;
        }
        switch (ent->kind) {
        case STGENTK_SelectObject:
            ploLast = plo;
            break;
        case STGENTK_AddObject: plo->Add(); break;
        case STGENTK_RemoveObject: plo->Remove(); break;
        case STGENTK_ShowGlob: func_001F6978(psw, ent->arg); break;
        case STGENTK_HideGlob: func_001F69F8(psw, ent->arg); break;
        case STGENTK_EnablePart: func_001F6AC8(psw, ent->arg); break;
        case STGENTK_DisablePart: func_001F6B48(psw, ent->arg); break;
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
                JoltCm(B_002DDF40, ent->arg);
            break;
        case STGENTK_RumblePad:
            if (psw->grfFx & GRFSTGFX_Rumble)
                StartPadRecordPattern(B_002DFC00, ent->arg, 0.3f);
            break;
        case STGENTK_DifficultyBreak:
            if (psw->grfFx & GRFSTGFX_Break) {
                QW pos;
                if (ploLast)
                    pos = PosLoWorld(ploLast);
                else
                    pos = PosLoWorld(psw);
                OnDifficultyBreak(B_002DE578, pos, ent->arg, -100, psw);
            }
            break;
        case STGENTK_SpliceEvent: {
            void *apv[1];
            apv[0] = &ent->arg;
            psw->HandleSpliceEvent(4, 0, 1, (sptr)apv, 0);
            break;
        }
        case STGENTK_TaskStates:
            ApplyTaskStateRequests(B_002DEB30, 1, ent->arg, psw);
            break;
        }
    }
}
}
