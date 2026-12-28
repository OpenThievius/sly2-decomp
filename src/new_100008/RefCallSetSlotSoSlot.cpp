#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct SLOTSO;
extern "C" void SetSlotSoSlot(SLOTSO *pso, s32 state, s32 oid, s32 def);
extern const ARGTYPES<3> RO_002A3F50;

extern "C" CRef RefCallSetSlotSoSlot(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3F50;
    int index;
    int value;
    int extra;
    RefSetArgsFromSplice(3, args, &aotyp, &index, &value, &extra);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetSlotSoSlot((SLOTSO *)object, index, value, extra);
    return ref;
}
