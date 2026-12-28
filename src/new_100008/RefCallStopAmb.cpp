#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StopAmb(BASIC *, float);

extern "C" CRef RefCallStopAmb(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StopAmb(object, arg0);
    return ref;
}
