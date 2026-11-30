#include "types.h"
#include "ee.h"

extern s32 D_002C67A0;
extern s32 D_002C7900;

s32 sceCdGetReadPos(void) {
    if (D_002C67A0 == 1) {
        return *(s32 *)EE_UNCACHED(&D_002C7900);
    }
    return 0;
}
