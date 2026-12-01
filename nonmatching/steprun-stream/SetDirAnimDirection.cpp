#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct ASEGA_HANDLE { u8 unknown_0x0[0x14]; void *paseg; };
struct DIRCHOICE { void *paseg; u8 unknown_0x4[0xC]; QW direction; u32 word; u8 unknown_0x24[0xC]; };
struct DIRANIM {
    u8 unknown_0x0[0x10];
    QW direction;
    u32 root;
    ASEGA_HANDLE *phandle;
    DIRCHOICE *achoice;
    DIRCHOICE *pchoice;
    u32 grfapl;
    int fPrimary;
    int fSecondary;
};

extern "C" {
float *PeaFindAsegLabel(void *, int);
void ApplyAsegToHandle(void *, u32, u32, ASEGA_HANDLE **, float, float);
void SubscribeLoObject(void *, void *);
}
extern float g_2a8904;
extern float D_FLT_002C3DE4;

extern "C" void SetDirAnimDirection(DIRANIM *pdiranim, QW direction)
{
    VectorHolder normal;
    normal.m_q = ScaleByReciprocalX(direction, SqrtX(DotProduct(direction, direction)));
    float best = -3.4028235e38f;
    DIRCHOICE *pbest = 0;
    if (pdiranim->fPrimary != 0 || pdiranim->fSecondary != 0) {
        DIRCHOICE *pchoice = pdiranim->achoice;
        for (u32 index = 0; index < 4; index++, pchoice++) {
            if (pchoice->paseg != 0) {
                QW unit = ScaleByReciprocalX(pchoice->direction, SqrtX(SquaredLength(pchoice->direction)));
                float score = FloatFromWord(VectorWordX(DotProduct(normal.m_q, unit)));
                if (pchoice->paseg == pdiranim->phandle->paseg)
                    score *= D_FLT_002C3DE4;
                if (best < score) {
                    best = score;
                    pbest = pchoice;
                }
            }
        }
        if (pbest != pdiranim->pchoice) {
            float label = 0.0f;
            float *plabel;
            if (pdiranim->fPrimary != 0) {
                plabel = PeaFindAsegLabel(pbest->paseg, 0x17D);
            } else {
                plabel = PeaFindAsegLabel(pbest->paseg, 0x17F);
            }
            if (plabel != 0)
                label = *plabel;
            ApplyAsegToHandle(pbest->paseg, pdiranim->root, pdiranim->grfapl, &pdiranim->phandle, label, 1.0f);
            SubscribeLoObject(pdiranim->phandle, pdiranim);
            pdiranim->pchoice = pbest;
        }
    }
    VectorHolder scale = VectorHolderFromWord(pdiranim->pchoice->word);
    pdiranim->direction = VectorScaleX(normal.m_q, scale.m_q);
}
