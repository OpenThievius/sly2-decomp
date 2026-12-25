#include "cref.h"

struct SW;
extern "C" {
void CancelSwTimedCall(SW *, int);
void SetTag__4CRef4TAGK(CRef *, int);
extern SW B_003DD490;
}

// Script built-in: cancels the timed call whose id RefOpScheduleCallback returned.
extern "C" CRef *RefOpCancelCallback(CRef *result, int count, CRef *arguments)
{
    CancelSwTimedCall(&B_003DD490, arguments[0].m_tag.m_n);
    SetTag__4CRef4TAGK(result, TAGK_Void);
    return result;
}
