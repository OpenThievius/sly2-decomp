#include "sly2.h"
#include "cref.h"
#include "joy.h"
extern JOY g_joy;
extern "C" CRef CRef_RefCoerceF32(CRef *);
extern "C" void StartPadRecordPattern(JOY *pjoy, s32 rumk, f32 duration);

extern "C" CRef RefOpStartRumble(int carg, CRef *aref, void *pframe)
{
    JOY *pjoy = &g_joy;
    int rumk = aref[0].m_tag.m_n;
    {
        CRef refDuration = CRef_RefCoerceF32(&aref[1]);
        StartPadRecordPattern(pjoy, rumk, refDuration.m_tag.m_g);
    }
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    return refResult;
}
