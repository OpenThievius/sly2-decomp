#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void FadeAloOut(BASIC *, float dt);

extern "C" CRef RefCallFadeAloOut(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float dt;
    RefSetArgsFromSplice(1, args, aotyp, &dt);
    CRef ref;
    ref.SetTag(TAGK_Void);
    FadeAloOut(object, dt);
    return ref;
}
