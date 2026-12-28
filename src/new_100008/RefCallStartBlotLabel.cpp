#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void PlayBlotSpriteLabel(BASIC *, int);

extern "C" CRef RefCallStartBlotLabel(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int label;
    RefSetArgsFromSplice(1, args, aotyp, &label);
    CRef ref;
    ref.SetTag(TAGK_Void);
    PlayBlotSpriteLabel(object, label);
    return ref;
}
