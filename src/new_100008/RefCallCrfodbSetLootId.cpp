#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void Crfodb_SetLootId(BASIC *, int idLoot);

extern "C" CRef RefCallCrfodbSetLootId(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int idLoot;
    RefSetArgsFromSplice(1, args, aotyp, &idLoot);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Crfodb_SetLootId(object, idLoot);
    return ref;
}
