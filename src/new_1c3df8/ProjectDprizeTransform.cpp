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
extern SW g_sw;
extern CM g_cm;
extern QW g_2a2dc0;
extern float g_rDprizeDamp;
void ProjectSoTransform(SO *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
MATRIX3 *LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(MATRIX3 *pmatResult, QW eul);
QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value);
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

/* v taken out of the frame of mat into the frame mat is given in */
static inline QW RotateByMatrix(QW v, const MATRIX3Q &mat)
{
    return TransformVector(v, mat.row[0], mat.row[1], mat.row[2]);
}

/* A dropped prize's transform: its spawn point moves by its own velocity, and its animation's two curves (position and angles) are
   applied in a frame that faces the camera */
extern "C" void ProjectDprizeTransform(DPRIZE *pdprize)
{
    if (pdprize->dprizes == 6) {
        ProjectSoTransform(pdprize);
        return;
    }
    float damping;
    if (pdprize->dprizes == DPRIZES_IDLE || pdprize->dprizes == DPRIZES_EXPIRING)
        damping = g_rDprizeDamp * StepSeconds(&g_2dded0) + 1.0f;
    else
        damping = 1.0f;
    *(QW *)&pdprize->velocity = BlendX(VectorHolderFromFloat(damping).m_q, *(QW *)&pdprize->velocity,
                                    VectorHolderFromMemory(StepSeconds(&g_2dded0)).m_q, pdprize->field_0x190);
    pdprize->posSpawn = ScaleAddX(pdprize->posSpawn, *(QW *)&pdprize->velocity, VectorHolderFromMemory(StepSeconds(&g_2dded0)).m_q);
    SetXfPos(pdprize->pxfLinear, pdprize->posSpawn);
    pdprize->pxfLinear->vel = *(QW *)&pdprize->velocity;
    int generation = ++g_sw.generation;
    pdprize->pxfLinear->generation = generation;
    if (pdprize->psma && pdprize->psma->pasega) {
        ASEGA *pasega = pdprize->psma->pasega;
        ASEG *paseg = pasega->paseg;
        ASEGANIM *panimPos = 0;
        ASEGANIM *panimRad = 0;
        for (int ichn = 0; ichn < paseg->cchn; ichn++) {
            ASEGCHN *pchn = &paseg->achn[ichn];
            if ((pchn->grf & 0x40000000) && pchn->oid == pdprize->oid) {
                XF *pxf = (XF *)pdprize->PxfFromRef(pchn->ixf);
                if (pxf == pdprize->pxfLinear)
                    panimPos = pchn->panim;
                else if (pxf == pdprize->pxfAngular)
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
            direction.q = VectorSub(g_cm.mat.row[3], pdprize->pxfLinear->mat.row[3]);
            direction.f[2] = 0.0f;
            mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(direction.q, g_2a2dc0);
            if (panimPos) {
                panimPos->GetValues(pasega->tLocal, pasega->svtLocal, pos.f, vel.f);
                XF *pxf = pdprize->pxfLinear;
                SetXfPos(pxf, VectorAdd(pxf->mat.row[3], RotateByMatrix(pos.q, mat)));
                pdprize->pxfLinear->vel = VectorAdd(pdprize->pxfLinear->vel, RotateByMatrix(vel.q, mat));
                int generation = ++g_sw.generation;
                pdprize->pxfLinear->generation = generation;
            }
            if (panimRad) {
                panimRad->GetValues(pasega->tLocal, pasega->svtLocal, rad.f, drad.f);
                {
                    MATRIX3Q loaded;
                    LoadRotateMatrixEuler__FP6VECTORP7MATRIX3((MATRIX3 *)&loaded, rad.q);
                    matRad = loaded;
                }
                SetXfMat(pdprize->pxfAngular, TransformRows3(matRad, mat));
                XF *pxf = pdprize->pxfAngular;
                pxf->vel = RotateByMatrix(drad.q, mat);
                int generation = ++g_sw.generation;
                pdprize->pxfAngular->generation = generation;
            }
        }
    }
    ProjectSoTransform(pdprize);
}
