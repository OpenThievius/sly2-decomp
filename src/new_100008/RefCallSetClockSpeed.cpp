#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JSG;
extern "C" void AddSeqRecordSetClockSpeed(JSG *jsg, float rate);

extern "C" CRef RefCallSetClockSpeed(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float speed;
    RefSetArgsFromSplice(1, args, aotyp, &speed);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSetClockSpeed((JSG *)object, speed);
    return ref;
}
