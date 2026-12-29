#include "nodeheaps.h"
#include "types.h"


/* The file's static initializer: the shared slot heaps, created by the first file that asks. */
void func_00153850(s32 initialize, s32 priority) {
    if ((priority == 0xFFFF) && (initialize != 0)) {
        UseNodeSlotheaps();
    }
}
