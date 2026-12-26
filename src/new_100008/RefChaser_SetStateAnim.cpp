#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void Chaser_SetStateAnim(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A4088;

CRef RefChaser_SetStateAnim(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A4088;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Chaser_SetStateAnim(object, a, b, c);
    return ref;
}
