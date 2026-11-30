#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct AOT { int v[7]; };
extern "C" void AddSeqRecordRetractMusic(BASIC *, int);

extern "C" CRef RefCallRetractMusic(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x13};
    int a;
    RefSetArgsFromSplice(1, args, (const AOT *)aotyp, &a);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordRetractMusic(object, a);
    return refResult;
}
