#include "sly2.h"
#include "gamesave.h"
#include "sw.h"
#include "epsel.h"
#include "cref.h"
extern int D_002BE26C;
extern int g_airowEpisodeReplay[];
extern SW g_sw;
extern "C" int IrowLastEpselReplay(EPSEL *pepsel)
{
    if (D_002BE26C != 0) return 0x10;
    int episode = pepsel->last;
    int irow = g_airowEpisodeReplay[episode];
    SAVEPATH *pathDt = g_sw.apsavepathEpisodeDt[episode];
    SAVEPATH *pathPercent = g_sw.apsavepathEpisodePercent[episode];
    float dtPlayed = RefGetGameSaveValue(pathDt, &g_savedata).m_tag.m_g;
    if (dtPlayed == 0.0f) {
        irow -= 2;
    } else {
        int percent = RefGetGameSaveValue(pathPercent, &g_savedata).m_tag.m_n;
        if (percent < 100) irow -= 1;
    }
    return irow;
}
