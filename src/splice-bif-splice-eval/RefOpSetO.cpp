#include "cref.h"
#include "splicebuiltins.h"
#include "splice_bif_api.h"
struct CFrame;
extern "C" CRef RefOpSetO(int carg, CRef *aref, CFrame *pframe)
{
    return DispatchScriptObjectProperty(carg, aref, pframe, BUILTIN_SET_OBJECT_OPTION);
}
