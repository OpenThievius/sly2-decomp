#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddSeqRecordHideSwf(BASIC *, int);

extern "C" CRef RefCallHideSwf(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordHideSwf(object, oid);
    return ref;
}
