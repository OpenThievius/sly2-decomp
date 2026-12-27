/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ehcontext.h"
extern "C" {
void __terminate(void);
s32 malloc(unsigned int);
void *memset(void *destination, s32 value, u32 size);
EHCONTEXTBLOCK *new_eh_context(void) {
    EHCONTEXTBLOCK *block = (EHCONTEXTBLOCK *)malloc(0x18);
    if (block == 0) {
        __terminate();
    }
    memset(block, 0, 0x18);
    block->context.dynamicHandlerChain = block->handlerChain;
    return block;
}
}
