#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_0018DE18(BASIC *, int);

extern "C" CRef func_0010B510(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2012};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0018DE18(object, arg);
    return ref;
}
