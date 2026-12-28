#include "sly2.h"
#include "acr.h"
#include "acr_api.h"
#include "memory_bez_api.h"
extern "C" void EvaluateAcrbAxis(ACRAXIS *acr, VECTOR *pos, VECTOR *vel, float t, float svt)
{
    if (pos)
        *pos = *(VECTOR *)acr->adefault;
    if (vel) {
        vel->z = 0.0f;
        vel->y = 0.0f;
        vel->x = 0.0f;
    }
    if (acr->ckey == 0)
        return;
    int ikey = IkeyFindAcrbAxis(acr, t);
    for (unsigned int iaxis = 0; iaxis < 3; iaxis++) {
        float *apg = acr->aaxis[iaxis];
        if (apg) {
            float *prev = &apg[ikey * 3 - 3];
            float *key = &apg[ikey * 3];
            float tPrev = acr->atime[ikey - 1];
            EvaluateBezierFloat(acr->atime[ikey] - tPrev, t - tPrev, svt, prev[0], prev[2], key[0], key[1],
                pos ? (float *)pos + iaxis : 0, vel ? (float *)vel + iaxis : 0);
        }
    }
}
