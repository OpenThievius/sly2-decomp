#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001421A0(BASIC *, int);

extern "C" CRef func_0010ABF8(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    int ptarget;
    RefSetArgsFromSplice(1, args, aotyp, &ptarget);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001421A0(object, ptarget);
    return ref;
}
