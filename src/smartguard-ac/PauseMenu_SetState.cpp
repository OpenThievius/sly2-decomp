// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pausemenu.h"
#include "gsenv.h"
extern DISPENV g_dbuff[2];
extern float g_xDisplayOption, g_yDisplayOption, g_uEffectsVolumeOption, g_uMusicVolumeOption;
extern "C" {
void PlayBlotSpriteLabel(BLOT *, int);
void SeekBlotLabel(float u, BLOT *pblot, int label);
}
/* Leaves the old state (moves the cursor, shows the blot) and enters the new one (plays the page's labels). */
extern "C" void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state)
{
    unsigned stateOld = pmenu->state;
    if (stateOld == state)
        return;
    int depth = pmenu->depth;
    PAUSEPAGE *ppage = 0;
    if (depth > 0)
        ppage = &pmenu->apage[depth - 1];
    switch (stateOld) {
    case PAUSESTATE_NextItem:
        if (ppage) {
            int iitemNext = ppage->iitemCur + 1;
            ppage->iitemCur = iitemNext;
            if (iitemNext >= ppage->citem)
                ppage->iitemCur = 0;
        }
        break;
    case PAUSESTATE_PreviousItem:
        if (ppage) {
            int iitemPrev = ppage->iitemCur - 1;
            ppage->iitemCur = iitemPrev;
            if (iitemPrev < 0)
                ppage->iitemCur = ppage->citem - 1;
        }
        break;
    case PAUSESTATE_Hidden:
        pmenu->Slot10();
        break;
    case PAUSESTATE_Enter:
    case PAUSESTATE_Leave:
    case PAUSESTATE_SwitchOut:
    case PAUSESTATE_SwitchIn:
    case PAUSESTATE_Idle:
    case PAUSESTATE_Close:
    case PAUSESTATE_AdjustEnd:
    case PAUSESTATE_Adjust:
    case PAUSESTATE_AdjustBegin:
    default:
        break;
    }
    pmenu->state = state;
    switch (state) {
    case PAUSESTATE_Enter:
        if (ppage && ppage->pblot) {
            ppage->pblot->Select(ppage->plabels->selEnter);
            PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelEnter);
        }
        break;
    case PAUSESTATE_SwitchOut:
        if (ppage && ppage->pblot)
            PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelBack);
        break;
    case PAUSESTATE_SwitchIn:
        if (ppage && ppage->pblot)
            PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelEnter);
        break;
    case PAUSESTATE_Leave:
    case PAUSESTATE_Close:
        if (ppage && ppage->pblot) {
            ppage->pblot->Select(ppage->plabels->selBack);
            PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelBack);
        }
        break;
    case PAUSESTATE_NextItem:
        if (ppage && ppage->pblot)
            PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelUp);
        break;
    case PAUSESTATE_PreviousItem:
        if (ppage && ppage->pblot)
            PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelDown);
        break;
    case PAUSESTATE_AdjustBegin:
        if (ppage && ppage->pblot)
            PlayBlotSpriteLabel(ppage->pblot, 0x331);
        break;
    case PAUSESTATE_AdjustEnd:
        if (ppage && ppage->pblot)
            PlayBlotSpriteLabel(ppage->pblot, 0x332);
        break;
    case PAUSESTATE_Adjust:
        if (ppage && ppage->pblot) {
            PAUSEITEM *pitem = &ppage->aitem[ppage->iitemCur];
            switch (pitem->kind) {
            case PAUSEKIND_MusicVolume:
                PlayBlotSpriteLabel(ppage->pblot, 0x333);
                PlayBlotSpriteLabel(ppage->pblot, 0x315);
                SeekBlotLabel(g_uMusicVolumeOption, ppage->pblot, 0x315);
                break;
            case PAUSEKIND_EffectsVolume:
                PlayBlotSpriteLabel(ppage->pblot, 0x334);
                PlayBlotSpriteLabel(ppage->pblot, 0x315);
                SeekBlotLabel(g_uEffectsVolumeOption, ppage->pblot, 0x315);
                break;
            case PAUSEKIND_ScreenPosition:
                PlayBlotSpriteLabel(ppage->pblot, 0x335);
                g_xDisplayOption = (float)(unsigned)g_dbuff[0].display.dx;
                g_yDisplayOption = (float)(unsigned)g_dbuff[0].display.dy;
                break;
            }
        }
        break;
    case PAUSESTATE_Idle:
        if (ppage && ppage->pblot) {
            ppage->pblot->Select(ppage->plabels->selIdle);
            PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelIdle);
        }
        break;
    case PAUSESTATE_Hidden:
        pmenu->Slot11();
        break;
    }
}
