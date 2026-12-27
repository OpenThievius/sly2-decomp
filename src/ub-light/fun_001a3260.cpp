// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "light.h"
#include "ps2inline.h"
#include "matrix3q.h"
extern SW B_003DD490;
extern QW g_2a2dc0;
extern "C" {
struct LO;
struct SO;
LO *PloNew(int cid, SO *paloParent, int oid, int isplice);
void BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(MATRIX3Q *, QW, QW);
void func_001A3610(struct LIGHT *light, f32 strength);
void func_001A3630(struct LIGHT *light, f32 cone);
}
extern "C" void func_001A3260(struct SW *psw)
{
    /* the world's lights (class 4), linked through LO::ploNextCid */
    LIGHT *plight = (LIGHT *)B_003DD490.aslCid[4].pvFirst;
    while (plight && plight->fDynamic != 0)
        plight = (LIGHT *)plight->ploNextCid;
    if (plight)
        return;
    plight = (LIGHT *)PloNew(4, 0, 0x188, -1);
    struct { MATRIX3Q matCopy; QW dir; MATRIX3Q mat; } locals;
    QW dir = VectorFromFloats3(-0.2f, 0.3f, -1.0f);
    locals.dir = dir;
    BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(&locals.mat, dir, g_2a2dc0);
    locals.matCopy = locals.mat;
    plight->Slot30(&locals.matCopy);
    func_001A3610(plight, 255.0f);
    func_001A3630(plight, 240.0f);
}
