#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct GADGETOBJ;
extern "C" void DetonateGadgetObj(GADGETOBJ *pgadget, float radius);

extern "C" CRef RefCallDetonateGadgetObj(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float radius;
    RefSetArgsFromSplice(1, args, aotyp, &radius);
    CRef ref;
    ref.SetTag(TAGK_Void);
    DetonateGadgetObj((GADGETOBJ *)object, radius);
    return ref;
}
