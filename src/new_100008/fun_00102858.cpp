#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B18;
extern "C" void func_00203CB8(BASIC *, int, int);

CRef func_00102858(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B18;
    int key;
    int arg;
    RefSetArgsFromSplice(2, args, &aotyp, &key, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    func_00203CB8(object, key, arg);
    return result;
}
