#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordDropBomb(BASIC *, int);

extern "C" CRef RefCallDropBomb(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int a;
    RefSetArgsFromSplice(1, args, aotyp, &a);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordDropBomb(object, a);
    return refResult;
}
