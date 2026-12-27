#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct ASEGA;
void SetAsegaPriority(ASEGA *, int);

CRef RefCallSetAsegaPriority(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {5};
    int priority;
    RefSetArgsFromSplice(1, args, aotyp, &priority);
    CRef result;
    result.SetTag(TAGK_Void);
    SetAsegaPriority((ASEGA *)object, priority);
    return result;
}
