#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddSeqRecordHideSwf(JSG *jsg, int oidSwf);

extern "C" CRef RefCallHideSwf(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordHideSwf((JSG *)object, oid);
    return ref;
}
