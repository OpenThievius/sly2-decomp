#include "mathbits.h"
extern "C" {
static const float one = 1.0f;
static const float C1 = 4.1666667908e-02f;
static const float C2 = -1.3888889225e-03f;
static const float C3 = 2.4801587642e-05f;
static const float C4 = -2.7557314297e-07f;
static const float C5 = 2.0875723372e-09f;
static const float C6 = -1.1359647598e-11f;
float __kernel_cosf(float x, float y) {
    float a, hz, z, r, qx;
    int ix;
    GET_FLOAT_WORD(ix, x);
    ix &= 0x7fffffff;
    if (ix < 0x32000000) {
        if ((int)x == 0) {
            return one;
        }
    }
    z = x * x;
    r = z * (C1 + z * (C2 + z * (C3 + z * (C4 + z * (C5 + z * C6)))));
    if (ix < 0x3e99999a) {
        return one - (0.5f * z - (z * r - x * y));
    } else {
        if (ix > 0x3f480000) {
            qx = 0.28125f;
        } else {
            SET_FLOAT_WORD(qx, ix - 0x01000000);
        }
        hz = 0.5f * z - qx;
        a = one - qx;
        return a - (hz - (z * r - x * y));
    }
}
}
