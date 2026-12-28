#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B98;
extern "C" void func_0020AF38(BASIC *, int pdata, int grf);
extern "C" CRef func_00104408(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B98;
    int pdata;
    int grf;
    RefSetArgsFromSplice(2, args, &aotyp, &pdata, &grf);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0020AF38(object, pdata, grf);
    return ref;
}
