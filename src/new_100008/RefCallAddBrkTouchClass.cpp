#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct BRK;
extern "C" void AddBrkTouchClass(BRK *pbrk, int cid);

extern "C" CRef RefCallAddBrkTouchClass(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int cid;
    RefSetArgsFromSplice(1, args, aotyp, &cid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddBrkTouchClass((BRK *)object, cid);
    return ref;
}
