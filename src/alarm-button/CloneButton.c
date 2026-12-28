/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "button.h"

void CSo_Clone(struct BUTTON *pbutton, struct BUTTON *pbuttonBase);

void CloneButton(struct BUTTON *pbutton, struct BUTTON *pbuttonBase) {
    CSo_Clone(pbutton, pbuttonBase);
    pbutton->btn.pbutton = pbutton;
}
