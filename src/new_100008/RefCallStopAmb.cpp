#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void StopAmb(BASIC *, float);

CRef RefCallStopAmb(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    StopAmb(object, value);
    return refResult;
}
