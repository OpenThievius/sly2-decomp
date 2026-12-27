// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "sw.h"
#include "epsel.h"
extern "C" SW B_003DD490;
extern "C" const int D_002BE2F8[];
extern "C" const char RO_002A5160[];
struct SAVEPATH;
struct SAVEDATA;
extern "C" CRef RefGetGameSaveValue(SAVEPATH *path, SAVEDATA *data);
extern "C" int FGadgetAcquired(int);
extern "C" int sprintf(char *, const char *, ...);

void FormatEpselPercent(char *out)
{
    EPSEL *pepsel = B_003DD490.pepsel;
    if (pepsel) {
        SAVEPATH *path = B_003DD490.apsavepathEpisodePercent[pepsel->episode];
        if (path) {
            int percentComplete = RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_n;
            int percent = percentComplete * 95 / 100;
            int fGadget = FGadgetAcquired(D_002BE2F8[B_003DD490.pepsel->episode]);
            sprintf(out, RO_002A5160, fGadget ? percent + 5 : percent);
        }
    }
}
