// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "sw.h"
#include "epsel.h"
extern "C" SW g_sw;
extern "C" const int g_agadgetEpisode[];
extern "C" const char RO_002A5160[];
struct SAVEPATH;
struct SAVEDATA;
extern "C" int FGadgetAcquired(int);
extern "C" int sprintf(char *, const char *, ...);

extern "C" void FormatEpselPercent(char *out)
{
    EPSEL *pepsel = g_sw.pepsel;
    if (pepsel) {
        SAVEPATH *path = g_sw.apsavepathEpisodePercent[pepsel->episode];
        if (path) {
            int percentComplete = RefGetGameSaveValue(path, &g_savedata).m_tag.m_n;
            int percent = percentComplete * 95 / 100;
            int fGadget = FGadgetAcquired(g_agadgetEpisode[g_sw.pepsel->episode]);
            sprintf(out, RO_002A5160, fGadget ? percent + 5 : percent);
        }
    }
}
