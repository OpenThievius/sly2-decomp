// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
extern "C" float g_2dded0;

/* ATTACH under the name SetJtHfdk's symbol carries */
struct JTPART : ATTACH {};
enum HFDK { HFDK_NONE = 0 };

/* Sets the attachment's HFDK; a change stamps the time and picks field_0x34 by the new value. */
void SetJtHfdk(JTPART *pattach, HFDK hfdk)
{
    if (hfdk == pattach->field_0x2C)
        return;
    pattach->field_0x2C = hfdk;
    pattach->speed = 0;
    pattach->tHfdk = g_2dded0;
    if (hfdk > 0) {
        if (hfdk >= 3) {
            if (hfdk == 3)
                pattach->field_0x34 = 1;
        } else {
            if (pattach->pjt->ptn == pattach->ptn)
                pattach->field_0x34 = 2;
            else
                pattach->field_0x34 = 0;
        }
    }
}
