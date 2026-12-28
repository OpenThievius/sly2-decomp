/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

/* the fields of HUDLABEL (hudlabel.h, C++ only) read here */
struct HUDLABEL {
    u8 unknown_0x0[0x18];
    /* 0x18 */ s32 label;
    u8 unknown_0x1C[4];
    /* 0x20 */ s32 labelNext;
};

s32 GetHudLabelPending(struct HUDLABEL *phudlabel) {
    s32 label;

    label = phudlabel->labelNext;
    if (label == -1) {
        label = phudlabel->label;
    }
    return label;
}
