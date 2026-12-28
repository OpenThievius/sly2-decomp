#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SetJtAttach5(BASIC *, int);

extern "C" CRef RefCallSetJtAttach5(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int ptarget;
    RefSetArgsFromSplice(1, args, aotyp, &ptarget);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJtAttach5(object, ptarget);
    return ref;
}
