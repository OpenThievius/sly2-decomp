#include "mathexception.h"
extern "C" {
float __ieee754_atan2f(float, float);
int func_0024A0C0(float);
int matherr(struct MATHEXCEPTION *);
int *func_002401C8(void);
extern int RO_002AC138;
float atan2f(float y, float x) {
    struct MATHEXCEPTION exc;
    float z = __ieee754_atan2f(y, x);
    int version = RO_002AC138;
    if (version == -1 || func_0024A0C0(x) || func_0024A0C0(y)) return z;
    if (x == 0.0f && y == 0.0f) {
        exc.firstArgument = (double)y;
        exc.secondArgument = (double)x;
        exc.returnValue = 0.0;
        exc.type = 1;
        exc.name = "atan2f";
        exc.errorNumber = 0;
        if (version == 2) *func_002401C8() = 0x21;
        else if (!matherr(&exc)) *func_002401C8() = 0x21;
        if (exc.errorNumber != 0) *func_002401C8() = exc.errorNumber;
        return (float)exc.returnValue;
    }
    return z;
}
}
