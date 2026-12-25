#include "cref.h"
struct CFrame;
extern "C" CRef *DispatchScriptObjectProperty(CRef *, int, CRef *, CFrame *, int);
extern "C" CRef *RefOpAddO(CRef *pref, int carg, CRef *aref, CFrame *pframe)
{
    DispatchScriptObjectProperty(pref, carg, aref, pframe, 0x6C);
    return pref;
}
