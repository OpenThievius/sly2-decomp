#include "cref.h"

struct SW;
extern "C" {
void CancelSwTimedCall(SW *, int);
extern SW g_sw;
}

// Script built-in: cancels the timed call whose id ScheduleScriptCall returned.
extern "C" CRef *CancelScriptCall(CRef *result, int count, CRef *arguments)
{
    CancelSwTimedCall(&g_sw, arguments[0].m_tag.m_n);
    result->SetTag(TAGK_Void);
    return result;
}
