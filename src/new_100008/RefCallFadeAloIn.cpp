#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SO;
extern "C" void FadeAloIn(SO *palo, float dt);

extern "C" CRef RefCallFadeAloIn(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float dt;
    RefSetArgsFromSplice(1, args, aotyp, &dt);
    CRef ref;
    ref.SetTag(TAGK_Void);
    FadeAloIn((SO *)object, dt);
    return ref;
}
