#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SetJtAttach9(BASIC *, int);

extern "C" CRef RefCallSetJtAttach9(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int ptarget;
    RefSetArgsFromSplice(1, args, aotyp, &ptarget);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJtAttach9(object, ptarget);
    return ref;
}
