#include "cref.h"
struct CFrame;
extern "C" CRef *DispatchScriptObjectProperty(CRef *, int, CRef *, CFrame *, int);
extern "C" CRef *RefOpSetO(CRef *pref, int carg, CRef *aref, CFrame *pframe)
{
    DispatchScriptObjectProperty(pref, carg, aref, pframe, 0x6E);
    return pref;
}
