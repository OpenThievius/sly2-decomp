// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "lsg.h"
struct V4 { float x, y, z, w; } __attribute__((aligned(16)));
struct VT { char pad[0x108]; short d108; short i108; QW (*f108)(void *); };
struct SPLMISS { char pad0[0xC]; VT *vt; char pad1[0x270 - 0x10]; float dtOverride; float svMax; float tExpire; };
struct Clock { float time; float dt; };
struct Frame {
    QW q0; QW q10; QW q20; QW q30; QW q40; LSG lsg; QW qB0; QW qC0; QW qD0;
};
extern Clock g_2dded0;
extern "C" {
extern QW g_2a2dd0;
void FireMissile(SPLMISS *, void *, QW *);
void PosPredictMissileTarget(void *, SPLMISS *, float);
QW LimitVectorLength__FP6VECTORfT0(QW, float);
QW PosLoWorld(void *);
int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW, float, QW, QW, int, LSG *);
}

void FireSplmiss__FP7SPLMISSP3ALOP6VECTOR(SPLMISS *p, void *alo, QW *pos)
{
    Frame f;
    f.q0 = *pos;
    FireMissile(p, alo, &f.q0);
    float result;
    if (0.0f < p->dtOverride) {
        result = g_2dded0.time + p->dtOverride;
    } else {
        PosPredictMissileTarget(&f.q20, p, 0.5f);
        f.q10 = f.q20;
        VT *vt = p->vt;
        QW half = VectorFromFloat(-0.5f);
        int delta = vt->d108;
        f.q30 = half;
        QW (*fn)(void *) = vt->f108;
        f.qD0 = half;
        QW vel = fn((char *)p + delta);
        float sv = p->svMax;
        QW scaled = VectorScaleX(vel, f.qD0);
        f.q20 = scaled;
        QW line0 = VectorFromQuad(LimitVectorLength__FP6VECTORfT0(scaled, sv * 0.75f));
        f.qB0 = QuadFromFloat(1.5f);
        f.q20 = line0;
        f.qC0 = f.q10;
        f.qD0 = line0;
        f.q40 = f.qB0;
        QW world = PosLoWorld(p);
        QW line1 = ScaleAddX(f.qD0, VectorSub(f.qC0, world), f.qB0);
        f.q30 = line1;
        ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(g_2a2dd0, p->svMax, f.q20, line1, 1, &f.lsg);
        float hit = f.lsg.as[1];
        float u = hit > 0.25f ? hit : 0.25f;
        result = g_2dded0.time + 1.0f / u;
    }
    p->tExpire = result;
}
