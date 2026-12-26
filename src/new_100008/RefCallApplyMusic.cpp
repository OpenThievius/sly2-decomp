#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordApplyMusic(BASIC *, int);

extern "C" CRef RefCallApplyMusic(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x13};
    int a;
    RefSetArgsFromSplice(1, args, aotyp, &a);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordApplyMusic(object, a);
    return refResult;
}
