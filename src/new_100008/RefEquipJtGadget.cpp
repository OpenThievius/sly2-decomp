#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3F00;
extern "C" void EquipJtGadget(BASIC *, int, int);

CRef RefEquipJtGadget(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F00;
    int islot;
    int gadget;
    RefSetArgsFromSplice(2, args, &aotyp, &islot, &gadget);
    CRef result;
    result.SetTag(TAGK_Void);
    EquipJtGadget(object, islot, gadget);
    return result;
}
