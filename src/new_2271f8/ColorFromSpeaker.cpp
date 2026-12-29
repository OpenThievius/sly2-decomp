// SPDX-License-Identifier: GPL-3.0-or-later
#include "subtitle.h"

extern "C" Color4 ColorFromSpeaker(int colorKind)
{
    Color4 color;
    switch (colorKind) {
    case 0x35:
        color = Color4(0x33, 0x66, 0x99, 0x7F);
        break;
    case 0x37:
        color = Color4(0x33, 0x99, 0x33, 0x7F);
        break;
    case 0x36:
        color = Color4(0x99, 0x33, 0x66, 0x7F);
        break;
    case 0x3F:
        color = Color4(0x99, 0x33, 0x33, 0x7F);
        break;
    case 0x3C:
        color = Color4(0x99, 0x33, 0x99, 0x7F);
        break;
    default:
        color = Color4(0x66, 0x66, 0x66, 0x7F);
        break;
    }
    return color;
}
