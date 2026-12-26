#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void Mount_SetStateAnim(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A4078;

CRef RefCall1800D8(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A4078;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Mount_SetStateAnim(object, a, b, c);
    return ref;
}
