/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "libcstate.h"

extern "C" {
extern LIBCSTATE *g_preent;
void exit_thunk(int code) __attribute__((noreturn));

/* the C library's exit: runs the exit handlers, last registered first, then the cleanup hook, and ends the program */
void func_00233828(int code)
{
    for (EXITBLOCK *block = g_preent->exitBlocks; block != 0; block = block->next) {
        for (int index = block->count; --index >= 0;)
            block->handlers[index]();
    }
    if (g_preent->cleanup != 0)
        g_preent->cleanup(g_preent);
    exit_thunk(code);
}
}
