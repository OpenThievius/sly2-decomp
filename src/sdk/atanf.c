// SPDX-License-Identifier: GPL-3.0-or-later
typedef union { float value; unsigned int word; } ieee_float_shape_type;
#define GET_FLOAT_WORD(i, d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
typedef union { float value; int bits; } FloatBits;
/* the arctangent of 0.5, 1, 1.5 and infinity, as a high and a low part */
static const float angleHigh[4] = {0.4636476f, 0.7853981f, 0.9827937f, 1.5707963f};
static const float angleLow[4] = {5.0121582e-09f, 3.7748947e-08f, 3.4473217e-08f, 7.5497894e-08f};
static const float coefficients[11] = {0.33333334f, -0.2f, 0.14285715f, -0.111111104f, 0.09090887f, -0.07691876f, 0.06661073f, -0.058335703f, 0.04976878f, -0.03653157f, 0.01628582f};
static const float one = 1.0f;
static const float huge = 1.0e30f;
float func_00244EF8(float); // fabsf, called out of line (the compiler inlines the fabsf name)
float atanf(float x) {
    float result, weight, square, odd, even;
    int highWord, absoluteWord, id;
    GET_FLOAT_WORD(highWord, x);
    absoluteWord = highWord & 0x7FFFFFFF;
    if (absoluteWord > 0x507FFFFF) {
        if (absoluteWord > 0x7F800000) {
            return x + x;
        }
        if (highWord > 0) {
            return angleHigh[3] + angleLow[3];
        }
        return -angleHigh[3] - angleLow[3];
    }
    if (absoluteWord < 0x3EE00000) {
        if (absoluteWord < 0x31000000) {
            if (huge + x > one) {
                return x;
            }
        }
        id = -1;
    } else {
        x = func_00244EF8(x);
        if (absoluteWord < 0x3F980000) {
            if (absoluteWord < 0x3F300000) {
                id = 0;
                x = (2.0f * x - 1.0f) / (2.0f + x);
            } else {
                id = 1;
                x = (x - 1.0f) / (x + 1.0f);
            }
        } else {
            if (absoluteWord < 0x401C0000) {
                id = 2;
                x = (x - 1.5f) / (1.0f + 1.5f * x);
            } else {
                id = 3;
                x = -1.0f / x;
            }
        }
    }
    square = x * x;
    weight = square * square;
    odd = square * (coefficients[0] + weight * (coefficients[2] + weight * (coefficients[4] + weight * (coefficients[6] + weight * (coefficients[8] + weight * coefficients[10])))));
    even = weight * (coefficients[1] + weight * (coefficients[3] + weight * (coefficients[5] + weight * (coefficients[7] + weight * coefficients[9]))));
    if (id < 0) {
        return x - x * (odd + even);
    }
    result = angleHigh[id] - ((x * (odd + even) - angleLow[id]) - x);
    return highWord < 0 ? -result : result;
}
