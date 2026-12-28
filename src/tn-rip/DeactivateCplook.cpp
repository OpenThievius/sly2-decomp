#include "cplcy.h"
#include "jt.h"
#include "ambref.h"
#include "so.h"
extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void bevy_camera_cm_14d8d8(CM *pcm, float arg0, float arg1);
void DeactivateCplcy(struct CPLCY *policy, struct SO *pso, void *pv);
}

extern "C" void DeactivateCplook(CPLOOK *look, SO *soFocus, void *pv)
{
    ReleaseAmbRef(&look->ambience, 0.0f);
    ReleaseAmbRef(&look->field_0x38, 0.5f);
    if (FIsBasicDerivedFrom((BASIC *)look->active, CID_JT))
        bevy_camera_cm_14d8d8(&g_cm, look->radPan + 3.14159274f, -look->radTilt);
    else
        bevy_camera_cm_14d8d8(&g_cm, look->radPanSaved + 3.14159274f, -look->radTiltSaved);
    DeactivateCplcy(look, soFocus, pv);
}
