#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void PlayBlotSpriteLabel(BASIC *, int);

CRef RefCallStartBlotLabel(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    PlayBlotSpriteLabel(object, value);
    return refResult;
}
