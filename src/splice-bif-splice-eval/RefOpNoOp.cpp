#include "cref.h"
struct CFrame;
extern "C" CRef *RefOpNoOp(CRef *pref, int carg, CRef *aref, CFrame *pframe)
{
    pref->SetTag(TAGK_Void);
    return pref;
}
