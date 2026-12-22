// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "clock.h"
#include "emitter.h"

/* EMITB with the word at 0x18 that this function reads (its only reader so far, so not in emitter.h) */
struct SINKEMITB {
    u8 unknown_0x0[0x18];
    /* 0x18 */ s32 emitvk;   /* how the particles get their velocity: 3 none, 2 rotated only, 1 about their own position, else about the sink's (name a guess) */
};

/* what an emit block's pinfo points at, for a spline sink: its emitter at 0x8 */
struct SINKINFO {
    /* 0x0 */ LO *plo;
    /* 0x4 */ struct EMITOBJ *pobj;
    /* 0x8 */ EMITTER *pemitter;
};

/* the arrays of a burst of particles, one element each */
struct EMITGEN {
    /* 0x0 */ QW *apos;
    /* 0x4 */ QW *av;
    /* 0x8 */ f32 *field_0x8;
    /* 0xC */ f32 *at;           /* a time per particle, on the game clock */
    /* 0x10 */ s32 field_0x10;
};

extern "C" int FFloatsNear__Ffff(float, float, float);
extern "C" void PredictXfTransform(void *, void *, float, MATRIX4 *, MATRIX4 *);
void OriginateParticles(int, EMITB *, EMITGEN *);
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);

static inline QW TransformPointByMatrix(QW point, const MATRIX4 &matrix)
{
    return TransformPoint(point, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
}

static inline QW ScaleVector(QW vector, float scale)
{
    VectorHolder holder = VectorHolderFromFloat(scale);
    return VectorScaleX(vector, holder.m_q);
}

/* Originates the particles of an emitter that ends on a spline sink: each one's position and velocity are carried by the sink's
   transform predicted at the particle's own time, then the velocity is reversed */
void OriginateSplineSinkParticles(int cparticle, EMITB *pemitb, EMITGEN &genTimes, EMITGEN &gen)
{
    EMITTER *pemitter = ((SINKINFO *)pemitb->pinfo)->pemitter;
    LO *ploSaved = pemitter->pemitb->pinfo->plo;
    if (ploSaved == 0)
        pemitter->pemitb->pinfo->plo = pemitter->psoParent;
    gen.field_0x10 = 0;
    OriginateParticles(cparticle, pemitter->pemitb, &gen);
    float dtLast = 3.4028235e38f;
    pemitter->pemitb->pxfr = 0;
    MATRIX4 matPos;
    MATRIX4 matVel;
    MATRIX4 matAcc;
    MATRIX4 matBase;
    MATRIX4 matWorld;
    void *pxf = pemitter->Slot32(&matWorld);
    matBase = matWorld;
    for (int i = 0; i < cparticle; i++) {
        float t = genTimes.at[i];
        float dt = t - g_2dded0.t;
        int emitvk = ((SINKEMITB *)pemitter->pemitb)->emitvk;
        if (!FFloatsNear__Ffff(dt, dtLast, 0.0001f)) {
            dtLast = dt;
            PredictXfTransform(pxf, 0, dt, &matPos, 0);
            matPos = matPos * matBase;
            if (emitvk != 3) {
                PredictXfTransform(pxf, 0, dt, &matVel, &matAcc);
                matVel = matVel * matWorld;
                matAcc = matAcc * matWorld;
            }
        }
        gen.apos[i] = TransformPointByMatrix(gen.apos[i], matPos);
        if (emitvk != 3) {
            const MATRIX3Q *protation = (const MATRIX3Q *)&matVel;
            gen.av[i] = TransformVector(gen.av[i], protation->row[0], protation->row[1], protation->row[2]);
            if (emitvk != 2) {
                union { QW q; VECTOR v; } pos;
                pos.q = emitvk == 1 ? gen.apos[i] : matVel.row[3];
                gen.av[i] = VectorAdd(gen.av[i], TransformPointByMatrix(pos.q, matAcc));
            }
        }
        gen.av[i] = ScaleVector(gen.av[i], -1.0f);
    }
    pemitter->pemitb->pinfo->plo = ploSaved;
}
