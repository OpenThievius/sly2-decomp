#include "sly2.h"
#include "lo.h"
#include "jt.h"
#include "so.h"
#include "sw.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"

struct TARGET;
struct TOBJ : LO {
    u8 unknown_0x50[0x90];
    TOBJ *next;
    u8 unknown_0xE4[4];
    u32 grf;
};
extern "C" {
QW PosLoWorld(LO *);
MATRIX3Q LoadRotateMatrixRad(QW, float);
QW ConvertAloPos(LO *, int, QW);
void PredictXfTransform(void *, void *, float, MATRIX4 *, void *);
void ClosestPointOnSegment(QW, QW, QW, void *, float *, float *);
LO *PloFindSwObjectByClass(SW *, unsigned, int, LO *);
float RadNormalize__Ff(float);
float atan2f(float, float);
}
extern QW g_2a2dc0;
extern TOBJ *B_003E13B4;
extern SW B_003DD490;
extern float D_002BF4B8[2];

void ChooseJtAttackTarget__FP2JTiP6VECTORffPP6TARGETT2(JT *jt, int grf, QW *poffset, float radHeading, float dt, TARGET **pptarget, QW *pvecDir, float radMax)
{
    struct {
        MATRIX3Q heading;
        QW posLead;
        QW posConv;
        QW posAim;
        QW aimMinus;
        QW posTarget;
        MATRIX4 pred;
        QW outVec;
    } l;
    TOBJ *best = 0;
    float sBest = 300.0f;
    struct {
        MATRIX4 local;
        float closest[2];
        QW posJt;
        VectorHolder scale;
        QW spill;
    } m;
    m.scale.m_q = QuadFromFloat(dt);
    MATRIX3Q built = LoadRotateMatrixRad(g_2a2dc0, radHeading);
    l.heading = built;
    m.posJt = PosLoWorld(jt);
    QW velocity = jt->GetVelocityVec();
    l.posLead = ScaleAddX(m.posJt, velocity, m.scale.m_q);
    l.posConv = ConvertAloPos(jt, 0, *poffset);
    l.posAim = VectorAdd(TransformVector(*poffset, l.heading.row[0], l.heading.row[1], l.heading.row[2]), l.posLead);
    l.aimMinus = VectorSub(l.posAim, l.posConv);
    for (TOBJ *obj = B_003E13B4; obj; obj = obj->next) {
        if (!(obj->grf & grf))
            continue;
        l.posTarget = PosLoWorld(obj);
        void *xf = obj->Slot32(&m.local);
        PredictXfTransform(xf, 0, dt, &l.pred, 0);
        QW posSub = TransformPoint(m.local.row[3], l.pred.row[0], l.pred.row[1], l.pred.row[2], l.pred.row[3]);
        ClosestPointOnSegment(l.posAim, l.posTarget, posSub, 0, &m.closest[0], &m.closest[1]);
        if (PloFindSwObjectByClass(&B_003DD490, 3, 0x33, obj))
            m.closest[1] = m.closest[1] + D_002BF4B8[0];
        if (m.closest[1] < sBest) {
            QW posTargetCopy = l.posTarget;
            QW posJt2 = PosLoWorld(jt);
            built.row[0] = VectorSub(posTargetCopy, posJt2);
            float angle = atan2f(((float *)&built.row[0])[1], ((float *)&built.row[0])[0]);
            float rel = RadNormalize__Ff(angle - radHeading);
            float mag = rel < 0 ? -rel : rel;
            if (radMax < mag)
                continue;
            best = obj;
            l.outVec = VectorSub(l.pred.row[3], l.posLead);
            sBest = m.closest[1];
        }
    }
    *pptarget = (TARGET *)best;
    *pvecDir = l.outVec;
}
