#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;

extern "C" void func_001FF108(BASIC *, int, float, int);
extern const ARGTYPES<3> RO_002A3F30;

CRef func_0010C120(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    float b;
    int c;
    aotyp = RO_002A3F30;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001FF108(object, a, b, c);
    return ref;
}
