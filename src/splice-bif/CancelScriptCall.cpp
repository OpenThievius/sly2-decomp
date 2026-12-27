#include "cref.h"

struct SW;
extern "C" {
void CancelSwTimedCall(SW *, int);
extern SW B_003DD490;
}

// Script built-in: cancels the timed call whose id ScheduleScriptCall returned.
extern "C" CRef *CancelScriptCall(CRef *result, int count, CRef *arguments)
{
    CancelSwTimedCall(&B_003DD490, arguments[0].m_tag.m_n);
    result->SetTag(TAGK_Void);
    return result;
}
