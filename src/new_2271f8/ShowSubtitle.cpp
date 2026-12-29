// SPDX-License-Identifier: GPL-3.0-or-later
#include "subtitle.h"
#include "new_2271f8_api.h"

extern "C" void ResetSubtitle(SUBTITLE *psubtitle);

extern "C" void ShowSubtitle(SUBTITLE *psubtitle, int sid, int colorKind) {
    ResetSubtitle(psubtitle);
    psubtitle->sid = sid;
    psubtitle->color = ColorFromSpeaker(colorKind);
}
