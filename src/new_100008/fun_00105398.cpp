#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3B98;
extern "C" void AddVolbtnOffAseg(void *, int, int);

extern "C" CRef F105398(void *self, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B98;
    int first;
    int second;
    RefSetArgsFromSplice(2, args, &aotyp, &first, &second);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddVolbtnOffAseg(self, first, second);
    return refResult;
}
