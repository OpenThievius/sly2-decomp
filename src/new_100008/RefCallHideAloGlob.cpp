#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SO;
extern "C" void HideAloGlob(SO *pso, s32 oid);

extern "C" CRef RefCallHideAloGlob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    HideAloGlob((SO *)object, oid);
    return ref;
}
