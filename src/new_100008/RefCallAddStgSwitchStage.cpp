#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void AddStgSwitchStage(STGSWITCH *, int id);

extern "C" CRef RefCallAddStgSwitchStage(STGSWITCH *stgswitch, int count, CRef *args)
{
    int aotyp[1] = {6};
    int id;
    RefSetArgsFromSplice(1, args, aotyp, &id);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgSwitchStage(stgswitch, id);
    return ref;
}
