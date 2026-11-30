#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void Crfodb_SetLootId(BASIC *, int);

CRef RefCallCrfodbSetLootId(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    Crfodb_SetLootId(object, value);
    return refResult;
}
