#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordTakeOutBomb(BASIC *, int);

extern "C" CRef RefCallTakeOutBomb(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordTakeOutBomb(object, oid);
    return result;
}
