#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3B18;
extern "C" void AddSeqRecordWait(void *, int, int);

extern "C" CRef RefCallWait(void *self, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B18;
    int first;
    int second;
    RefSetArgsFromSplice(2, args, &aotyp, &first, &second);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordWait(self, first, second);
    return refResult;
}
