#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SO;
extern "C" void DisableAloPart(SO *pso, int alo);

extern "C" CRef RefCallDisableAloPart(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int alo;
    RefSetArgsFromSplice(1, args, aotyp, &alo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    DisableAloPart((SO *)object, alo);
    return ref;
}
