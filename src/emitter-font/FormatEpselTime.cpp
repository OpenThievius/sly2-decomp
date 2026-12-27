// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "sw.h"
#include "epsel.h"
#include "sdk_api.h"
extern "C" SW B_003DD490;
extern "C" const char RO_002A5168[];
struct SAVEPATH;
struct SAVEDATA;
extern "C" CRef RefGetGameSaveValue(SAVEPATH *path, SAVEDATA *data);
extern "C" int sprintf(char *, const char *, ...);

void FormatEpselTime(char *out)
{
    EPSEL *pepsel = B_003DD490.pepsel;
    if (pepsel) {
        SAVEPATH *path = B_003DD490.apsavepathEpisodeDt[pepsel->episode];
        if (path) {
            float seconds = RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_g;
            int hours = (int)(seconds * (1.0f / 3600.0f));
            int minutes = (int)(fmodf(seconds, 3600.0f) * (1.0f / 60.0f));
            sprintf(out, RO_002A5168, hours, minutes);
        }
    }
}
