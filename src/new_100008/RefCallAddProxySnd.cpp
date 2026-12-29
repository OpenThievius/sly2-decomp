#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct PROXY;
extern "C" void AddProxySnd(PROXY *pproxy, s32 sfxid, s32 sStart, s32 sFull, f32 uVolume, f32 uPitch);
extern const ARGTYPES<5> RO_002A3A98;

extern "C" CRef RefCallAddProxySnd(BASIC *object, int count, CRef *args)
{
    int sfxid;
    int sStart;
    int sFull;
    float uVolume;
    float uPitch;
    ARGTYPES<5> aotyp = RO_002A3A98;
    RefSetArgsFromSplice(5, args, &aotyp, &sfxid, &sStart, &sFull, &uVolume, &uPitch);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddProxySnd((PROXY *)object, sfxid, sStart, sFull, uVolume, uPitch);
    return ref;
}
