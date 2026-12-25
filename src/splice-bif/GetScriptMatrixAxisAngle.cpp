#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
struct MATRIX3;
extern "C" {
CPair *PpairNew(void);
CRef *SetF32__4CReff(CRef *, float);
CRef *ConstructScriptValueChain(CRef *, CPair *);
}
extern "C" void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3 *, float *, QW *);

// Script built-in: a matrix's rotation as a list of two, its angle in radians and the unit vector it turns about.
extern "C" CRef *GetScriptMatrixAxisAngle(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    PairHandle list(PpairNew());
    VECTOR angles; /* only x is written: the angle */
    CPair *first = list.p;
    CPair *second = PpairNew();
    PairHandle_Assign(&first->next, second);
    CRef *normal = &list.p->next->ref;
    normal->Decref();
    normal->SetTag(TAGK_Vector);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR((MATRIX3 *)arguments[0].m_tag.m_pmatrix, (float *)&angles, (QW *)normal->m_tag.m_pvector);
    SetF32__4CReff(&list.p->ref, angles.x);
    ConstructScriptValueChain(result, list.p);
    return result;
}
