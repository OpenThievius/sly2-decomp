#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001C7A10(BASIC *, int);

CRef func_0010BEE8(BASIC *object, int count, CRef *args)
{
    ARGTYPES<1> aotyp;
    aotyp.types[0] = 6;
    int arg;
    RefSetArgsFromSplice(1, args, &aotyp, &arg);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    func_001C7A10(object, arg);
    return refResult;
}
