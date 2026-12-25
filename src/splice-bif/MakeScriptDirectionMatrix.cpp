#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
#include "matrix3q.h"
#include "vu0inline.h"
struct CFrame;
extern "C" {
CRef *CopyScriptValue(CRef *, CRef *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW vecY, QW vecZ);
extern QW g_2a2dc0;
}

// A value made with its tag: cref.h's CRef has no such constructor.
struct TaggedRef : CRef {
    TaggedRef(TAGK tag) { SetTag(tag); }
};

// Script built-in: the rotation that faces from arguments[0] to arguments[1]. arguments[2] lists the up vector, g_2a2dc0 when the list is empty.
extern "C" CRef *MakeScriptDirectionMatrix(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    QW direction[1];
    QW *up;
    if (arguments[2].m_tagk == 0)
        up = &g_2a2dc0;
    else
        up = (QW *)arguments[2].m_tag.m_ppair->ref.m_tag.m_pvector;
    direction[0] = VectorSub(*(QW *)arguments[1].m_tag.m_pvector, *(QW *)arguments[0].m_tag.m_pvector);
    TaggedRef turned(TAGK_Matrix);
    MATRIX4 *matrix = turned.m_tag.m_pmatrix;
    MATRIX3Q rotation = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(direction[0], *up);
    matrix->row[0] = rotation.row[0];
    matrix->row[1] = rotation.row[1];
    matrix->row[2] = rotation.row[2];
    matrix->mat[0][3] = 0.0f;
    matrix->mat[1][3] = 0.0f;
    matrix->mat[2][3] = 0.0f;
    CopyScriptValue(result, &turned);
    return result;
}
