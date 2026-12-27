// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "pausemenu.h"
#include "memcard.h"
#include "joy.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" {
int FBlotLabelPlaying(BLOT *, int);
s32 FJoyButtonPressed(JOY *joy, s32 mask);
void MemcardMenu_SetState(void *, int);
void PauseMenu_AdjustOption(PAUSEMENU *, PAUSEPAGE *, PAUSEITEM *);
void PauseMenu_ApplyOption(PAUSEMENU *, PAUSEITEM *);
void PauseMenu_CancelOption(PAUSEMENU *, PAUSEITEM *);
void PauseMenu_Close(PAUSEMENU *);
void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);
CRef RefGetGameSaveValue(void *, SAVEDATA *);
s32 UpdateJoyNavY(JOY *self);
int func_001B0078(PAUSEMENU *);
void func_001D9870();
extern char B_002E6550[];
extern SAVE B_002E65E0;
#ifdef __mips__
extern void * B_003E0FAC;
#else
#define B_003E0FAC (*(void * *)&B_003DD490.psavepathDt)
#endif
}

/* MEMCARDMENU::state: the prompt that asks before erasing a slot */
enum {
    CARD_PROMPT_CONFIRM_ERASE = 32
};

/* Each frame: updates the top page's items, then waits for the state's label or takes input. */
extern "C" void PauseMenu_Update(PAUSEMENU *pmenu)
{
    func_001D9870();
    if (pmenu->depth > 0) {
        PAUSEPAGE *ppage = &pmenu->apage[pmenu->depth - 1];
        for (int iitem = 0; iitem < ppage->citem; iitem++) {
            PAUSEITEM *pitem = &ppage->aitem[iitem];
            if (pitem->pfnUpdate != 0)
                pitem->pfnUpdate(pitem);
        }
        switch (pmenu->state) {
        case PAUSESTATE_Hidden:
            break;
        case PAUSESTATE_Enter:
            if (!FBlotLabelPlaying(ppage->pblot, 0x314)) {
                if (pmenu->depthNext != -1) {
                    pmenu->depth = pmenu->depthNext;
                    pmenu->depthNext = -1;
                }
                PauseMenu_SetState(pmenu, PAUSESTATE_Idle);
            }
            break;
        case PAUSESTATE_Leave:
            if (!FBlotLabelPlaying(ppage->pblot, 0x314)) {
                if (pmenu->depthNext != -1)
                    pmenu->depthNext = -1;
                else
                    pmenu->depth--;
                if (pmenu->depth == 0) {
                    BLOT *pblot = ppage->pblot;
                    pblot->Hide();
                    PauseMenu_SetState(pmenu, PAUSESTATE_Hidden);
                } else {
                    PauseMenu_SetState(pmenu, PAUSESTATE_Idle);
                }
            }
            break;
        case PAUSESTATE_SwitchOut:
            if (!FBlotLabelPlaying(ppage->pblot, ppage->plabels->labelBack)) {
                pmenu->depth = pmenu->depthNext;
                pmenu->depthNext = -1;
                PauseMenu_SetState(pmenu, PAUSESTATE_SwitchIn);
            }
            break;
        case PAUSESTATE_SwitchIn:
            if (!FBlotLabelPlaying(ppage->pblot, ppage->plabels->labelEnter))
                PauseMenu_SetState(pmenu, PAUSESTATE_Idle);
            break;
        case PAUSESTATE_Close:
            if (!FBlotLabelPlaying(ppage->pblot, 0x314)) {
                BLOT *pblot = ppage->pblot;
                pblot->Hide();
                PauseMenu_SetState(pmenu, PAUSESTATE_Hidden);
            }
            break;
        case PAUSESTATE_NextItem:
            if (!FBlotLabelPlaying(ppage->pblot, ppage->plabels->labelUp)) {
                PauseMenu_SetState(pmenu, PAUSESTATE_Idle);
                if (pmenu->pjoy != 0) {
                    int dy = UpdateJoyNavY(pmenu->pjoy);
                    if (dy < 0)
                        PauseMenu_SetState(pmenu, PAUSESTATE_PreviousItem);
                    else if (dy > 0)
                        PauseMenu_SetState(pmenu, PAUSESTATE_NextItem);
                }
            }
            break;
        case PAUSESTATE_PreviousItem:
            if (!FBlotLabelPlaying(ppage->pblot, ppage->plabels->labelDown)) {
                PauseMenu_SetState(pmenu, PAUSESTATE_Idle);
                if (pmenu->pjoy != 0) {
                    int dy = UpdateJoyNavY(pmenu->pjoy);
                    if (dy < 0)
                        PauseMenu_SetState(pmenu, PAUSESTATE_PreviousItem);
                    else if (dy > 0)
                        PauseMenu_SetState(pmenu, PAUSESTATE_NextItem);
                }
            }
            break;
        case PAUSESTATE_Idle:
            if (pmenu->pjoy != 0) {
                int grfbtn = FJoyButtonPressed(pmenu->pjoy, JOYBTN_Start | JOYBTN_Cross | JOYBTN_Circle | JOYBTN_Triangle);
                if (grfbtn & JOYBTN_Start) {
                    PauseMenu_Close(pmenu);
                } else if ((grfbtn & JOYBTN_Triangle) || (ppage->citem == 0 && grfbtn != 0)) {
                    if (ppage->fSub != 0)
                        func_001AF490(pmenu);
                    else
                        PauseMenu_Pop(pmenu);
                } else if (pmenu->depth > 0 && (grfbtn & JOYBTN_Cross)) {
                    PAUSEITEM *pitem = &ppage->aitem[ppage->iitemCur];
                    if (pitem->pfnActivate != 0)
                        pitem->pfnActivate(pitem);
                    if (!(pitem->grf & PAUSEITEMF_KeepOpen)) {
                        if (pitem->grf & PAUSEITEMF_PopPage) {
                            if (ppage->fSub != 0)
                                func_001AF490(pmenu);
                            else
                                PauseMenu_Pop(pmenu);
                        } else {
                            PauseMenu_Close(pmenu);
                        }
                    }
                } else if (grfbtn & JOYBTN_Circle) {
                    int slotPage = func_001B0078(pmenu);
                    if (slotPage == SLOTPAGE_Save || slotPage == SLOTPAGE_NewGame) {
                        SLOT *pslot = &B_002E65E0.aslot[ppage->iitemCur];
                        float playTime = RefGetGameSaveValue(B_003E0FAC, &pslot->data).m_tag.m_g;
                        if (playTime != 0.0f) {
                            B_002E65E0.pslotInit = pslot;
                            MemcardMenu_SetState(B_002E6550, CARD_PROMPT_CONFIRM_ERASE);
                        }
                    }
                } else if (ppage != 0) {
                    int dy = UpdateJoyNavY(pmenu->pjoy);
                    if (dy < 0)
                        PauseMenu_SetState(pmenu, PAUSESTATE_PreviousItem);
                    else if (dy > 0)
                        PauseMenu_SetState(pmenu, PAUSESTATE_NextItem);
                }
            }
            break;
        case PAUSESTATE_AdjustBegin:
            if (!FBlotLabelPlaying(ppage->pblot, 0x331))
                PauseMenu_SetState(pmenu, PAUSESTATE_Adjust);
            break;
        case PAUSESTATE_AdjustEnd:
            if (!FBlotLabelPlaying(ppage->pblot, 0x332))
                PauseMenu_SetState(pmenu, PAUSESTATE_Idle);
            break;
        case PAUSESTATE_Adjust:
            if (pmenu->pjoy != 0) {
                PAUSEITEM *pitem = &ppage->aitem[ppage->iitemCur];
                int grfbtn = FJoyButtonPressed(pmenu->pjoy, JOYBTN_Start | JOYBTN_Cross | JOYBTN_Triangle);
                if (grfbtn & JOYBTN_Start) {
                    PauseMenu_CancelOption(pmenu, pitem);
                    PauseMenu_Close(pmenu);
                } else if (grfbtn & JOYBTN_Triangle) {
                    PauseMenu_CancelOption(pmenu, pitem);
                } else if (grfbtn & JOYBTN_Cross) {
                    PauseMenu_ApplyOption(pmenu, pitem);
                } else {
                    PauseMenu_AdjustOption(pmenu, ppage, pitem);
                }
            }
            break;
        }
    }
}
