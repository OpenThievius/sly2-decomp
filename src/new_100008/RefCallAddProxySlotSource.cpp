#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct PROXY;
extern "C" void AddProxySlotSource(PROXY *pproxy, int sfxid, int sStart, int sFull, float uVolume);
extern const ARGTYPES<4> RO_002A3AB0;

extern "C" CRef RefCallAddProxySlotSource(BASIC *object, int count, CRef *args)
{
    int sfxid;
    int sStart;
    int sFull;
    float uVolume;
    ARGTYPES<4> aotyp = RO_002A3AB0;
    RefSetArgsFromSplice(4, args, &aotyp, &sfxid, &sStart, &sFull, &uVolume);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddProxySlotSource((PROXY *)object, sfxid, sStart, sFull, uVolume);
    return ref;
}
