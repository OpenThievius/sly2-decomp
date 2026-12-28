/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "button.h"

void LoadBtn(struct BTN *, struct BUTTON *);
struct SO;
struct BufferedStream;
void CSo_LoadFromBrx(struct SO *, struct BufferedStream *);

void LoadButtonFromBrx(struct BUTTON *pbutton, struct BufferedStream *pbis) {
    CSo_LoadFromBrx((struct SO *)pbutton, pbis);
    LoadBtn(&pbutton->btn, pbutton);
}
