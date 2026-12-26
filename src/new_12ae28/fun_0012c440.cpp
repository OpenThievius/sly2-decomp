#include "sly2.h"
#include "acr.h"
extern "C" {
int func_0012C0E0(ACRAXIS *acr, float t);
void EvaluateBezierFloat(float a, float b, float c, float d, float e, float f, float g, float *pos, float *vel);
}
void func_0012C440(ACRAXIS *acr, VECTOR *pos, VECTOR *vel, float t, float svt)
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
    int ikey = func_0012C0E0(acr, t);
    int o = ikey * 12;
    int o1 = o - 12;
    float **pp = acr->aaxis;
    int off = 0;
    do {
        float *apg = *pp;
        if (apg) {
            float *prev = (float *)((char *)apg + o1);
            float *key = (float *)((char *)apg + o);
            float tPrev = acr->atime[ikey - 1];
            EvaluateBezierFloat(acr->atime[ikey] - tPrev, t - tPrev, svt, prev[0], prev[2], key[0], key[1],
                pos ? (float *)((char *)pos + off) : 0, vel ? (float *)((char *)vel + off) : 0);
        }
        pp++;
        off += 4;
    } while (pp < &acr->aaxis[3]);
}
