#include "types.h"
struct SUBTITLE;

void func_00227940(struct SUBTITLE *sub, char *dst);
extern s32 g_subtitle;

void func_002113B8(char *pchDestination) {
    func_00227940(&g_subtitle, pchDestination);
}
