#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void ShowHudLabel(BASIC *, int, float);
extern const ARGTYPES<2> RO_002A4030;

CRef RefShowHudLabel(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int first;
    float second;
    aotyp = RO_002A4030;
    RefSetArgsFromSplice(2, args, &aotyp, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ShowHudLabel(object, first, second);
    return ref;
}
