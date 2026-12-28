#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct COIN;
extern "C" void func_001C7A10(COIN *coin, int meshShown);

extern "C" CRef func_0010BEE8(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int meshShown;
    RefSetArgsFromSplice(1, args, aotyp, &meshShown);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001C7A10((COIN *)object, meshShown);
    return ref;
}
