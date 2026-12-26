#include "vu.h"
#include "vu0inline.h"
// VU_FLOAT * VU_VECTOR + VU_FLOAT * VU_VECTOR: vmulax.xyzw through ACC, vmaddx.xyzw into the sum (BlendX)
VU_VECTOR VecCombo(VU_FLOAT gA, VU_VECTOR vecA, VU_FLOAT gB, VU_VECTOR vecB);
VU_VECTOR VecCombo(VU_FLOAT gA, VU_VECTOR vecA, VU_FLOAT gB, VU_VECTOR vecB)
{
    return VU_VECTOR(BlendX(gA.m_q, vecA.m_q, gB.m_q, vecB.m_q));
}
