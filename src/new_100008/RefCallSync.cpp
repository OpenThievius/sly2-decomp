#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JSG;
extern "C" void AddSeqRecordSync(JSG *pjsg, CRef *prefOids);

extern "C" CRef RefCallSync(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x8006};
    CRef oids;
    oids.m_tagk = TAGK_Nil;
    RefSetArgsFromSplice(1, args, aotyp, &oids);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSync((JSG *)object, &oids);
    return ref;
}
