#include "sly2.h"
#include "acr.h"
#include "memory_bez_api.h"
void func_0012CA68(ACRAXIS *acr, VECTOR *pos, VECTOR *vel, float t, float svt)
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
    int ikey = func_0012C708(acr, t);
    int o = ikey * 8;
    int o1 = o - 8;
    float **pp = acr->aaxis;
    int off = 0;
    do {
        float *apg = *pp;
        if (apg) {
            float *prev = (float *)((char *)apg + o1);
            float *key = (float *)((char *)apg + o);
            float tPrev = acr->atime[ikey - 1];
            EvaluateBezierFloat(acr->atime[ikey] - tPrev, t - tPrev, svt, prev[0], prev[1], key[0], key[1],
                pos ? (float *)((char *)pos + off) : 0, vel ? (float *)((char *)vel + off) : 0);
        }
        pp++;
        off += 4;
    } while (pp < &acr->aaxis[3]);
}
