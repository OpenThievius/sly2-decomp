#include "types.h"

void InitDynamicTextStatics(int init, int prio);

void InitDynamicTextStatics_thunk(void) {
    InitDynamicTextStatics(1, 0xFFFF);
}
