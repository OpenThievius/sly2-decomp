// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pausemenu.h"
#include "gsenv.h"
extern DISPENV B_002DEB80[2];
extern float B_002F6468, B_002F646C, B_003DD18C, B_003DD190;
extern "C" {
void PlayBlotSpriteLabel(BLOT *, int);
void SeekBlotLabel(float u, BLOT *pblot, int label);
}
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
    case 5:
        if (ppage) {
            int iitemNext = ppage->iitemCur + 1;
            ppage->iitemCur = iitemNext;
            if (iitemNext >= ppage->citem)
                ppage->iitemCur = 0;
        }
        break;
    case 6:
        if (ppage) {
            int iitemPrev = ppage->iitemCur - 1;
            ppage->iitemCur = iitemPrev;
            if (iitemPrev < 0)
                ppage->iitemCur = ppage->citem - 1;
        }
        break;
    case 0:
        pmenu->Slot10();
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    default:
        break;
    }
    pmenu->state = state;
    if (state < 12) {
        switch (state) {
        case 1:
            if (ppage && ppage->pblot) {
                ppage->pblot->Select(ppage->plabels->selEnter);
                PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelEnter);
            }
            break;
        case 3:
            if (ppage && ppage->pblot)
                PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelBack);
            break;
        case 4:
            if (ppage && ppage->pblot)
                PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelEnter);
            break;
        case 2:
        case 8:
            if (ppage && ppage->pblot) {
                ppage->pblot->Select(ppage->plabels->selBack);
                PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelBack);
            }
            break;
        case 5:
            if (ppage && ppage->pblot)
                PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelUp);
            break;
        case 6:
            if (ppage && ppage->pblot)
                PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelDown);
            break;
        case 11:
            if (ppage && ppage->pblot)
                PlayBlotSpriteLabel(ppage->pblot, 0x331);
            break;
        case 9:
            if (ppage && ppage->pblot)
                PlayBlotSpriteLabel(ppage->pblot, 0x332);
            break;
        case 10:
            if (ppage && ppage->pblot) {
                PAUSEITEM *pitem = &ppage->aitem[ppage->iitemCur];
                switch (pitem->kind) {
                case 0x67:
                    PlayBlotSpriteLabel(ppage->pblot, 0x333);
                    PlayBlotSpriteLabel(ppage->pblot, 0x315);
                    SeekBlotLabel(B_003DD190, ppage->pblot, 0x315);
                    break;
                case 0x68:
                    PlayBlotSpriteLabel(ppage->pblot, 0x334);
                    PlayBlotSpriteLabel(ppage->pblot, 0x315);
                    SeekBlotLabel(B_003DD18C, ppage->pblot, 0x315);
                    break;
                case 0x3F:
                    PlayBlotSpriteLabel(ppage->pblot, 0x335);
                    B_002F6468 = (float)(unsigned)B_002DEB80[0].display.dx;
                    B_002F646C = (float)(unsigned)B_002DEB80[0].display.dy;
                    break;
                }
            }
            break;
        case 7:
            if (ppage && ppage->pblot) {
                ppage->pblot->Select(ppage->plabels->selIdle);
                PlayBlotSpriteLabel(ppage->pblot, ppage->plabels->labelIdle);
            }
            break;
        case 0:
            pmenu->Slot11();
            break;
        }
    }
}
