#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddProxySnd(BASIC *, int, int, int, float, float);
extern const ARGTYPES<5> RO_002A3A98;

extern "C" CRef func_00101768(BASIC *object, int count, CRef *args)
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
    AddProxySnd(object, sfxid, sStart, sFull, uVolume, uPitch);
    return ref;
}
