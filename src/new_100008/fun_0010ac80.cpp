#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001421F8(BASIC *, int);

CRef func_0010AC80(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001421F8(object, arg);
    return ref;
}
