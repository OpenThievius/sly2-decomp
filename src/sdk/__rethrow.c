// SPDX-License-Identifier: GPL-3.0-or-later
/* Corresponds to libgcc's __rethrow (the compiler's exception runtime); written from retail's code, no libgcc source read (ruled 2026-12-25) */
// C, not C++: the unwinding builtins below exist only in the C front end of this compiler. Built with -fexceptions.
#include "types.h"
typedef struct UnwindFrame {
    void *stackAddress; /* the stack pointer the frame's caller had */
    int unknown_0x4;
    s64 unknown_0x8[0x5D];
} UnwindFrame;

typedef struct EhContext {
    void *handlerLabel;
    void **dynamicHandlerChain;
    void *info;
    void *tableIndex;
} EhContext;

extern EhContext *(*g_pfnGetEhContext)(void);
void __terminate(void);
UnwindFrame *func_0023FE78(void *address, UnwindFrame *output);
void *throw_helper(EhContext *context, void *address, UnwindFrame *own, UnwindFrame **target);

void __rethrow(void *index)
{
    EhContext *context = g_pfnGetEhContext();
    void *handler;
    int stackDistance;
    UnwindFrame targetStorage;
    UnwindFrame ownStorage;
    UnwindFrame *own = &ownStorage;
    UnwindFrame *target = &targetStorage;

    if (context->info == 0) {
        __terminate();
    }
    context->tableIndex = index;
here:
    target = func_0023FE78(&&here, target);
    if (target == 0) {
        __terminate();
    }
    target->stackAddress = __builtin_dwarf_cfa();
    *own = *target;
    __builtin_unwind_init();
    handler = throw_helper(context, (char *)__builtin_return_address(0) - 1, own, &target);
    stackDistance = (char *)target->stackAddress - (char *)own->stackAddress;
    __builtin_eh_return(context, stackDistance, handler);
}
