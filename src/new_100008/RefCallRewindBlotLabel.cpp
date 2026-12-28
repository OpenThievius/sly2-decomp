#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StopBlotSpriteLabel(BASIC *, int);

extern "C" CRef RefCallRewindBlotLabel(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int label;
    RefSetArgsFromSplice(1, args, aotyp, &label);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StopBlotSpriteLabel(object, label);
    return ref;
}
