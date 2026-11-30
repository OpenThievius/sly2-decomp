#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_00170C00(BASIC *, int);

CRef func_00105F88(BASIC *object, int count, CRef *args)
{
    int aotyp = 6;
    int value;
    RefSetArgsFromSplice(1, args, &aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    func_00170C00(object, value);
    return refResult;
}
