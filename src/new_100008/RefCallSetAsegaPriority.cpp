#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct ASEGA;
void SetAsegaPriority(ASEGA *, int);

extern "C" CRef RefCallSetAsegaPriority(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {5};
    int priority;
    RefSetArgsFromSplice(1, args, aotyp, &priority);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetAsegaPriority((ASEGA *)object, priority);
    return ref;
}
