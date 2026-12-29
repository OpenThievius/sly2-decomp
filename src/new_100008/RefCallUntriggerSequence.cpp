#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JSG;
extern "C" void AddSeqRecordUntriggerSequence(JSG *jsg, int oidSequence);

extern "C" CRef RefCallUntriggerSequence(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordUntriggerSequence((JSG *)object, oid);
    return ref;
}
