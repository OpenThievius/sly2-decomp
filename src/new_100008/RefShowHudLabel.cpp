#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void ShowHudLabel(BASIC *, int, float);
extern const ARGTYPES<2> RO_002A4030;

extern "C" CRef RefShowHudLabel(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A4030;
    int id;
    float value;
    RefSetArgsFromSplice(2, args, &aotyp, &id, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ShowHudLabel(object, id, value);
    return ref;
}
