#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void HoldEffectSpawnerFor(BASIC *, float);

extern "C" CRef RefPauseEmitter(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1};
    float duration;
    RefSetArgsFromSplice(1, args, aotyp, &duration);
    CRef ref;
    ref.SetTag(TAGK_Void);
    HoldEffectSpawnerFor(object, duration);
    return ref;
}
