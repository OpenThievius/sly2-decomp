#include "types.h"
#include "ee.h"

extern s32 g_cdFuncCurrent;
extern s32 g_cdReadPos;

s32 sceCdGetReadPos(void) {
    if (g_cdFuncCurrent == 1) {
        return *(s32 *)EE_UNCACHED(&g_cdReadPos);
    }
    return 0;
}
