#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct DPRIZE;
extern "C" void SetDprizeGlintOids(DPRIZE *pdprize, int oid0, int oid1, int oid2);
extern const ARGTYPES<3> RO_002A3B88;

extern "C" CRef func_0010BD10(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3B88;
    int oid0;
    int oid1;
    int oid2;
    RefSetArgsFromSplice(3, args, &aotyp, &oid0, &oid1, &oid2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetDprizeGlintOids((DPRIZE *)object, oid0, oid1, oid2);
    return ref;
}
