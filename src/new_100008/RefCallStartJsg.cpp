#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JSG;
struct LO;
extern "C" void StartJsg(JSG *pjsg, LO *ploSubject);

extern "C" CRef RefCallStartJsg(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int psoSubject;
    RefSetArgsFromSplice(1, args, aotyp, &psoSubject);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartJsg((JSG *)object, (LO *)psoSubject);
    return ref;
}
