#include "sly2.h"
#include "cref.h"
#include "po.h"
#include "refsplice.h"

CRef func_0010BC88(PO *object, int count, CRef *args)
{
    ARGTYPES<1> aotyp;
    aotyp.types[0] = 0x1011;
    int arg;
    CRef refResult = RefSetArgsFromSplice(1, args, &aotyp, &arg);
    int value = object->FInvulnerable(arg);
    refResult.SetBool(value != 0);
    return refResult;
}
