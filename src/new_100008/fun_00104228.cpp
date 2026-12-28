#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct LO;
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B80;
extern "C" void SetSensorLoState(BASIC *, LO *plo, int state);
extern "C" CRef func_00104228(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B80;
    LO *plo;
    int state;
    RefSetArgsFromSplice(2, args, &aotyp, &plo, &state);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetSensorLoState(object, plo, state);
    return ref;
}
