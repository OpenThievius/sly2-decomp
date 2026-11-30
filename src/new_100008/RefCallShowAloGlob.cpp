#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001F6978(BASIC *, int);

CRef RefCallShowAloGlob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    func_001F6978(object, value);
    return refResult;
}
