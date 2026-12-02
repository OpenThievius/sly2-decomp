#include "sw.h"
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
extern SW B_003DD490;
struct EPSEL { u8 unknown_0x0[0x110]; int episode; int pad1; int last; u8 unknown_0x11C[0xC]; int row; };
extern int D_002BE26C;
extern int D_002BE270;
extern char B_002DFC00;
static inline void *PathAt(void **base, int index) { return base[index]; }
extern "C" void PostBlotLoad(EPSEL *);
extern "C" CRef RefGetGameSaveValue(void *, SAVEDATA *);
extern "C" void SetEpselMode(EPSEL *, int, int);
extern "C" void func_00187E78(char *);
// steer-ok: GetSaveFloat and GetSaveInt read the value through an inline return, which shortens its live range and raises its allocation priority (matching.md "Register allocation"); the two CRef temporaries share one frame slot
static inline float GetSaveFloat(void *path)
{
    float g = RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_g;
    return g;
}
static inline int GetSaveInt(void *path)
{
    int n = RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_n;
    return n;
}
extern "C" void PostEpselLoad(EPSEL *pepsel)
{
    PostBlotLoad(pepsel);
    pepsel->last = 8;
    if (D_002BE26C == 0) {
        do {
            float dtPlayed = GetSaveFloat(((void **)&B_003DD490.apsavepathEpisodeDt)[pepsel->last]);
            if (dtPlayed != 0.0f)
                break;
            void **percentbase = &((void **)&B_003DD490.apsavepathEpisodeDt)[9];
            void *ppath = PathAt(percentbase, pepsel->last - 1);
            int percent = 0;
            if (ppath != 0) percent = GetSaveInt(ppath);
            if (99 < percent)
                break;
            pepsel->last--;
            if (pepsel->last < 2)
                break;
        } while (D_002BE26C == 0);
    }
    if (D_002BE270 == -1) {
        pepsel->episode = pepsel->last;
        SetEpselMode(pepsel, 0, -1);
    } else {
        pepsel->row = D_002BE270;
        pepsel->episode = 0;
        D_002BE270 = -1;
        SetEpselMode(pepsel, 8, 0);
    }
    func_00187E78(&B_002DFC00);
}
