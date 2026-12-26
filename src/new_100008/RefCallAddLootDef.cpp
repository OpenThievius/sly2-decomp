#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_0013C3B8(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3F78;

CRef RefCallAddLootDef(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3F78;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0013C3B8(object, a, b, c);
    return ref;
}
