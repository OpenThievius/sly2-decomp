#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordWaitForVoice(BASIC *, float);

extern "C" CRef RefCallWaitForVoice(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1};
    float a;
    RefSetArgsFromSplice(1, args, aotyp, &a);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordWaitForVoice(object, a);
    return refResult;
}
