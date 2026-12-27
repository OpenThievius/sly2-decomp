#include "cref.h"
#include "splicebuiltins.h"
#include "splice_bif_api.h"
struct CFrame;
extern "C" CRef RefOpAddO(int carg, CRef *aref, CFrame *pframe)
{
    return DispatchScriptObjectProperty(carg, aref, pframe, BUILTIN_ADD_OBJECT_OPTION);
}
