#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct BLOT;
struct LIST;
extern "C" void SetBlotLabelListFromRef(BLOT *blot, LIST *plist);

extern "C" CRef RefCallSetBlotLabelListFromRef(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x8010};
    CRef list;
    list.m_tagk = TAGK_Nil;
    RefSetArgsFromSplice(1, args, aotyp, &list);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetBlotLabelListFromRef((BLOT *)object, (LIST *)&list);
    return ref;
}
