#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordSync(BASIC *, void *);

CRef RefCallSync(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x8006};
    CRef value;
    value.m_tagk = TAGK_Nil;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordSync(object, &value);
    return result;
}
