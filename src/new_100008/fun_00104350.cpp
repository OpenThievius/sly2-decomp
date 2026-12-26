#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void SetGuardAimOids(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3B88;

CRef Thunk_104350(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3B88;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetGuardAimOids(object, a, b, c);
    return ref;
}
