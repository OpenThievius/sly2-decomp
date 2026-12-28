#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct EMITTER;
extern "C" void HoldEffectSpawnerFor(EMITTER *emitter, f32 duration);

extern "C" CRef RefPauseEmitter(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1};
    float duration;
    RefSetArgsFromSplice(1, args, aotyp, &duration);
    CRef ref;
    ref.SetTag(TAGK_Void);
    HoldEffectSpawnerFor((EMITTER *)object, duration);
    return ref;
}
