#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddBrkTouchClass(BASIC *, int);

CRef func_0010B9E8(BASIC *object, int count, CRef *args)
{
    ARGTYPES<1> aotyp;
    aotyp.types[0] = 6;
    int arg;
    RefSetArgsFromSplice(1, args, &aotyp, &arg);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddBrkTouchClass(object, arg);
    return refResult;
}
