#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3F00;
struct JT;
extern "C" void EquipJtGadget(JT *jt, unsigned slot, int gadget);

extern "C" CRef RefEquipJtGadget(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F00;
    int islot;
    int gadget;
    RefSetArgsFromSplice(2, args, &aotyp, &islot, &gadget);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EquipJtGadget((JT *)object, islot, gadget);
    return ref;
}
