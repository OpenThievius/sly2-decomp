#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct SO;
extern "C" void ShowAloGlob(SO *pso, int oid);

extern "C" CRef RefCallShowAloGlob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ShowAloGlob((SO *)object, oid);
    return ref;
}
