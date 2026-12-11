#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct VT { char p[0x290]; short d; short i; void (*fn)(void *, int, void *, QW, QW, QW); };
struct OBJ { char pad[0xC]; VT *vt; };
struct GEOM { OBJ *pxf; void *p4; };
struct JMP { OBJ *pjt; char pad0[0x1C - 4]; int jtbs; char pad1[0xC8 - 0x20]; GEOM *pgeom; char pad2[4]; QW contact; QW normal; QW offset; };
extern "C" {
QW PosLoWorld(void *);
QW ConvertXfPos(void *, void *, QW);
void GetNormalVectors__FP6VECTORN30(QW, QW, QW, void *);
}
extern QW g_2a2dc0;
extern QW g_2a2db0;
struct L { QW posJt; QW posLedge; QW normalIn; QW side0; QW side1; };
extern "C" void func_001991A0(JMP *pjmp)
{
    L l;
    if (pjmp->jtbs != 0x11) return;
    l.posJt = PosLoWorld(pjmp->pjt);
    l.posLedge = ConvertXfPos(pjmp->pgeom->pxf, 0, pjmp->contact);
    union VU_SCALE { QW q; VECTOR v; } scale;
    scale.q = VectorFromFloat(-1.0f);
    l.normalIn = VectorScaleX(pjmp->normal, scale.q);
    GetNormalVectors__FP6VECTORN30(l.normalIn, g_2a2dc0, g_2a2db0, &l.side0);
    l.posLedge = VectorSub(l.posLedge, TransformVector(pjmp->offset, l.normalIn, l.side0, l.side1));
    OBJ *pjt = pjmp->pjt;
    pjt->vt->fn((char *)pjt + pjt->vt->d, 7, pjmp->pgeom->p4, l.posLedge, g_2a2db0, l.posJt);
}
