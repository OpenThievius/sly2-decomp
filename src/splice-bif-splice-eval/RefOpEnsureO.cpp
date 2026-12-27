#include "cref.h"
#include "splicebuiltins.h"
struct CFrame;
extern "C" CRef DispatchScriptObjectProperty(int, CRef *, CFrame *, int);
extern "C" CRef RefOpEnsureO(int carg, CRef *aref, CFrame *pframe)
{
    return DispatchScriptObjectProperty(carg, aref, pframe, BUILTIN_ENSURE_OBJECT_OPTION);
}
