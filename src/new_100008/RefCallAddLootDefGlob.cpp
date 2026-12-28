#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct LOOT;
extern "C" void func_0013C448(LOOT *ploot, int slot);

extern "C" CRef RefCallAddLootDefGlob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0013C448((LOOT *)object, value);
    return ref;
}
