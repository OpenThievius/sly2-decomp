#include "sly2.h"
#include "alloc.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct GEOMSURF { QW normal; u8 unknown_0x10[0xC]; s32 iposVertex; };
struct GEOMMESH { s32 cposVertex; QW *aposVertex; s32 csurf; GEOMSURF *asurf; s32 field_0x10; s32 field_0x14; };
extern "C" {
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
void InitPlaneFromNormalPos(GEOMSURF *, QW);
}
static inline ALLOCREQ *Aligned(ALLOCREQ *request)
{
    request->cbAlign = 0x10;
    return request;
}
extern "C" void CloneGeom(GEOMMESH *source, MATRIX4 *pmat, GEOMMESH *clone)
{
    ALLOCREQ req;
    clone->cposVertex = source->cposVertex;
    req.cb = source->cposVertex * 0x10;
    clone->aposVertex = (QW *)PvAllocSwCopyImpl__FiPv(Aligned(&req), source->aposVertex);
    clone->csurf = source->csurf;
    req.cb = source->csurf << 5;
    clone->asurf = (GEOMSURF *)PvAllocSwCopyImpl__FiPv(Aligned(&req), source->asurf);
    clone->field_0x10 = source->field_0x10;
    clone->field_0x14 = source->field_0x14;
    if (pmat != 0) {
        MATRIX4 mat = *pmat;
        for (int index = 0; index < clone->cposVertex; index++) {
            QW *pvertex = &clone->aposVertex[index];
            *pvertex = TransformPoint(*pvertex, mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
        }
        for (int index = 0; index < clone->csurf; index++) {
            GEOMSURF *psurf = (__typeof__(&(clone->asurf)[0]))((index) * sizeof((clone->asurf)[0]) + (unsigned)(clone->asurf));
            QW *prow = mat.row;
            QW rotated = TransformVector(psurf->normal, prow[0], prow[1], prow[2]);
            QW unit = ScaleByReciprocalX(rotated, SqrtX(SquaredLength(rotated)));
            InitPlaneFromNormalPos(psurf, GeneralFromVector(unit));
        }
    }
}
