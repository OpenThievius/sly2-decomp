#include "sly2.h"
#include "vu0inline.h"
#include "crv.h"
struct ROPESIM {
    int g0; int g4; float gz; u8 unknown_0xC[0x20 - 0xC]; QW anchor0; QW anchor1; void *pxf0; void *pxf1; CRV *pcrv; int mode; int field_0x50;
    QW *apos; QW *avel; float *as; float drag; u8 unknown_0x64[0x6C - 0x64]; float k6c; float k70; u8 unknown_0x74[0x84 - 0x74]; int capacity; float dsNode;
};
extern "C" void InvalidateCrvCache(CRV *);
extern float g_2c3678;

void SetRopeSimLength(ROPESIM *prope, float length)
{
    CRV *pcrv = prope->pcrv;
    float *as = prope->as;
    int ccv = pcrv->ccv;
    if (length < as[ccv - 1]) {
        int index = ccv - 1;
    search:
        if (index >= 0) {
            if (!(prope->as[index] < length)) {
                index -= 1;
                goto search;
            }
        }
        index += 1;
        pcrv->ccv = index + 1;
        prope->as[index] = length;
    } else {
        int next = ccv;
        if (length < as[ccv - 2] + g_2c3678 * prope->dsNode) {
            as[ccv - 1] = length;
        } else {
            for (;;) {
                if (next >= prope->capacity)
                    goto full;
                next += 1;
                float one = 1.0f;
                prope->apos[next - 1] = prope->apos[next - 2];
                prope->avel[next - 1] = prope->avel[next - 2];
                prope->as[next - 1] = length;
                prope->pcrv->apos[next - 1] = prope->pcrv->apos[next - 2];
                prope->pcrv->as[next - 1] = prope->pcrv->as[next - 2];
                prope->as[next - 2] = prope->as[next - 3] + prope->dsNode;
                float base = prope->as[next - 3];
                float t = (prope->as[next - 2] - base) / (prope->as[next - 1] - base);
                float inverse = one - t;
                VectorHolder tHolder = VectorHolderFromFloat(t);
                VectorHolder inverseHolder = VectorHolderFromFloat(inverse);
                prope->apos[next - 2] = BlendX(inverseHolder.m_q, prope->apos[next - 3], tHolder.m_q, prope->apos[next - 1]);
                prope->avel[next - 2] = BlendX(inverseHolder.m_q, prope->avel[next - 3], tHolder.m_q, prope->avel[next - 1]);
                prope->pcrv->apos[next - 2] = BlendX(inverseHolder.m_q, prope->pcrv->apos[next - 3], tHolder.m_q, prope->pcrv->apos[next - 1]);
                prope->pcrv->as[next - 2] = inverse * prope->pcrv->as[next - 3] + t * prope->pcrv->as[next - 1];
                if (length < prope->as[next - 2] + g_2c3678 * prope->dsNode) {
                    prope->as[next - 1] = length;
                    goto done;
                }
            }
        }
        goto done;
    full:
        prope->mode = 0;
    done:
        prope->pcrv->ccv = next;
    }
    InvalidateCrvCache(prope->pcrv);
}
