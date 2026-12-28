/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "button.h"

struct SO;
struct BufferedStream;
void LoadBtn(struct BTN *, struct BUTTON *);
struct SO;
struct BufferedStream;
void CSo_LoadFromBrx(struct SO *pso, struct BufferedStream *pbis);

void LoadButtonFromBrx(struct BUTTON *pbutton, struct BufferedStream *pbis) {
    CSo_LoadFromBrx((struct SO *)pbutton, pbis);
    LoadBtn(&pbutton->btn, pbutton);
}
