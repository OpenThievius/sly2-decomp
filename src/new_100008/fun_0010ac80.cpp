#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001421F8(BASIC *, int);

extern "C" CRef func_0010AC80(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int ptarget;
    RefSetArgsFromSplice(1, args, aotyp, &ptarget);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001421F8(object, ptarget);
    return ref;
}
