#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JSG;
extern "C" void AddSeqRecordWaitForMusic(JSG *, float);

extern "C" CRef RefCallWaitForMusic(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {1};
    float arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordWaitForMusic(jsg, arg0);
    return ref;
}
