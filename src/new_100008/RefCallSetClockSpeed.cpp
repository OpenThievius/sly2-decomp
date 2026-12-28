#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordSetClockSpeed(BASIC *, float);

extern "C" CRef RefCallSetClockSpeed(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float speed;
    RefSetArgsFromSplice(1, args, aotyp, &speed);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSetClockSpeed(object, speed);
    return ref;
}
