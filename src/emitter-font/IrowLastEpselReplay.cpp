#include "sly2.h"
#include "gamesave.h"
#include "sw.h"
#include "epsel.h"
#include "cref.h"
extern int D_002BE26C;
extern int D_002BE2D0[];
extern SW B_003DD490;
extern "C" CRef RefGetGameSaveValue(SAVEPATH *ppath, SAVEDATA *pgsv);
extern "C" int IrowLastEpselReplay(EPSEL *pepsel)
{
    if (D_002BE26C != 0) return 0x10;
    int episode = pepsel->last;
    int irow = D_002BE2D0[episode];
    SAVEPATH *dt = B_003DD490.apsavepathEpisodeDt[episode];
    SAVEPATH *ppath = B_003DD490.apsavepathEpisodePercent[episode];
    float dtPlayed = RefGetGameSaveValue(dt, &B_003D4A60).m_tag.m_g;
    if (dtPlayed == 0.0f) {
        irow -= 2;
    } else {
        int percent = RefGetGameSaveValue(ppath, &B_003D4A60).m_tag.m_n;
        if (percent < 100) irow -= 1;
    }
    return irow;
}
