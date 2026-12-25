// SPDX-License-Identifier: GPL-3.0-or-later
#include "epsel.h"
#include "clock.h"
extern "C" {
int PlayBlotSpriteLabel(EPSEL *, int);
void SetEpselHint(EPSEL *pepsel, s32 hint) {
    if (pepsel->hint != hint) {
        if (hint != 0) {
            if (hint == 1) {
                PlayBlotSpriteLabel(pepsel, 0x5BD);
            }
        } else {
            PlayBlotSpriteLabel(pepsel, 0x5BE);
        }
        pepsel->hint = hint;
        pepsel->tHint = g_2dded0.tReal;
    }
}
}
