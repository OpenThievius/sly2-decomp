#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B08;
extern "C" BASIC *StartStream(BASIC *, int, int);

CRef RefCallStartStream(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B08;
    int arg1;
    int arg2;
    CRef result = RefSetArgsFromSplice(2, args, &aotyp, &arg1, &arg2);
    result.SetBasic(StartStream(object, arg1, arg2));
    return result;
}
