#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct BLOT;
extern "C" void PlayBlotSpriteLabel(BLOT *blot, int label);

extern "C" CRef RefCallStartBlotLabel(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int label;
    RefSetArgsFromSplice(1, args, aotyp, &label);
    CRef ref;
    ref.SetTag(TAGK_Void);
    PlayBlotSpriteLabel((BLOT *)object, label);
    return ref;
}
