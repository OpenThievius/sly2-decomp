#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void Grab_SetStateAnim(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A40A8;

extern "C" CRef RefGrab_SetStateAnim(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A40A8;
    int index;
    int first;
    int second;
    RefSetArgsFromSplice(3, args, &aotyp, &index, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Grab_SetStateAnim(object, index, first, second);
    return ref;
}
