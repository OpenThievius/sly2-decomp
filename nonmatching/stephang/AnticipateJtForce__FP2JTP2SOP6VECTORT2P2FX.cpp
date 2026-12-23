// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "vu0inline.h"

/* a vector in memory, 16-byte aligned: its lanes by index, or whole, moved to and from a vector register */
struct VECTORMEM {
    float ag[4];
    VECTORMEM &operator=(QW q)
    {
        *(QW *)this = q;
        return *this;
    }
    operator QW() const { return *(const QW *)this; }
} __attribute__((aligned(16)));

/* the effect of an impulse on an object: the change of its linear and of its angular velocity */
struct FX {
    VECTORMEM dv;
    VECTORMEM dw;
};

/* SO seen by its slot 69: the header declares the slot without its arguments, and this function's call shows them (an effect, a position, the
   velocity it gives there, written through the pointer) */
struct SOVELOCITYVIEW : LO {
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void GetFxVelocity(FX *pfx, QW pos, QW *pvel); /* 69: func_001FADD0 */
};

static inline VectorHolder HolderFromVector(QW vector)
{
    VectorHolder holder;
    holder.m_q = vector;
    return holder;
}

static inline float SignObject(int j)
{
    return j == 1 ? -1.0f : 1.0f;
}

extern "C" {
extern MATRIX3Q RO_002A2D00;
QW PosLoWorld(LO *plo);
void CroutDecomp__FiPfT1(int c, float *amat, float *afactor);
void CroutSolve__FiPfN21(int c, float *afactor, float *ab, float *ax);
}
QW DvFromImpulse(SO *pso, QW impulse);
QW DwFromImpulseAtPos(SO *pso, QW pos, QW impulse);

/* the forces on both objects (afx) that change the velocity between them at ppos by pdv: solves the 3x3 response to unit impulses */
extern "C" void AnticipateJtForce__FP2JTP2SOP6VECTORT2P2FX(JT *pjt, SO *psoOther, VECTORMEM *ppos, VECTORMEM *pdv, FX *afx)
{
    SO *apso[2];
    VECTOR apos[2];
    VECTOR impulse;
    FX aafx[2][3];
    VECTOR avel[2];
    VECTORMEM adv[3];
    float amat[3][3];
    float afactor[3][3];
    float ab[3];
    float ax[3];
    int i, j;

    apso[0] = pjt;
    apso[1] = psoOther;
    *(QW *)&apos[0] = PosLoWorld(pjt);
    *(QW *)&apos[1] = *(QW *)ppos;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            FX *pfx = &aafx[j][i];
            SO *pso = apso[j];
            *(QW *)&impulse = HolderFromVector(RO_002A2D00.row[i]).m_q;
            if (j == 1) {
                VectorHolder scale;
                scale = VectorHolderFromFloat(SignObject(j));
                *(QW *)&impulse = VectorScaleX(*(QW *)&impulse, scale.m_q);
            }
            aafx[j][i].dv = DvFromImpulse(pso, *(QW *)&impulse);
            aafx[j][i].dw = DwFromImpulseAtPos(pso, *(QW *)&apos[j], *(QW *)&impulse);
            ((SOVELOCITYVIEW *)pjt)->GetFxVelocity(pfx, *(QW *)ppos, (QW *)&avel[j]);
        }
        adv[i] = VectorSub(*(QW *)&avel[0], *(QW *)&avel[1]);
    }
    for (i = 0; i < 3; i++) {
        float *prow = amat[i];
        for (int k = 0; k < 3; k++)
            StoreLaneXWordMoved(prow + k, DotProductByReference(RO_002A2D00.row[k], *(QW *)&adv[i]));
        ab[i] = pdv->ag[i];
    }
    CroutDecomp__FiPfT1(3, &amat[0][0], &afactor[0][0]);
    CroutSolve__FiPfN21(3, &afactor[0][0], ab, ax);
    for (j = 0; j < 2; j++) {
        {
            VectorHolder scale0;
            scale0 = VectorHolderFromMemory(ax[0]); // retail: lw rX,off(rY); qmtc2.ni rX
            VectorHolder dv0;
            dv0 = HolderFromVector(aafx[j][0].dv);
            VectorHolder scale1;
            scale1 = VectorHolderFromMemory(ax[1]); // retail: lw rX,off(rY); qmtc2.ni rX
            VectorHolder dv1;
            dv1 = HolderFromVector(aafx[j][1].dv);
            VectorHolder scale2;
            scale2 = VectorHolderFromMemory(ax[2]); // retail: lw rX,off(rY); qmtc2.ni rX
            VectorHolder dv2;
            dv2 = HolderFromVector(aafx[j][2].dv);
            afx[j].dv = BlendThreeX(scale0.m_q, dv0.m_q, scale1.m_q, dv1.m_q, scale2.m_q, dv2.m_q);
        }
        {
            VectorHolder scale0;
            scale0 = VectorHolderFromMemory(ax[0]); // retail: lw rX,off(rY); qmtc2.ni rX
            VectorHolder dw0;
            dw0 = HolderFromVector(aafx[j][0].dw);
            VectorHolder scale1;
            scale1 = VectorHolderFromMemory(ax[1]); // retail: lw rX,off(rY); qmtc2.ni rX
            VectorHolder dw1;
            dw1 = HolderFromVector(aafx[j][1].dw);
            VectorHolder scale2;
            scale2 = VectorHolderFromMemory(ax[2]); // retail: lw rX,off(rY); qmtc2.ni rX
            VectorHolder dw2;
            dw2 = HolderFromVector(aafx[j][2].dw);
            afx[j].dw = BlendThreeX(scale0.m_q, dw0.m_q, scale1.m_q, dw1.m_q, scale2.m_q, dw2.m_q);
        }
    }
}
