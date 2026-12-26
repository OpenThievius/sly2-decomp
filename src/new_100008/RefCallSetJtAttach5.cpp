#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void SetJtAttach5(BASIC *, int);

CRef RefCallSetJtAttach5(BASIC *object, int count, CRef *args)
{
    ARGTYPES<1> aotyp;
    aotyp.types[0] = 0x2002;
    int arg;
    RefSetArgsFromSplice(1, args, &aotyp, &arg);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    SetJtAttach5(object, arg);
    return refResult;
}
