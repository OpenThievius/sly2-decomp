#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SeekBlotLabelTime(BASIC *, float, int);
extern const ARGTYPES<2> RO_002A3F70;

extern "C" CRef RefCallSeekBlotLabelTime(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F70;
    float time;
    int label;
    RefSetArgsFromSplice(2, args, &aotyp, &time, &label);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SeekBlotLabelTime(object, time, label);
    return ref;
}
