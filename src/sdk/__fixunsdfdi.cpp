#include "types.h"

extern "C" {
int dpcmp(double a, double b);
double __muldf3(double a, double b);
double __subdf3(double a, double b);
double __adddf3(double a, double b);
double __floatdidf(s64 value);
u32 func_0023DED0(double a);
}

extern "C" s64 __fixunsdfdi(f64 value) {
    f64 floored;
    s64 result = 0;

    if (dpcmp(value, 0.0) < 0) {
        return 0;
    }
    result = (s64)func_0023DED0(__muldf3(value, 2.3283064365386963e-10)) << 32;
    if (result >= 0) {
        floored = __floatdidf(result);
    } else {
        floored = __floatdidf((result & 1) | ((u64)result >> 1));
        floored = __adddf3(floored, floored);
    }
    value = __subdf3(value, floored);
    if (dpcmp(value, 0.0) < 0) {
        result -= (u32)func_0023DED0(__subdf3(0.0, value));
    } else {
        result += (u32)func_0023DED0(value);
    }
    return result;
}
