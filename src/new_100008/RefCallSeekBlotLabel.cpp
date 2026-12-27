#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SeekBlotLabel(BASIC *, float, int);
extern const ARGTYPES<2> RO_002A3F70;

CRef RefCallSeekBlotLabel(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F70;
    float value;
    int oid;
    RefSetArgsFromSplice(2, args, &aotyp, &value, &oid);
    CRef result;
    result.SetTag(TAGK_Void);
    SeekBlotLabel(object, value, oid);
    return result;
}
