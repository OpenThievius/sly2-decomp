#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct HUDLABEL;
extern "C" void ClearHudLabel(HUDLABEL *phudlabel, int label);

extern "C" CRef RefClearHudLabel(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x10};
    int id;
    RefSetArgsFromSplice(1, args, aotyp, &id);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ClearHudLabel((HUDLABEL *)object, id);
    return ref;
}
