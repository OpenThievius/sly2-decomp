#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
struct MATRIX3;
extern "C" {
CPair *PpairNew(void);
CRef *ConstructScriptValueChain(CRef *, CPair *);
}
extern "C" void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3 *, float *, VECTOR *);

// Script built-in: a matrix's rotation as a list of two, its angle in radians and the unit vector it turns about.
extern "C" CRef *GetScriptMatrixAxisAngle(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    PairHandle list(PpairNew());
    float angle;
    CPair *first = list.p;
    CPair *second = PpairNew();
    PairHandle_Assign(&first->next, second);
    CRef *axis = &list.p->next->ref;
    axis->Decref();
    axis->SetTag(TAGK_Vector);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR((MATRIX3 *)arguments[0].m_tag.m_pmatrix, &angle, (VECTOR *)axis->m_tag.m_pvector);
    list.p->ref.SetF32(angle);
    ConstructScriptValueChain(result, list.p);
    return result;
}
