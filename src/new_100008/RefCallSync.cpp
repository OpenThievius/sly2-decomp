#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordSync(BASIC *, void *);

extern "C" CRef RefCallSync(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x8006};
    CRef oids;
    oids.m_tagk = TAGK_Nil;
    RefSetArgsFromSplice(1, args, aotyp, &oids);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSync(object, &oids);
    return ref;
}
