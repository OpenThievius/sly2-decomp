// SPDX-License-Identifier: GPL-3.0-or-later
#include "timedcall.h"
#include "vu0inline.h"
#include "cref.h"
#include "splicebuiltins.h"

extern "C" CRef *SetScriptValueVector(CRef *, VECTOR *);
struct MATRIX { QW row[4]; };
struct CFrame;

static inline void SubtractMatrix(MATRIX4 *target, MATRIX4 *source)
{
    target->mat[0][0] -= source->mat[0][0];
    target->mat[0][1] -= source->mat[0][1];
    target->mat[0][2] -= source->mat[0][2];
    target->mat[0][3] -= source->mat[0][3];
    target->mat[1][0] -= source->mat[1][0];
    target->mat[1][1] -= source->mat[1][1];
    target->mat[1][2] -= source->mat[1][2];
    target->mat[1][3] -= source->mat[1][3];
    target->mat[2][0] -= source->mat[2][0];
    target->mat[2][1] -= source->mat[2][1];
    target->mat[2][2] -= source->mat[2][2];
    target->mat[2][3] -= source->mat[2][3];
    target->mat[3][0] -= source->mat[3][0];
    target->mat[3][1] -= source->mat[3][1];
    target->mat[3][2] -= source->mat[3][2];
    target->mat[3][3] -= source->mat[3][3];
}

/* the list a value holds */
// steer-ok: retail clears the list pointer in the branch's delay slot; the member read written in place scores 7
static inline CPair *ListPairs(const CRef &list)
{
    return list.m_tag.m_ppair;
}

// Script built-in: arguments[0] minus every value of the list arguments[1]: numbers (an int when all are ints), vectors or matrices.
extern "C" CRef SubtractScriptValues(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    TAGK tag = arguments->m_tagk;
    CPair *operand;
    if (arguments[1].m_tagk != SCRIPT_TAG_EMPTY_LIST)
        operand = ListPairs(arguments[1]);
    else
        operand = 0;
    switch (tag) {
    case TAGK_S32:
    case TAGK_F32: {
        float number;
        int isInteger;
        if (tag == TAGK_S32) {
            number = (float)arguments->m_tag.m_n;
            isInteger = 1;
        } else {
            number = arguments->m_tag.m_g;
            isInteger = 0;
        }
        for (; operand; operand = operand->next) {
            if (operand->ref.m_tagk == TAGK_S32)
                number -= (float)operand->ref.m_tag.m_n;
            else {
                number -= operand->ref.m_tag.m_g;
                isInteger = 0;
            }
        }
        if (isInteger)
            result.SetS32((int)number);
        else
            result.SetF32(number);
        break;
    }
    case TAGK_Vector:
        SetScriptValueVector(&result, arguments->m_tag.m_pvector);
        for (; operand; operand = operand->next) {
            VECTOR *target = result.m_tag.m_pvector;
            VECTOR *source = operand->ref.m_tag.m_pvector;
            *(QW *)target = VectorSub(*(QW *)target, *(QW *)source);
        }
        break;
    case TAGK_Matrix:
        SetScriptValueMatrix(&result, (MATRIX *)arguments->m_tag.m_pmatrix);
        for (; operand; operand = operand->next)
            SubtractMatrix(result.m_tag.m_pmatrix, operand->ref.m_tag.m_pmatrix);
        break;
    }
    return result;
}
