#include "sly2.h"
#include "xf.h"
#include "sw.h"
extern SW B_003DD490;
#include "phys.h"
#include "so.h"
extern "C" {
void InvertMatrix4Affine(MATRIX4 *, MATRIX4 *);
void __ml__FRC7MATRIX4T0(MATRIX4 *, const MATRIX4 *, const MATRIX4 *);
QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value);
void DiscardSoXps(SO *);
void WakeXf(SO *pso, XF *pxf);
struct LO;
s128 PosLoWorld(LO *plo);
struct PATHZONE;
PATHZONE *PpathzoneFindPos(QW pos, s32 fAllowDefault);
struct PATHZONE;
void func_001F37C8(SO *so, PATHZONE *region);
}
extern "C" void TranslateSoToPos(SO *pso, QW pos)
{
    if (pso->pxfLinear == 0)
        return;
    struct LOCALS { MATRIX4 target, rootInLinear, parent, product, inverse, local, parentInverse, rootInverse; } l;
    MATRIX4 *pworld = &pso->pxfRoot->matWorld;
    __as__6VECTORG9VU_VECTOR(&l.target.row[3], pos);
    l.target.row[0] = pworld->row[0];
    l.target.row[1] = pworld->row[1];
    l.target.row[2] = pworld->row[2];
    l.target.mat[1][3] = 0;
    l.target.mat[2][3] = 0;
    l.target.mat[0][3] = 0;
    l.target.mat[3][3] = 1.0f;
    MATRIX4 *pproduct = &l.product;
    InvertMatrix4Affine(&l.inverse, &pso->pxfLinear->matWorld);
    __ml__FRC7MATRIX4T0(pproduct, &l.inverse, &pso->pxfRoot->matWorld);
    l.rootInLinear = l.product;
    XF *pparent = pso->pxfLinear->pxfParent;
    if (pparent != 0) {
        l.parent = pparent->matWorld;
    } else {
        MATRIX4 *pidentity = &l.parent;
        memset(pidentity, 0, sizeof(MATRIX4));
        pidentity->mat[3][3] = 1.0f;
        pidentity->mat[2][2] = 1.0f;
        pidentity->mat[1][1] = 1.0f;
        l.parent.mat[0][0] = 1.0f;
    }
    MATRIX4 *plocal = &l.local;
    InvertMatrix4Affine(&l.parentInverse, &l.parent);
    __ml__FRC7MATRIX4T0(plocal, &l.parentInverse, &l.target);
    InvertMatrix4Affine(&l.rootInverse, &l.rootInLinear);
    __ml__FRC7MATRIX4T0(&l.inverse, plocal, &l.rootInverse);
    l.product = l.inverse;
    XF *pxf = pso->pxfLinear;
    __as__6VECTORG9VU_VECTOR(&pxf->mat.row[3], l.inverse.row[3]);
    pxf->mat.mat[3][3] = 1.0f;
    int gen = ++B_003DD490.generation;
    pso->pxfLinear->generation = gen;
    pso->UpdateXfWorldHierarchy();
    DiscardSoXps(pso);
    WakeXf(pso, pso->pxfLinear);
    func_001F3900(pso);
    void *pregion = 0;
    if (pso->pphys != 0)
        pregion = (void *)pso->pphys->plink;
    if (pregion != 0)
        func_001F37C8(pso, PpathzoneFindPos(PosLoWorld(pso), 1));
}
