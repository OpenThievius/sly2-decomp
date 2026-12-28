#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void DetonateGadgetObj(BASIC *, float radius);

extern "C" CRef RefCallDetonateGadgetObj(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float radius;
    RefSetArgsFromSplice(1, args, aotyp, &radius);
    CRef ref;
    ref.SetTag(TAGK_Void);
    DetonateGadgetObj(object, radius);
    return ref;
}
