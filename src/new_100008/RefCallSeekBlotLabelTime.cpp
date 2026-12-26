#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void SeekBlotLabelTime(BASIC *, float, int);
extern const ARGTYPES<2> RO_002A3F70;

CRef RefCallSeekBlotLabelTime(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    float first;
    int second;
    aotyp = RO_002A3F70;
    RefSetArgsFromSplice(2, args, &aotyp, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SeekBlotLabelTime(object, first, second);
    return ref;
}
