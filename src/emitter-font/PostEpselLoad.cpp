#include "sw.h"
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
#include "epsel.h"
extern SW B_003DD490;
extern int D_002BE26C;
extern int D_002BE270;
extern char B_002DFC00;
extern "C" void PostBlotLoad(BLOT *);
extern "C" CRef RefGetGameSaveValue(SAVEPATH *, SAVEDATA *);
extern "C" void ResetPadStepRepeat(char *);
// steer-ok: GetSaveFloat and GetSaveInt read the value through an inline return, which shortens its live range and raises its allocation priority (matching.md "Register allocation"); the two CRef temporaries share one frame slot
static inline float GetSaveFloat(SAVEPATH *path)
{
    float g = RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_g;
    return g;
}
static inline int GetSaveInt(SAVEPATH *path)
{
    int n = RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_n;
    return n;
}
extern "C" void PostEpselLoad(EPSEL *pepsel)
{
    PostBlotLoad(pepsel);
    pepsel->last = 8;
    while (D_002BE26C == 0) {
        float dtPlayed = GetSaveFloat(B_003DD490.apsavepathEpisodeDt[pepsel->last]);
        if (dtPlayed != 0.0f)
            break;
        SAVEPATH *path = B_003DD490.apsavepathEpisodePercent[pepsel->last - 1];
        int percent = 0;
        if (path != 0)
            percent = GetSaveInt(path);
        if (percent > 99)
            break;
        pepsel->last--;
        if (pepsel->last < 2)
            break;
    }
    if (D_002BE270 == -1) {
        pepsel->episode = pepsel->last;
        SetEpselMode(pepsel, 0, -1);
    } else {
        pepsel->irowReplay = D_002BE270;
        pepsel->episode = 0;
        D_002BE270 = -1;
        SetEpselMode(pepsel, 8, 0);
    }
    ResetPadStepRepeat(&B_002DFC00);
}
