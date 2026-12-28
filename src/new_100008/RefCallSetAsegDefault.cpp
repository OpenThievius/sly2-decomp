#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct ASEG;
extern "C" void SetAsegDefault(ASEG *paseg, int grfapl, float tLocal, float svtLocal);
extern const ARGTYPES<3> RO_002A3AD0;

extern "C" CRef RefCallSetAsegDefault(BASIC *object, int count, CRef *args)
{
    float x;
    float y;
    int value;
    ARGTYPES<3> aotyp = RO_002A3AD0;
    RefSetArgsFromSplice(3, args, &aotyp, &x, &y, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetAsegDefault((ASEG *)object, value, x, y);
    return ref;
}
