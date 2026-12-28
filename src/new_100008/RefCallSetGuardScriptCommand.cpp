#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct ZONEGUARD;
struct LO;
extern "C" void SetZoneGuardScriptCommand(ZONEGUARD *pguard, LO *ploCommand);

extern "C" CRef RefCallSetGuardScriptCommand(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2071};
    LO *ploCommand;
    RefSetArgsFromSplice(1, args, aotyp, &ploCommand);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetZoneGuardScriptCommand((ZONEGUARD *)object, ploCommand);
    return ref;
}
