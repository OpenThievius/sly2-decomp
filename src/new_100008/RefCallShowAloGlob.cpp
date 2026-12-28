#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void ShowAloGlob(BASIC *, int);

extern "C" CRef RefCallShowAloGlob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ShowAloGlob(object, oid);
    return ref;
}
