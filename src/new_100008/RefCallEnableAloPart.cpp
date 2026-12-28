#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void EnableAloPart(BASIC *, int alo);

extern "C" CRef RefCallEnableAloPart(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int alo;
    RefSetArgsFromSplice(1, args, aotyp, &alo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnableAloPart(object, alo);
    return ref;
}
