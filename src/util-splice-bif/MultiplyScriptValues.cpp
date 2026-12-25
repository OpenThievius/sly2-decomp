// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "timedcall.h"
#include "clq.h"
struct CFrame;
struct MATRIX { QW row[4]; };
CRef *SetScriptValueMatrix(CRef *, MATRIX *);
union VU_SCALE { QW q; VECTOR v; };
struct VU_FLOAT { QW m_q; VU_FLOAT(float value); };
struct VU_VECTOR { QW m_q; VU_VECTOR(const VECTOR &vector); };
VU_VECTOR operator*(VU_FLOAT scale, VU_VECTOR vector);
MATRIX4 operator*(const MATRIX4 &left, const MATRIX4 &right);
extern "C" {
CRef *SetF32__4CReff(CRef *self, float value);
CRef *SetScriptValueVectorByValue(CRef *self, QW vector);
CRef *CRef_RefClone(CRef *clone, CRef *source, CFrame *frame, unsigned long flags);
VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *self, VU_VECTOR value);
}

/* scales a vector by lane x of `factor` */
static inline void MultiplyVector(VECTOR *vector, QW factor)
{
    VU_SCALE scale;
    scale.q = factor;
    *(QW *)vector = VectorScaleX(*(QW *)vector, scale.q);
}

static inline void MultiplyRange(LM *range, float factor)
{
    range->gMin = range->gMin * factor;
    range->gMax = range->gMax * factor;
}

static inline void MultiplyMatrix(MATRIX4 *matrix, float number)
{
    MATRIX4 product;
    VU_SCALE scale;
    scale.q = QuadFromFloat(number);
    float factor = LaneX(scale.q);
    float *target = &product.mat[0][0];
    float *source = &matrix->mat[0][0];
    for (int index = 0; index < 16; index++)
        target[index] = factor * source[index];
    *matrix = product;
}

/* MultiplyMatrix by a float in memory, loaded as its raw word */
static inline void MultiplyMatrixByWord(MATRIX4 *matrix, const u32 *word)
{
    MATRIX4 product;
    VectorHolder scale = VectorHolderLoadWord(word);
    float factor = LaneX(scale.m_q);
    float *target = &product.mat[0][0];
    float *source = &matrix->mat[0][0];
    for (int index = 0; index < 16; index++)
        target[index] = factor * source[index];
    *matrix = product;
}

static inline void MultiplyQuadratic(CLQ *quadratic, float factor)
{
    __as__6VECTORG9VU_VECTOR((VECTOR *)quadratic, VU_FLOAT(factor) * VU_VECTOR(*(VECTOR *)quadratic));
}

// Script built-in: arguments[0] times each value of the list arguments[1]. A number multiplies numbers, vectors, matrices, quadratics and ranges, in
// either order; a matrix also multiplies points and matrices. A product of ints stays an int.
CRef MultiplyScriptValues(int count, CRef *arguments)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    int isInteger = 0;
    switch (arguments->m_tagk) {
    case TAGK_S32:
        SetF32__4CReff(&result, (float)arguments->m_tag.m_n);
        isInteger = 1;
        break;
    case TAGK_F32:
    case TAGK_Vector:
    case TAGK_Matrix:
    case TAGK_Clq:
    case TAGK_Lm: {
        CRef clone;
        CRef_RefClone(&clone, arguments, 0, 0);
        result = clone;
        break;
    }
    }
    CPair *pair = 0;
    if (arguments[1].m_tagk != 0)
        pair = arguments[1].m_tag.m_ppair;
    for (; pair != 0; pair = pair->next) {
        CRef *factor = &pair->ref;
        switch (result.m_tagk) {
        case TAGK_F32:
            switch (factor->m_tagk) {
            case TAGK_F32:
                result.m_tag.m_g = result.m_tag.m_g * factor->m_tag.m_g;
                isInteger = 0;
                break;
            case TAGK_S32:
                result.m_tag.m_g = result.m_tag.m_g * (float)factor->m_tag.m_n;
                break;
            case TAGK_Vector: {
                VectorHolder scale = VectorHolderFromFloat(result.m_tag.m_g);
                QW vector = VectorScaleX(*(QW *)factor->m_tag.m_pvector, scale.m_q);
                SetScriptValueVectorByValue(&result, vector);
                break;
            }
            case TAGK_Matrix: {
                MATRIX4 product;
                float *source = &factor->m_tag.m_pmatrix->mat[0][0];
                VU_SCALE scale;
                scale.q = QuadFromFloat(result.m_tag.m_g);
                float number = LaneX(scale.q);
                float *target = &product.mat[0][0];
                for (int index = 0; index < 16; index++)
                    target[index] = number * source[index];
                SetScriptValueMatrix(&result, (MATRIX *)&product);
                break;
            }
            case TAGK_Clq: {
                float number = result.m_tag.m_g;
                result.Decref();
                result.SetTag(TAGK_Clq);
                VECTOR *target = (VECTOR *)result.m_tag.m_pclq;
                VECTOR *source = (VECTOR *)factor->m_tag.m_pclq;
                __as__6VECTORG9VU_VECTOR(target, VU_FLOAT(number) * VU_VECTOR(*source));
                break;
            }
            case TAGK_Lm: {
                float number = result.m_tag.m_g;
                result.Decref();
                result.SetTag(TAGK_Lm);
                LM *source = factor->m_tag.m_plm;
                LM *target = result.m_tag.m_plm;
                target->gMin = source->gMin * number;
                target->gMax = source->gMax * number;
                break;
            }
            }
            break;
        case TAGK_Vector:
            switch (factor->m_tagk) {
            case TAGK_S32:
                MultiplyVector(result.m_tag.m_pvector, VectorFromFloat((float)factor->m_tag.m_n));
                break;
            case TAGK_F32:
                MultiplyVector(result.m_tag.m_pvector, VectorHolderFromMemory(factor->m_tag.m_g).m_q); // retail: lw rX,off(rY); qmtc2.ni rX
                break;
            }
            break;
        case TAGK_Matrix:
            switch (factor->m_tagk) {
            case TAGK_S32:
                MultiplyMatrix(result.m_tag.m_pmatrix, (float)factor->m_tag.m_n);
                break;
            case TAGK_F32:
                MultiplyMatrixByWord(result.m_tag.m_pmatrix, &factor->m_tag.m_symid);
                break;
            case TAGK_Vector: {
                MATRIX4 *matrix = result.m_tag.m_pmatrix;
                QW point = TransformPoint(*(QW *)factor->m_tag.m_pvector, matrix->row[0], matrix->row[1], matrix->row[2], matrix->row[3]);
                SetScriptValueVectorByValue(&result, point);
                break;
            }
            case TAGK_Matrix: {
                MATRIX4 *matrix = result.m_tag.m_pmatrix;
                *matrix = *matrix * *factor->m_tag.m_pmatrix;
                break;
            }
            }
            break;
        case TAGK_Clq:
            switch (factor->m_tagk) {
            case TAGK_S32:
                MultiplyQuadratic(result.m_tag.m_pclq, (float)factor->m_tag.m_n);
                break;
            case TAGK_F32:
                MultiplyQuadratic(result.m_tag.m_pclq, factor->m_tag.m_g);
                break;
            }
            break;
        case TAGK_Lm:
            switch (factor->m_tagk) {
            case TAGK_S32:
                MultiplyRange(result.m_tag.m_plm, (float)factor->m_tag.m_n);
                break;
            case TAGK_F32:
                MultiplyRange(result.m_tag.m_plm, factor->m_tag.m_g);
                break;
            }
            break;
        }
    }
    if (isInteger != 0 && result.m_tagk == TAGK_F32)
        result.SetS32((int)result.m_tag.m_g);
    return result;
}
