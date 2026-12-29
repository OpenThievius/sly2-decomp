/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goal.h"
#include "goals.h"
#include "jt.h"
#include "joy.h"
#include "goalstack.h"

extern "C" {
struct STEP;
void UpdateStep(STEP *pstep);
void UpdateJtGadgets(JT *pjt);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
void ShowJtEpisodeBlots(JT *pjt);
struct JTVJOY;
void UpdateJtVjoyWarp(JTVJOY *self);
s32 FJtVjoyWarping(JTVJOY *self);
struct SEQNODE;
void UpdateSeqnodeVjoy(SEQNODE *pseqnode, JOY *pvjoy);
void UpdateJtFocus(JT *pjt);
void UpdateJtWater(JT *pjt);
void func_00140750(JT *pjt);
void UpdateJtLookRig(JT *pjt);
struct ASEGA;
s32 FAsegaGone(ASEGA *asega);
void ReleaseAsegaHandle(ASEGA **ppasega);
int FActiveCplcy(void *pcplcy);
s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
void ClearPadPressedBits(JOY *pjoyGlobal, int grfbtn);
struct GADGETMENU;
void GadgetMenu_Open(GADGETMENU *menu);
extern char B_002DE2E0;
extern JOY g_joy;
extern char g_gadgetmenu;
}

extern "C" void UpdateJt(JT *pjt, float dt)
{
    UpdateStep((STEP *)pjt);
    UpdateJtGadgets(pjt);
    if (FButtonPressedWithin(pjt->pjoy, 0x200, 0.0f))
        ShowJtEpisodeBlots(pjt);
    if (pjt->zapState == -1) {
        void *pvVjoy = pjt->PvVjoy();
        UpdateJtVjoyWarp((JTVJOY *)pvVjoy);
        if (!FJtVjoyWarping((JTVJOY *)pvVjoy)) {
            GOALSTACK *pgoalstack = pjt->pgoalstack();
            int cgoal = pgoalstack->count;
            if (cgoal > 0) {
                pgoalstack->apgoal[cgoal - 1]->FillVjoy(pjt->pjoy);
            } else {
                void *pseqnode = pjt->pseqnode;
                if (pseqnode)
                    UpdateSeqnodeVjoy((SEQNODE *)pseqnode, pjt->pjoy);
            }
        }
    }
    UpdateJtFocus(pjt);
    UpdateJtWater(pjt);
    func_00140750(pjt);
    UpdateJtLookRig(pjt);
    void *pasega = pjt->pasegaHandle;
    if (pasega && FAsegaGone((ASEGA *)pasega))
        ReleaseAsegaHandle((ASEGA **)&pjt->pasegaHandle);
    if (!FActiveCplcy(&B_002DE2E0)) {
        JOY *pjoy = pjt->pjoy;
        if (pjoy->vjoym == 1 && GrfbtnVjoyPressedWithin(pjoy, 0x100, 0.0f)
            && (g_joy.grfbtnLatest & (JOYBTN_Select | JOYBTN_R1)) == JOYBTN_Select) {
            ClearPadPressedBits(&g_joy, 0x100);
            GadgetMenu_Open((GADGETMENU *)&g_gadgetmenu);
        }
    }
    if (!FJtVjoyWarping((JTVJOY *)pjt->PvVjoy()))
        GoalStack_Update(pjt->pgoalstack());
}
