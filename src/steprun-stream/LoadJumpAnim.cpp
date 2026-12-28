#include "types.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "chn.h"
#include "guard.h"
#include "asega.h"
struct SW;

extern "C" {
ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly);
ASEGEVENT *PeaFindAsegLabel(ASEG *paseg, int id);
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern SW g_sw;

/* finds the jump's animation and works out, from its labels and its curve, when it leaves the ground and lands, how far it goes and the gravity */
void LoadJumpAnim(JUMPANIM *pjumpanim, LO *owner) {
    VECTOR positions[3];
    if (pjumpanim->fLoaded == 0 &&
        (pjumpanim->pobject != 0 ||
         (pjumpanim->pobject = PloFindSwObject_thunk(&g_sw, 4, pjumpanim->field_0x0, owner), pjumpanim->pobject != 0))) {
        ASEGEVENT *plabelStart = PeaFindAsegLabel((ASEG *)pjumpanim->pobject, 0x22);
        if (plabelStart != 0) {
            ASEGEVENT *plabelSeek2 = PeaFindAsegLabel((ASEG *)pjumpanim->pobject, 0x23);
            if (plabelSeek2 != 0) {
                ASEGEVENT *plabelSeek3 = PeaFindAsegLabel((ASEG *)pjumpanim->pobject, 0x24);
                if (plabelSeek3 != 0) {
                    float tSeek1 = plabelStart->tLocal;
                    pjumpanim->tSeek1 = tSeek1;
                    float tSeek2 = plabelSeek2->tLocal;
                    pjumpanim->tSeek2 = tSeek2;
                    float tSeek3 = plabelSeek3->tLocal;
                    pjumpanim->tSeek3 = tSeek3;
                    pjumpanim->dtMin = tSeek3 - tSeek2;
                    pjumpanim->dtFlight = tSeek3 - tSeek1;
                    CHN *pchn = (CHN *)PchnFindAseg((ASEG *)pjumpanim->pobject, (SO *)owner, 1, 1);
                    if (pchn != 0) {
                        pchn->curve->Eval(pjumpanim->tSeek1, 1.0f, (QW *)&positions[0], 0);
                        pchn->curve->Eval(pjumpanim->tSeek3, 1.0f, (QW *)&positions[1], 0);
                        float tStart = pjumpanim->tSeek1;
                        float tEnd = pjumpanim->tSeek3;
                        QW length = SqrtX(SquaredLengthXy(VectorSub(*(QW *)&positions[0], *(QW *)&positions[1])));
                        float dtHalf = (tEnd - tStart) * 0.5f;
                        StoreLaneXWord(&pjumpanim->distance, length);
                        pchn->curve->Eval(tStart + dtHalf, 1.0f, (QW *)&positions[2], 0);
                        VECTOR *pgravity = (VECTOR *)&pjumpanim->vGravity;
                        pgravity->x = 0.0f;
                        pgravity->y = 0.0f;
                        float zEnd = positions[2].z;
                        float zStart = positions[0].z;
                        pgravity->z = (zStart - zEnd) / (dtHalf * dtHalf * 0.5f);
                    }
                    pjumpanim->fLoaded = 1;
                }
            }
        }
    }
}
}
