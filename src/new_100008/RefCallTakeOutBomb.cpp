#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JSG;
extern "C" void AddSeqRecordTakeOutBomb(JSG *, int);

extern "C" CRef RefCallTakeOutBomb(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordTakeOutBomb(jsg, oid);
    return ref;
}
