// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "rip.h"
#include "geom.h"
#include "so.h"
#include "clock.h"
#include "goals.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vu.h"

/* RIP kind 8: the bounce's own radius (scaled by RIP::radius's quadratic), restitution and friction */
struct RIPBOUNCE : RIP
{
    /* 0xF0 */ float radiusBounce;
    /* 0xF4 */ float restitution;
    /* 0xF8 */ float friction;
};

extern "C" {
int FIsBasicDerivedFrom(void *, int);
void LoadScaleMatrixVector__FP6VECTORP7MATRIX3T0P7MATRIX4(void *, QW, void *, void *);
void ForceRipFade__FP3RIPf(RIP *, float);
QW VelocityXfAtPos(XF *, void *, QW);
void ClosestPointOnSegment(QW, QW, QW, void *, float *, float *);
extern QW g_2a2da0;
extern QW g_2a2dd0;
extern float g_2c1f60;
extern float g_2c1f64;
extern float g_2c1f68;
extern float g_2c1f6c;
}

static inline float GMax(float a, float b) { return a >? b; }

/* the inverse of a solid sphere's moment of inertia for a unit mass: 1 / (2/5 r^2) */
static inline float ReciprocalInertia(float radius)
{
    return 2.5f / (radius * radius);
}

/* the size of the impulse along `direction` at the contact that reverses the approach speed */
static inline float ContactImpulse(QW velocity, QW normal, QW response, float restitution)
{
    return LaneXMoved(DotProduct(velocity, normal)) * (-1.0f - restitution) / LaneXMoved(DotProduct(response, normal));
}

/* the part of a velocity along the surface */
static inline QW TangentPart(QW velocity, QW normal)
{
    return VectorSub(velocity, VectorScaleX(normal, DotProduct(velocity, normal)));
}

static inline QW NormalizeOrFallback(QW vector, QW fallback)
{
    QW length = SqrtX(DotProduct(vector, vector));
    if (LaneXMoved(length) < 0.0001f)
        length = fallback;
    else
        length = ScaleByReciprocalX(vector, length);
    return length;
}

/* base + scale.x * offset */
// steer-ok: base by value is the copy retail makes (vmove $vf11,$vf8) and the arguments put the scale before the offset; ScaleAddX in place scores 99
static inline QW AddScaled(VU_VECTOR base, QW scale, QW offset)
{
    base.m_q = ScaleAddX(base.m_q, offset, scale);
    return base.m_q;
}

extern "C" int FBounceRip__FP3RIPP2SOP6VECTORT2(RIP *rip, GEOM *geom, VU_VECTOR pos, VU_VECTOR normal)
{
    float radius;
    float restitution;
    float friction;
    if (rip->kind == 8) {
        radius = ((RIPBOUNCE *)rip)->radiusBounce;
        restitution = ((RIPBOUNCE *)rip)->restitution;
        friction = ((RIPBOUNCE *)rip)->friction;
    } else {
        radius = 100.0f;
        restitution = 0.7f;
        friction = 0.8f;
    }
    float age = (g_2dded0.t - rip->tStart) / rip->dtLifetime;
    RIPQUADRATIC *pquadratic = &rip->radius;
    radius *= (pquadratic->c0 + age * (pquadratic->c1 + age * pquadratic->c2));
    if (FIsBasicDerivedFrom(geom->pso, 0x59)) {
        VECTORQW velWater;
        LoadScaleMatrixVector__FP6VECTORP7MATRIX3T0P7MATRIX4(geom->pso, pos.m_q, &velWater, 0);
        rip->field_0x90 = ScaleAddX(rip->field_0x90, VectorSub(velWater.q, rip->field_0x90), VectorHolderFromMemory(g_2c1f64).m_q); // retail: lw rX,off(rX); qmtc2.ni rX
        rip->field_0xA0 = ScaleByReciprocalX(VectorSub(velWater.q, rip->field_0x90), VectorHolderFromFloat(g_2c1f60).m_q);
        ForceRipFade__FP3RIPf(rip, g_2c1f60);
        return 1;
    }
    QW arm = VectorScaleX(normal.m_q, VectorHolderFromFloat(-radius).m_q);
    QW angularNormal = CrossProduct(arm, normal.m_q);
    VECTORQW velContact;
    velContact.q = VelocityXfAtPos(geom->pxf, 0, pos.m_q);
    radius = GMax(10.0f, radius);
    QW velRelative = VectorSub(VectorAdd(rip->field_0x90, CrossProduct(rip->field_0xD0, arm)), velContact.q);
    QW responseNormal = ScaleAddX(normal.m_q, CrossProduct(angularNormal, arm), VectorHolderFromFloat(ReciprocalInertia(radius)).m_q);
    float impulseNormal = ContactImpulse(velRelative, normal.m_q, responseNormal, restitution);
    QW atangent[2]; // retail stores both tangents (0x20($sp), 0x30($sp)) and reads neither
    QW tangentNormal = TangentPart(ScaleAddX(velRelative, responseNormal, VectorHolderFromFloat(impulseNormal).m_q), normal.m_q);
    VU_VECTOR sum = normal;
    QW direction = AddScaled(sum, VectorHolderFromFloat(-friction).m_q, NormalizeOrFallback(tangentNormal, g_2a2da0));
    QW angularFriction = CrossProduct(arm, direction);
    QW responseFriction = ScaleAddX(direction, CrossProduct(angularFriction, arm), VectorHolderFromFloat(ReciprocalInertia(radius)).m_q);
    float impulseFriction = ContactImpulse(velRelative, normal.m_q, responseFriction, restitution);
    QW tangentFriction = TangentPart(ScaleAddX(velRelative, responseFriction, VectorHolderFromFloat(impulseFriction).m_q), normal.m_q);
    atangent[0] = tangentNormal;
    atangent[1] = tangentFriction;
    float u;
    float distance;
    ClosestPointOnSegment(g_2a2dd0, tangentNormal, tangentFriction, 0, &u, &distance);
    rip->field_0x90 = VectorAdd(rip->field_0x90, BlendX(VectorHolderFromFloat((1.0f - u) * impulseNormal).m_q, normal.m_q, VectorHolderFromFloat(u * impulseFriction).m_q, direction));
    rip->field_0xD0 = ScaleAddX(rip->field_0xD0, BlendX(VectorHolderFromFloat((1.0f - u) * impulseNormal).m_q, angularNormal, VectorHolderFromFloat(u * impulseFriction).m_q, angularFriction), VectorHolderFromFloat(ReciprocalInertia(radius)).m_q);
    if (((VECTOR *)&rip->field_0x90)->z < g_2c1f68) {
        ((VECTOR *)&rip->field_0x90)->z = g_2c1f68;
        ForceRipFade__FP3RIPf(rip, g_2c1f6c);
    }
    float depth = LaneX(GeneralFromVector(DotProduct(VectorSub(pos.m_q, rip->pos), normal.m_q)));
    rip->pos = ScaleAddX(rip->pos, normal.m_q, VectorHolderFromFloat(GMax(depth, 0.0f) + 1.0f).m_q);
    return 1;
}
