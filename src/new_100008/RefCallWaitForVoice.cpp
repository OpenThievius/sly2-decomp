#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordWaitForVoice(BASIC *, float);

extern "C" CRef RefCallWaitForVoice(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordWaitForVoice(object, arg);
    return result;
}
