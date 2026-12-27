#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SeekBlotLabelTime(BASIC *, float, int);
extern const ARGTYPES<2> RO_002A3F70;

CRef RefCallSeekBlotLabelTime(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F70;
    float t;
    int oid;
    RefSetArgsFromSplice(2, args, &aotyp, &t, &oid);
    CRef result;
    result.SetTag(TAGK_Void);
    SeekBlotLabelTime(object, t, oid);
    return result;
}
