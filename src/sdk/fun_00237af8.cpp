#include "sema.h"
extern "C" {
int CreateSema(SEMAPARAM *);
extern int D_002C4A84;
void func_00237AF8(void) {
    SEMAPARAM param;
    if (D_002C4A84 == -1) {
        param.initCount = 1;
        param.maxCount = 1;
        param.option = "SceStdioFioSema";
        D_002C4A84 = CreateSema(&param);
    }
}
}
