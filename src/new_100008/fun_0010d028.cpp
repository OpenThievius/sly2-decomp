#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001F6B48(BASIC *, int alo);

extern "C" CRef func_0010D028(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int alo;
    RefSetArgsFromSplice(1, args, aotyp, &alo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F6B48(object, alo);
    return ref;
}
