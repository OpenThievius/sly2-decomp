#include "mathexception.h"
extern "C" {
float __ieee754_sqrtf(float);
int func_0024A0C0(float);
int matherr(struct MATHEXCEPTION *);
int *func_002401C8(void);
extern int RO_002AC138;
extern double RO_002AB940;
float sqrtf(float x) {
    struct MATHEXCEPTION exc;
    float z = __ieee754_sqrtf(x);
    int version = RO_002AC138;
    if (version == -1 || func_0024A0C0(x)) return z;
    if (x < 0.0f) {
        exc.type = 1;
        exc.name = "sqrtf";
        exc.errorNumber = 0;
        exc.firstArgument = exc.secondArgument = (double)x;
        if (version == 0) exc.returnValue = 0.0;
        else exc.returnValue = RO_002AB940;
        if (RO_002AC138 == 2) *func_002401C8() = 0x21;
        else if (!matherr(&exc)) *func_002401C8() = 0x21;
        if (exc.errorNumber != 0) *func_002401C8() = exc.errorNumber;
        return (float)exc.returnValue;
    }
    return z;
}
}
