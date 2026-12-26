#include "vu.h"
#include "vu0inline.h"
// VU_FLOAT * VU_VECTOR: the vector scaled by the float in lane x (vmulx.xyzw)
VU_VECTOR operator*(VU_FLOAT scale, VU_VECTOR vector);
VU_VECTOR operator*(VU_FLOAT scale, VU_VECTOR vector)
{
    return VU_VECTOR(VectorScaleX(vector.m_q, scale.m_q));
}
