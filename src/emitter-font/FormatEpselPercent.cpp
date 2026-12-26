// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "sw.h"
#include "epsel.h"
extern "C" SW B_003DD490;
extern "C" const int D_002BE2F8[];
extern "C" const char RO_002A5160[];
extern "C" CRef RefGetGameSaveValue(SAVEPATH *, void *);
extern "C" int FGadgetAcquired(int);
extern "C" int sprintf(char *, const char *, ...);

void FormatEpselPercent(char *out)
{
    EPSEL *epsel = (EPSEL *)B_003DD490.ptarget;
    if (epsel) {
        SAVEPATH *key = B_003DD490.apsavepathEpisodePercent[epsel->episode];
        if (key) {
            int count = RefGetGameSaveValue(key, &B_003D4A60).m_tag.m_n;
            int percent = count * 95 / 100;
            EPSEL *again = (EPSEL *)B_003DD490.ptarget;
            int acquired = FGadgetAcquired(D_002BE2F8[again->episode]);
            sprintf(out, RO_002A5160, acquired ? percent + 5 : percent);
        }
    }
}
