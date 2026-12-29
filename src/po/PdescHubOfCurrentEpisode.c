/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

s32 IEpisodeCurrent(void);
struct EPISODEDESC *PdescFromEpisode(s32 episode);

void *PdescHubOfCurrentEpisode(void) {
    return PdescFromEpisode(IEpisodeCurrent());
}
