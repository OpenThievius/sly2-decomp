#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddScriptAseg(void *, int oid);

extern "C" CRef RefCallAddScriptAseg(void *pscript, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddScriptAseg(pscript, oid);
    return ref;
}
