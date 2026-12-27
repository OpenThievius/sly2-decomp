#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void EnsureSggAlarm__FP3SGGP5ALARM(BASIC *, int alarm);

extern "C" CRef RefCallAddSeqSignal(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int alarm;
    RefSetArgsFromSplice(1, args, aotyp, &alarm);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureSggAlarm__FP3SGGP5ALARM(object, alarm);
    return ref;
}
