#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct HUB;
extern "C" void AddHubEntry(HUB *hub, int sma, int button, int oid);
extern const ARGTYPES<3> RO_002A4038;

extern "C" CRef RefAddHubEntry(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A4038;
    int sma;
    int button;
    int oid;
    RefSetArgsFromSplice(3, args, &aotyp, &sma, &button, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddHubEntry((HUB *)object, sma, button, oid);
    return ref;
}
