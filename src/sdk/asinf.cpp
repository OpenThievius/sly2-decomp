#include "mathexception.h"
extern "C" {
float __ieee754_asinf(float);
float func_00244EF8(float); // fabsf, called out of line (the compiler inlines the fabsf name)
int func_0024A0C0(float);
int matherr(struct MATHEXCEPTION *);
int *func_002401C8(void);
extern int RO_002AC138;
float asinf(float x) {
    struct MATHEXCEPTION exc;
    float z = __ieee754_asinf(x);
    int version = RO_002AC138;
    if (version == -1 || func_0024A0C0(x)) return z;
    if (func_00244EF8(x) > 1.0f) {
        exc.type = 1;
        exc.name = "asinf";
        exc.errorNumber = 0;
        exc.firstArgument = exc.secondArgument = (double)x;
        exc.returnValue = 0.0;
        if (version == 2) *func_002401C8() = 0x21;
        else if (!matherr(&exc)) *func_002401C8() = 0x21;
        if (exc.errorNumber != 0) *func_002401C8() = exc.errorNumber;
        return (float)exc.returnValue;
    }
    return z;
}
}
