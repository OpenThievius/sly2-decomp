/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "libcstate.h"

extern "C" {
extern LIBCSTATE *D_002C49D4;
void exit_thunk(int code) __attribute__((noreturn));

/* the C library's exit: runs the exit handlers, last registered first, then the cleanup hook, and ends the program */
void func_00233828(int code)
{
    for (EXITBLOCK *block = D_002C49D4->exitBlocks; block != 0; block = block->next) {
        for (int index = block->count; --index >= 0;)
            block->handlers[index]();
    }
    if (D_002C49D4->cleanup != 0)
        D_002C49D4->cleanup(D_002C49D4);
    exit_thunk(code);
}
}
