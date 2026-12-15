// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
struct ExitList {
    ExitList *next;
    int count;
    void (*callbacks[1])();
};
struct ExitState {
    u8 unknown_0x0[0x3C];
    void (*cleanup)(ExitState *);
    u8 unknown_0x40[0x108];
    ExitList *list;
};
extern "C" ExitState *D_002C49D4;
extern "C" void exit_thunk(int) __attribute__((noreturn));
// Near 11: the callback pointer and index use the opposite saved registers.
extern "C" void func_00233828(int code)
{
    ExitList *list = D_002C49D4->list;
    while (list) {
        int index = list->count - 1;
        if (index >= 0) {
            void (**callback)() = &list->callbacks[index];
            do {
                (*callback--)();
            } while (--index >= 0);
        }
        list = list->next;
    }
    ExitState *state = D_002C49D4;
    if (state->cleanup)
        state->cleanup(state);
    exit_thunk(code);
}
