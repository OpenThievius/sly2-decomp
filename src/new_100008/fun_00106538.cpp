#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3B98;
extern "C" void AddScriptAnim(void *, int, int);

extern "C" CRef F106538(void *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B98;
    int arg;
    int value;
    RefSetArgsFromSplice(2, args, &aotyp, &arg, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddScriptAnim(object, arg, value);
    return ref;
}
