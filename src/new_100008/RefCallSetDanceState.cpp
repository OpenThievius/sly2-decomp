#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordSetDanceState(BASIC *, int);

extern "C" CRef RefCallSetDanceState(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1059};
    int a;
    RefSetArgsFromSplice(1, args, aotyp, &a);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordSetDanceState(object, a);
    return refResult;
}
