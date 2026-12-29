#include "sema.h"
extern "C" {
int CreateSema(SEMAPARAM *);
extern int g_idSemaSceFs;
void func_00237AF8(void) {
    SEMAPARAM param;
    if (g_idSemaSceFs == -1) {
        param.initCount = 1;
        param.maxCount = 1;
        param.option = "SceStdioFioSema";
        g_idSemaSceFs = CreateSema(&param);
    }
}
}
