#include "cplcy.h"
#include "ambref.h"
#include "so.h"
extern "C" {
void SetResetFlag__FP2CM(void *);
void DeactivateCplcy(struct CPLCY *policy, struct SO *pso, void *pv);
void bevy_classes_k30_cam_deactivate_2(K30CAM *pcpz, SO *pso, void *pv)
{
    ReleaseAmbRef(&pcpz->field_0xC0, 0.0f);
    ReleaseAmbRef(&pcpz->field_0xC4, 0.5f);
    pcpz->field_0x10 = 0;
    pcpz->field_0x14 = 0;
    pcpz->active = 0;
    pcpz->minDistance = -1.0f;
    SetResetFlag__FP2CM(&g_cm);
    DeactivateCplcy(pcpz, pso, pv);
}
}
