// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "sw.h"
#include "epsel.h"
#include "sdk_api.h"
extern "C" SW g_sw;
extern "C" const char RO_002A5168[];
struct SAVEPATH;
struct SAVEDATA;
extern "C" int sprintf(char *, const char *, ...);

extern "C" void FormatEpselTime(char *out)
{
    EPSEL *pepsel = g_sw.pepsel;
    if (pepsel) {
        SAVEPATH *path = g_sw.apsavepathEpisodeDt[pepsel->episode];
        if (path) {
            float seconds = RefGetGameSaveValue(path, &g_savedata).m_tag.m_g;
            int hours = (int)(seconds * (1.0f / 3600.0f));
            int minutes = (int)(fmodf(seconds, 3600.0f) * (1.0f / 60.0f));
            sprintf(out, RO_002A5168, hours, minutes);
        }
    }
}
