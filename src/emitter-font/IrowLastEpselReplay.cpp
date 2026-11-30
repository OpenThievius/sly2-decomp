#include "sly2.h"
#include "gamesave.h"
#include "sw.h"
struct CRef_15D798 { int a; union { float g; int n; }; int c; int d; };
struct EPSEL_15D798 { u8 unknown_0x0[0x118]; int last; };
extern int D_002BE26C;
extern int D_002BE2D0[];
extern SW B_003DD490;
extern "C" void RefGetGameSaveValue(CRef_15D798 *pref, SAVEPATH *ppath, SAVEDATA *pgsv);
extern "C" void CRef_Destruct(CRef_15D798 *);
extern "C" int IrowLastEpselReplay(EPSEL_15D798 *pepsel)
{
    if (D_002BE26C != 0) return 0x10;
    int episode = pepsel->last;
    int irow = D_002BE2D0[episode];
    SAVEPATH *dt = B_003DD490.apsavepathEpisodeDt[episode];
    SAVEPATH *ppath = B_003DD490.apsavepathEpisodePercent[episode];
    CRef_15D798 ref;
    RefGetGameSaveValue(&ref, dt, &B_003D4A60);
    float dtPlayed = ref.g;
    CRef_Destruct(&ref);
    if (dtPlayed == 0.0f) {
        irow -= 2;
    } else {
        RefGetGameSaveValue(&ref, ppath, &B_003D4A60);
        int percent = ref.n;
        CRef_Destruct(&ref);
        if (percent < 100) irow -= 1;
    }
    return irow;
}
