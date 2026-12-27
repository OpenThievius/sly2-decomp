#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddJsgContext(JSG *, int);

extern "C" CRef RefCallAddJsgContext(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {6};
    int arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJsgContext(jsg, arg0);
    return ref;
}
