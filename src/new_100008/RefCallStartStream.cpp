#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B08;
extern "C" BASIC *StartStream(BASIC *, int, int);

extern "C" CRef RefCallStartStream(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B08;
    int id;
    int noSubtitle;
    CRef ref = RefSetArgsFromSplice(2, args, &aotyp, &id, &noSubtitle);
    ref.SetBasic(StartStream(object, id, noSubtitle));
    return ref;
}
