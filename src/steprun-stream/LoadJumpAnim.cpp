#include "types.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "chn.h"
#include "guard.h"

extern "C" {
CHN *PchnFindAseg(void *paseg, int owner, int, int);
float *PeaFindAsegLabel(void *paseg, int label);
void *PloFindSwObject_thunk(void *, int, int, int);
extern char B_003DD490;

/* finds the jump's animation and works out, from its labels and its curve, when it leaves the ground and lands, how far it goes and the gravity */
void LoadJumpAnim(JUMPANIM *pjumpanim, int owner) {
    VECTOR positions[3];
    if ((pjumpanim->fLoaded == 0) && ((pjumpanim->pobject != 0) || (pjumpanim->pobject = PloFindSwObject_thunk(&B_003DD490, 4, pjumpanim->field_0x0, owner), (pjumpanim->pobject != 0)))) {
        float *label_a = PeaFindAsegLabel(pjumpanim->pobject, 0x22);
        if (label_a != 0) {
            float *label_b = PeaFindAsegLabel(pjumpanim->pobject, 0x23);
            if (label_b != 0) {
                float *label_c = PeaFindAsegLabel(pjumpanim->pobject, 0x24);
                if (label_c != 0) {
                    float value_a = *label_a;
                    pjumpanim->tSeek1 = value_a;
                    float value_b = *label_b;
                    pjumpanim->tSeek2 = value_b;
                    float value_c = *label_c;
                    pjumpanim->tSeek3 = value_c;
                    pjumpanim->dtMin = value_c - value_b;
                    pjumpanim->dtFlight = value_c - value_a;
                    CHN *pchn = PchnFindAseg(pjumpanim->pobject, owner, 1, 1);
                    if (pchn != 0) {
                        pchn->curve->Eval(pjumpanim->tSeek1, 1.0f, (QW *)&positions[0], 0);
                        pchn->curve->Eval(pjumpanim->tSeek3, 1.0f, (QW *)&positions[1], 0);
                        float start = pjumpanim->tSeek1;
                        float finish = pjumpanim->tSeek3;
                        QW lengthLane = SqrtX(SquaredLengthXy(VectorSub(*(QW *)&positions[0], *(QW *)&positions[1])));
                        float half = (finish - start) * 0.5f;
                        StoreLaneXWord(&pjumpanim->distance, lengthLane);
                        pchn->curve->Eval(start + half, 1.0f, (QW *)&positions[2], 0);
                        VECTOR *pgravity = (VECTOR *)&pjumpanim->vGravity;
                        pgravity->x = 0.0f;
                        pgravity->y = 0.0f;
                        float zEnd = positions[2].z;
                        float zStart = positions[0].z;
                        pgravity->z = (zStart - zEnd) / (half * half * 0.5f);
                    }
                    pjumpanim->fLoaded = 1;
                }
            }
        }
    }
}
}
