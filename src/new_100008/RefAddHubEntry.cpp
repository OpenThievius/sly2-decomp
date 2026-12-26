#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddHubEntry(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A4038;

CRef RefAddHubEntry(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A4038;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddHubEntry(object, a, b, c);
    return ref;
}
