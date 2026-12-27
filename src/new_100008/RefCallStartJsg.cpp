#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StartJsg(BASIC *, int);

extern "C" CRef RefCallStartJsg(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int psoSubject;
    RefSetArgsFromSplice(1, args, aotyp, &psoSubject);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartJsg(object, psoSubject);
    return ref;
}
