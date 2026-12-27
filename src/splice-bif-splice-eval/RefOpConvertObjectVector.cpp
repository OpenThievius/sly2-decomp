#include "types.h"
#include "cref.h"
struct LO;
extern "C" {
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
CRef RefOpConvertObjectVector(int carg, CRef *aref)
{
    CRef refResult;
    refResult.SetTag(TAGK_Vector);
    QW *pvecResult = (QW *)refResult.m_tag.m_pvector;
    *pvecResult = bevy_camera_follow_track_heading_weight((LO *)aref[0].m_tag.m_pbasic, (LO *)aref[1].m_tag.m_pbasic,
                                                          *(QW *)aref[2].m_tag.m_pvector);
    return refResult;
}
}
