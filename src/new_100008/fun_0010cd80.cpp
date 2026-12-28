#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001F6AC8(BASIC *, int alo);

extern "C" CRef func_0010CD80(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int alo;
    RefSetArgsFromSplice(1, args, aotyp, &alo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F6AC8(object, alo);
    return ref;
}
