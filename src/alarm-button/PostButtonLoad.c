/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "button.h"
struct SO;

struct BUTTON;
struct SO;
struct BTN;
void PostBtnLoad(struct BTN *pbtn);
void PostSoLoad(struct SO *pso);
void SetButtonButtons(struct BUTTON *pbutton, int buttons);

void PostButtonLoad(struct BUTTON *pbutton) {
    PostSoLoad((struct SO *)pbutton);
    PostBtnLoad(&pbutton->btn);
    SetButtonButtons(pbutton, 0);
}
