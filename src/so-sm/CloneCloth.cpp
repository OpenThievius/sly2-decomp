#include "geom.h"
#include "vu0inline.h"
#include "sly2.h"
#include "alloc.h"
#include "ps2inline.h"
#include "xf.h"
#include "stackframe.h"

struct BSPC;
/* the collision shape of a cloth; it adds no fields */
struct CLOTH : GEOM {};

extern "C" {
void *AllocateZeroedBackMemory(ALLOCREQ *);
void CloneGeom(GEOMSHAPE *source, MATRIX4 *transform, GEOMSHAPE *clone);
}
MATRIX4 InvertMatrix4Affine(const MATRIX4 *);
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);
void CopyAb(void *, void *, unsigned int);
void CloneBspc(GEOM *, BSPC *, GEOM *, BSPC *);
extern "C" void CloneCloth(CLOTH *source, XF *pxf, int cadd, CLOTH *dest)
{
    MATRIX4 matrix;
    GEOMSHAPE local;
    CSTACKFRAME frame;
    ALLOCREQ req;
    CStackFrame_Construct(&frame);
    dest->pxf = pxf;
    dest->pso = source->pso;
    dest->alo = source->alo;
    dest->cfixed = source->cfixed;
    float sSqMax = 0.0f;
    for (int ipos = 0; ipos < source->shapeLocal.cpos; ipos++) {
        float sSq = LaneX(SquaredLength(source->shapeLocal.apos[ipos]));
        if (sSqMax < sSq)
            sSqMax = sSq;
    }
    dest->radius = Sqrt(sSqMax);
    local = source->shapeLocal;
    ALLOCREQ *preq = &req;
    req.cb = (local.cpos + cadd) * 0x10;
    preq->cbAlign = 0x10;
    char *aposNew = (char *)AllocateZeroedBackMemory(preq);
    int cfixed = source->cfixed;
    int cbFixed = cfixed * 0x10;
    CopyAb(aposNew, local.apos, cbFixed);
    CopyAb(aposNew + (cfixed + cadd) * 0x10, (char *)local.apos + cbFixed, (local.cpos - cfixed) * 0x10);
    local.apos = (QW *)aposNew;
    local.cpos += cadd;
    matrix = InvertMatrix4Affine(&pxf->matWorld) * source->pxf->matWorld;
    CloneGeom(&local, &matrix, &dest->shapeLocal);
    CloneGeom(&dest->shapeLocal, &pxf->matWorld, &dest->shapeWorld);
    CloneBspc((GEOM *)source->field_0x68, (BSPC *)source->field_0x90, (GEOM *)dest->field_0x68, (BSPC *)dest->field_0x90);
    CStackFrame_Destructor(&frame, 2);
}
