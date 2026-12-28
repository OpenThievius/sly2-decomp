#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" int SetBlotLabelListFromRef(BASIC *, CRef *);

extern "C" CRef RefCallSetBlotLabelListFromRef(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x8010};
    CRef list;
    list.m_tagk = TAGK_Nil;
    RefSetArgsFromSplice(1, args, aotyp, &list);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetBlotLabelListFromRef(object, &list);
    return ref;
}
