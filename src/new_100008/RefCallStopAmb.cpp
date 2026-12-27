#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StopAmb(BASIC *, float);

CRef RefCallStopAmb(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    StopAmb(object, arg);
    return result;
}
