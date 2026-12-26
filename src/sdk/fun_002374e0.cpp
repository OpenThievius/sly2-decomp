#include "sema.h"
extern "C" {
int CreateSema(SEMAPARAM *);
extern int D_002C4A88;
extern int D_002C4A8C;
void func_002374E0(void) {
    SEMAPARAM param;
    if (D_002C4A88 == -1) {
        param.initCount = 1;
        param.maxCount = 1;
        param.option = "SceStdioIobSema";
        D_002C4A88 = CreateSema(&param);
        param.option = "SceStdioQueSema";
        D_002C4A8C = CreateSema(&param);
    }
}
}
