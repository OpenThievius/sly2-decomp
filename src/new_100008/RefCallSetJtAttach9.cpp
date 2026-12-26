#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void SetJtAttach9(BASIC *, int);

CRef RefCallSetJtAttach9(BASIC *object, int count, CRef *args)
{
    ARGTYPES<1> aotyp;
    aotyp.types[0] = 0x2002;
    int arg;
    RefSetArgsFromSplice(1, args, &aotyp, &arg);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    SetJtAttach9(object, arg);
    return refResult;
}
