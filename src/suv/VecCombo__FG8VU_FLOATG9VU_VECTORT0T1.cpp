#include "types.h"
#include "vu0inline.h"
// VU_FLOAT * VU_VECTOR + VU_FLOAT * VU_VECTOR: vmulax.xyzw through ACC, vmaddx.xyzw into the sum (BlendX)
struct VU_FLOAT { QW m_q; };
struct VU_VECTOR { QW m_q; };
VU_VECTOR VecCombo(VU_FLOAT gA, VU_VECTOR vecA, VU_FLOAT gB, VU_VECTOR vecB);
VU_VECTOR VecCombo(VU_FLOAT gA, VU_VECTOR vecA, VU_FLOAT gB, VU_VECTOR vecB)
{
    VU_VECTOR sum;
    sum.m_q = BlendX(gA.m_q, vecA.m_q, gB.m_q, vecB.m_q);
    return sum;
}
