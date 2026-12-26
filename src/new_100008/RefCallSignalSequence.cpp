#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3C70;
extern "C" void AddSeqRecordSignalSequence(void *, int, int);
extern "C" CRef RefCallSignalSequence(void *self, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int first, second;
    RefSetArgsFromSplice(2, args, &aotyp, &first, &second);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordSignalSequence(self, first, second);
    return refResult;
}
