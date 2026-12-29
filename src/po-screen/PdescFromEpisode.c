/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "episodedesc.h"

extern struct EPISODEDESC *g_alevelidEpisode;

struct EPISODEDESC *PdescFromEpisode(s32 episode) {
    struct EPISODEDESC *pdesc;
    s32 valid;

    if (episode == -1) {
        return 0;
    }
    pdesc = g_alevelidEpisode + episode;
    valid = 0;
    if (pdesc != 0) {
        valid = pdesc->field_0x4 != pdesc->field_0x3C;
    }
    return (valid == 0) ? 0 : pdesc;
}
