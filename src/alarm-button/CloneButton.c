/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "button.h"

struct SO;

void CSo_Clone(struct SO *pso, struct SO *psoBase);

void CloneButton(struct BUTTON *pbutton, struct BUTTON *pbuttonBase) {
    CSo_Clone((struct SO *)pbutton, (struct SO *)pbuttonBase);
    pbutton->btn.pbutton = pbutton;
}
