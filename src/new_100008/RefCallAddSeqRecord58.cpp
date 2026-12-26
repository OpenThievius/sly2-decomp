#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001E1A90(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3C88;

CRef RefCallAddSeqRecord58(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3C88;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E1A90(object, a, b, c);
    return ref;
}
