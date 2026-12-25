#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "cref.h"
#include "timedcall.h"
#include "clq.h"
struct CFrame;
union VU_SCALE { QW q; VECTOR v; };
struct VU_FLOAT { QW m_q; VU_FLOAT(float value); };
struct VU_VECTOR { QW m_q; VU_VECTOR(const VECTOR &vector); };
VU_VECTOR operator*(VU_FLOAT scale, VU_VECTOR vector);
extern "C" {
CRef *SetF32__4CReff(CRef *self, float value);
CRef *CRef_RefClone(CRef *clone, CRef *source, CFrame *frame, u64 flags);
VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *self, VU_VECTOR value);
}

static inline void DivideVector(VECTOR *vector, float divisor)
{
    VU_SCALE scale;
    scale.q = VectorFromFloat(1.0f / divisor);
    *(QW *)vector = VectorScaleX(*(QW *)vector, scale.q);
}

static inline void DivideMatrix(MATRIX4 *matrix, float divisor)
{
    MATRIX4 quotient;
    VU_SCALE scale;
    scale.q = QuadFromFloat(1.0f / divisor);
    float factor = LaneX(scale.q);
    float *target = &quotient.mat[0][0];
    float *source = &matrix->mat[0][0];
    for (int index = 0; index < 16; index++)
        target[index] = factor * source[index];
    *matrix = quotient;
}

static inline void DivideQuadratic(CLQ *quadratic, float divisor)
{
    __as__6VECTORG9VU_VECTOR((VECTOR *)quadratic, VU_FLOAT(1.0f / divisor) * VU_VECTOR(*(VECTOR *)quadratic));
}

static inline void DivideRange(LM *range, float divisor)
{
    float factor = 1.0f / divisor;
    range->gMin = range->gMin * factor;
    range->gMax = range->gMax * factor;
}

// Script built-in: arguments[0] (a number, vector, matrix, quadratic or range) divided by each number of the list arguments[1]. An int stays one
// as long as every divisor is an int.
CRef DivideScriptValues(int count, CRef *arguments)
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
        CRef *divisor = &pair->ref;
        switch (result.m_tagk) {
        case TAGK_F32:
            switch (divisor->m_tagk) {
            case TAGK_F32:
                result.m_tag.m_g = result.m_tag.m_g / divisor->m_tag.m_g;
                isInteger = 0;
                break;
            case TAGK_S32:
                result.m_tag.m_g = result.m_tag.m_g / (float)divisor->m_tag.m_n;
                break;
            }
            break;
        case TAGK_Vector:
            switch (divisor->m_tagk) {
            case TAGK_S32:
                DivideVector(result.m_tag.m_pvector, (float)divisor->m_tag.m_n);
                break;
            case TAGK_F32:
                DivideVector(result.m_tag.m_pvector, divisor->m_tag.m_g);
                break;
            }
            break;
        case TAGK_Matrix:
            switch (divisor->m_tagk) {
            case TAGK_S32: { /* DivideMatrix written out: with the helper retail's stack slots do not match */
                MATRIX4 *matrix = result.m_tag.m_pmatrix;
                MATRIX4 quotient;
                VU_SCALE scale;
                scale.q = QuadFromFloat(1.0f / (float)divisor->m_tag.m_n);
                float factor = LaneX(scale.q);
                float *target = &quotient.mat[0][0];
                float *source = &matrix->mat[0][0];
                for (int index = 0; index < 16; index++)
                    target[index] = factor * source[index];
                *matrix = quotient;
                break;
            }
            case TAGK_F32:
                DivideMatrix(result.m_tag.m_pmatrix, divisor->m_tag.m_g);
                break;
            }
            break;
        case TAGK_Clq:
            switch (divisor->m_tagk) {
            case TAGK_S32:
                DivideQuadratic(result.m_tag.m_pclq, (float)divisor->m_tag.m_n);
                break;
            case TAGK_F32:
                DivideQuadratic(result.m_tag.m_pclq, divisor->m_tag.m_g);
                break;
            }
            break;
        case TAGK_Lm:
            switch (divisor->m_tagk) {
            case TAGK_S32:
                DivideRange(result.m_tag.m_plm, (float)divisor->m_tag.m_n);
                break;
            case TAGK_F32:
                DivideRange(result.m_tag.m_plm, divisor->m_tag.m_g);
                break;
            }
            break;
        }
    }
    if (isInteger != 0 && result.m_tagk == TAGK_F32)
        result.SetS32((int)result.m_tag.m_g);
    return result;
}
