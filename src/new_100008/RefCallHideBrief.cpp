#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordHideBrief(BASIC *, int);

extern "C" CRef RefCallHideBrief(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x10};
    int a;
    RefSetArgsFromSplice(1, args, aotyp, &a);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordHideBrief(object, a);
    return refResult;
}
