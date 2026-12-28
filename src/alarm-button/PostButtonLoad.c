/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "button.h"
struct SO;

void PostBtnLoad(struct BTN *);
void PostSoLoad(struct SO *pso);
void SetButtonButtons(struct BUTTON *, int);

void PostButtonLoad(struct BUTTON *pbutton) {
    PostSoLoad((struct SO *)pbutton);
    PostBtnLoad(&pbutton->btn);
    SetButtonButtons(pbutton, 0);
}
