// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "pzo_hide.h"

union VU_SCALE { QW q; VECTOR v; };

extern "C" {
extern QW g_2a2dc0;
void func_001F3C70(SWARM *);
void func_001A5EE8(LO *, MATRIX4 *, float, float);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
void *__as__6VECTORG9VU_VECTOR(void *, QW);
}

/* the rows of right each rotated by the three rows of left */
static inline MATRIX3Q MultiplyRotations(const MATRIX3Q &left, const MATRIX3Q &right) return product
{
    MATRIX3Q result;
    result.row[0] = TransformVectorRowsFirst(right.row[0], left.row[0], left.row[1], left.row[2]);
    product.row[0] = result.row[0];
    result.row[1] = TransformVectorRowsFirst(right.row[1], left.row[0], left.row[1], left.row[2]);
    product.row[1] = result.row[1];
    result.row[2] = TransformVectorRowsFirst(right.row[2], left.row[0], left.row[1], left.row[2]);
    product.row[2] = result.row[2];
}

extern "C" void Swarm_Render(SWARM *pswarm)
{
    func_001F3C70(pswarm);
    if (pswarm->ploRender == 0)
        return;
    for (int igroup = 0; igroup < pswarm->cgroup; igroup++) {
        for (SWARMRIDER *prider = (SWARMRIDER *)pswarm->agroup[igroup].dl.head; prider; prider = (SWARMRIDER *)prider->dle.next) {
            MATRIX3Q mat;
            MATRIX4 matWorld;
            QW pos = prider->pos;
            mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(prider->tangent, g_2a2dc0);
            if (__builtin_fabsf(prider->offset) > 1.0f) {
                VU_SCALE offset;
                offset.q = VectorFromFloat(prider->offset);
                pos = ScaleAddX(pos, CrossProduct(g_2a2dc0, prider->tangent), offset.q);
            }
            if (__builtin_fabsf(prider->roll) > 0.01f)
                mat = MultiplyRotations(mat, LoadRotateMatrixRad(g_2a2dc0, prider->roll));
            MATRIX4 *pmat = &matWorld; /* retail keeps this address in $s1 across the loop's calls and stores the rows and the last word through it */
            __as__6VECTORG9VU_VECTOR(&pmat->row[3], pos);
            pmat->row[0] = mat.row[0];
            pmat->row[1] = mat.row[1];
            pmat->row[2] = mat.row[2];
            matWorld.mat[2][3] = 0.0f;
            matWorld.mat[1][3] = 0.0f;
            matWorld.mat[0][3] = 0.0f;
            pmat->mat[3][3] = 1.0f;
            LO *plo = pswarm->ploRender; /* retail loads it before the matrix's zero words are stored */
            func_001A5EE8(plo, pmat, 1.0f, 1.0f);
        }
    }
}
