// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "dprize.h"
#include "asega.h"
#include "clock.h"
#include "cm.h"
#include "goals.h"
#include "matrix3q.h"
#include "sma.h"
#include "sw.h"
#include "vu0inline.h"
#include "vu0class.h"
#include "xf.h"

extern "C" {
extern SW B_003DD490;
extern CM B_002DDF40;
extern QW g_2a2dc0;
extern float D_002C0D4C;
void ProjectSoTransform(SO *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
MATRIX3Q LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(QW);
void *__as__6VECTORG9VU_VECTOR(void *, QW);
}

/* the length of a clock's current frame */
// steer-ok: retail keeps the address of g_2dded0 in a register and loads dt through it; reading the field directly scores 23
static inline const f32 &StepSeconds(const CLOCK *pclock)
{
    return pclock->dt;
}

static inline void SetXfPos(XF *pxf, QW pos)
{
    __as__6VECTORG9VU_VECTOR(&pxf->mat.row[3], pos);
    pxf->mat.mat[3][3] = 1.0f;
}

static inline void SetXfMat(XF *pxf, const MATRIX3Q &mat)
{
    *(MATRIX3Q *)&pxf->mat = mat;
    pxf->mat.mat[2][3] = 0.0f;
    pxf->mat.mat[1][3] = 0.0f;
    pxf->mat.mat[0][3] = 0.0f;
}

/* v in the frame of mat, out into the frame mat is given in */
static inline QW RotateByMatrix(QW v, const MATRIX3Q &mat)
{
    return TransformVector(v, mat.row[0], mat.row[1], mat.row[2]);
}

/* A dropped prize's transform (slot 17): its spawn point moves by its own velocity, and its animation's two curves (position and angles) are
   applied in a frame that faces the camera */
extern "C" void ProjectDprizeTransform(DPRIZE *self)
{
    if (self->dprizes == 6) {
        ProjectSoTransform(self);
        return;
    }
    float damping;
    if (self->dprizes == 0 || self->dprizes == 5)
        damping = D_002C0D4C * StepSeconds(&g_2dded0) + 1.0f;
    else
        damping = 1.0f;
    *(QW *)&self->velocity = BlendX(VectorHolderFromFloat(damping).m_q, *(QW *)&self->velocity,
                                    VectorHolderFromMemory(StepSeconds(&g_2dded0)).m_q, self->field_0x190); // retail: lw rX,off(rY); qmtc2.ni rX
    self->posSpawn = ScaleAddX(self->posSpawn, *(QW *)&self->velocity, VectorHolderFromMemory(StepSeconds(&g_2dded0)).m_q); // retail: lw rX,off(rY); qmtc2.ni rX
    SetXfPos(self->pxfLinear, self->posSpawn);
    self->pxfLinear->vel = *(QW *)&self->velocity;
    int generation = ++B_003DD490.generation;
    self->pxfLinear->generation = generation;
    if (self->psma && self->psma->pasega) {
        ASEGA *pasega = self->psma->pasega;
        ASEG *paseg = pasega->paseg;
        ASEGANIM *panimPos = 0;
        ASEGANIM *panimRad = 0;
        for (int ichn = 0; ichn < paseg->cchn; ichn++) {
            ASEGCHN *pchn = &paseg->achn[ichn];
            if ((pchn->grf & 0x40000000) && pchn->oid == self->oid) {
                XF *pxf = (XF *)self->PxfFromRef(pchn->ixf);
                if (pxf == self->pxfLinear)
                    panimPos = pchn->panim;
                else if (pxf == self->pxfAngular)
                    panimRad = pchn->panim;
                if (panimPos && panimRad)
                    break;
            }
        }
        if (panimPos || panimRad) {
            VECTORQW direction;
            VECTORQW pos;
            VECTORQW vel;
            VECTORQW rad;
            VECTORQW drad;
            MATRIX3Q mat;
            MATRIX3Q matRad;
            direction.q = VectorSub(B_002DDF40.mat.row[3], self->pxfLinear->mat.row[3]);
            direction.f[2] = 0.0f;
            mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(direction.q, g_2a2dc0);
            if (panimPos) {
                panimPos->GetValues(pasega->tLocal, pasega->svtLocal, pos.f, vel.f);
                XF *pxf = self->pxfLinear;
                SetXfPos(pxf, VectorAdd(pxf->mat.row[3], RotateByMatrix(pos.q, mat)));
                self->pxfLinear->vel = VectorAdd(self->pxfLinear->vel, RotateByMatrix(vel.q, mat));
                int generation = ++B_003DD490.generation;
                self->pxfLinear->generation = generation;
            }
            if (panimRad) {
                panimRad->GetValues(pasega->tLocal, pasega->svtLocal, rad.f, drad.f);
                matRad = LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(rad.q);
                SetXfMat(self->pxfAngular, TransformRows3(matRad, mat));
                XF *pxf = self->pxfAngular;
                pxf->vel = RotateByMatrix(drad.q, mat);
                int generation = ++B_003DD490.generation;
                self->pxfAngular->generation = generation;
            }
        }
    }
    ProjectSoTransform(self);
}
