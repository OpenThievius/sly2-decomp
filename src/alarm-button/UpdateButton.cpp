// SPDX-License-Identifier: GPL-3.0-or-later
#include "button.h"
#include "pmfarg.h"
#include "clock.h"
#include "sly.h"
#include "oxa.h"
#include "xp.h"
#include "sw.h"
#include "sly2.h"

extern "C" const PMFCONSTANT RO_002A4E80;
extern "C" SW B_003DD490;
extern "C" {
void UpdateSo(SO *pso);
void SetButtonButtons(BUTTON *pbutton, int buttons);
struct LO;
int FCheckButtonObject(BUTTON *pbutton, LO *pobject);
void QueueSwCallbackOnce(SW *, BUTTON *, PMFARG, int);
}
extern SLY *g_2e1e40; /* the player */
/* Releases a timed button and, for one that is up or down, reads whether something is pushing it */
extern "C" void UpdateButton(BUTTON *button)
{
    UpdateSo(button);
    switch (button->btn.buttons) {
    case 2:
        if (g_2e1e40 != 0 && g_2e1e40->jts == 3 && (sptr)g_2e1e40->ploJtcs == button->id)
            button->btn.tButtons = g_2dded0.t;
        {
            float dtRepush = button->btn.dtRepush;
            if (dtRepush >= 0.0f && dtRepush < g_2dded0.t - button->btn.tButtons)
                SetButtonButtons(button, 4);
        }
        break;
    case 3:
    default:
        break;
    case 4: {
        int buttons = -1;
        switch (button->btnt) {
        case 0: case 2: case 3: buttons = 1; break;
        case 1: buttons = 0; break;
        }
        if (buttons != -1) SetButtonButtons(button, buttons);
        break;
    }
    case 0:
    case 1: {
        unsigned buttons = button->btn.buttons;
        switch (button->btnt) {
        case 1:
        case 2:
            break;
        case 3:
            buttons = 0;
            if (g_2e1e40 != 0) {
                if (g_2e1e40->jts == 3)
                    buttons = (sptr)g_2e1e40->ploJtcs == button->id;
            }
            break;
        case 0:
            OX *pox = button->poxa->first;
            buttons = 0;
            for (; pox != 0; pox = pox->next) {
                for (XP *pxp = pox->pxp; pxp != 0; pxp = pxp->pxpNext) {
                    if (pxp->kind == 10) continue;
                    int side = button->poxa->owner != pxp->axpd[0].psoRoot;
                    SO *psoOther = pxp->axpd[1 - side].psoRoot;
                    if (pxp->axpd[side].pso == button && FCheckButtonObject(button, psoOther)) {
                        button->ptarget = psoOther;
                        QueueSwCallbackOnce(&B_003DD490, button, PMF_ARG(RO_002A4E80, RO_002A4E80.value), 0);
                        buttons = button->btn.buttons;
                        goto done;
                    }
                }
            }
            break;
        }
    done:
        SetButtonButtons(button, buttons);
        break;
    }
    }
}
