// SPDX-License-Identifier: GPL-3.0-or-later
#include "wipe.h"
#include "soproperty.h"

extern "C" {
void PostSoLoad(SO *pso);
void SetSoProperties(SO *pso, int count, const SOPROPERTY *aproperty);
/* the wipe's two property entries (flags, key, offset), one for each of apxfCamera */
extern unsigned int g_asopropertyWipe[6];

void PostWipeLoad(WIPE *pwipe) {
    PostSoLoad(pwipe);
    SetSoProperties(pwipe, 2, (const SOPROPERTY *)g_asopropertyWipe);
    pwipe->wipes = -1;
    pwipe->Remove();
}
}
