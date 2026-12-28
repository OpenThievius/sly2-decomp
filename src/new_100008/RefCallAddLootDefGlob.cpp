#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void func_0013C448(BASIC *, int);

extern "C" CRef RefCallAddLootDefGlob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0013C448(object, value);
    return ref;
}
