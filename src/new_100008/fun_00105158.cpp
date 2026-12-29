#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BUTTON;
extern "C" const ARGTYPES<2> RO_002A3C08;
extern "C" void AddButtonTaskRequest(BUTTON *, int, int);

extern "C" CRef F105158(BUTTON *button, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C08;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddButtonTaskRequest(button, arg0, arg1);
    return ref;
}
