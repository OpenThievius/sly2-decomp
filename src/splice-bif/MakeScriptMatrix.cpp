#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
struct CFrame;
extern "C" CRef CRef_RefCoerceF32(CRef *);
void *memset(void *, int, unsigned int);

// Script built-in: a matrix. No argument gives the identity, one number a scale, 3 or 4 vectors its rows, 9 or 16 numbers its elements (3x3 or 4x4).
// Elements not given are the identity's.
extern "C" CRef MakeScriptMatrix(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.SetTag(TAGK_Matrix);
    float *elements = (float *)result.m_tag.m_pmatrix;
    CPair *argument;
    if (count > 0) argument = arguments[0].m_tag.m_ppair;
    memset(elements, 0, sizeof(MATRIX4));
    elements[15] = 1.0f;
    elements[10] = 1.0f;
    elements[5] = 1.0f;
    elements[0] = 1.0f;
    switch (count) {
    case 0:
        break;
    case 1: {
        CRef number = CRef_RefCoerceF32(&argument->ref);
        float scale = number.m_tag.m_g;
        elements[10] = scale;
        elements[5] = scale;
        elements[0] = scale;
        break;
    }
    case 3:
    case 4: {
        for (int row = 0; row < count; row++) {
            ((QW *)elements)[row] = *(QW *)argument->ref.m_tag.m_pvector;
            argument = argument->next;
        }
        break;
    }
    case 9:
    case 16: {
        int dimension = (count == 9) ? 3 : 4;
        for (int row = 0; row < dimension; row++) {
            for (int column = 0; column < dimension; column++) {
                CRef number = CRef_RefCoerceF32(&argument->ref);
                elements[row * 4 + column] = number.m_tag.m_g;
                argument = argument->next;
            }
        }
        break;
    }
    }
    return result;
}
