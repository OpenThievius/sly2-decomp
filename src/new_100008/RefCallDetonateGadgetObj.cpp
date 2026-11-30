#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void DetonateGadgetObj(BASIC *, float);

CRef RefCallDetonateGadgetObj(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1};
    float value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    DetonateGadgetObj(object, value);
    return refResult;
}
