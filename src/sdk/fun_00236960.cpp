#include "interrupts.h"
#ifndef __mips__
#include <stdarg.h> /* host: the arguments after ctx go on to _vformat as a va_list; retail points at the first unnamed slot with __builtin_next_arg */
#endif
#include "types.h"
extern "C" {
#ifdef __mips__
typedef char *va_list;
#endif
s32 _vformat(s32 (*)(s32, s32, s32), s32 *, u32, s32, va_list);
s32 _PutcDeci2(s32, s32, s32);
void func_00236960(s32 ctx, ...) {
    s32 state[4];
    state[0] = 0;
    s32 interruptsWereEnabled = DIntr();
#ifdef __mips__
    _vformat(_PutcDeci2, state, 0xFFFFFFFF, ctx, (va_list)__builtin_next_arg(ctx) - 56);
#else
    va_list args;
    va_start(args, ctx);
    _vformat(_PutcDeci2, state, 0xFFFFFFFF, ctx, args);
    va_end(args);
#endif
    if (interruptsWereEnabled != 0) {
        EIntr();
    }
}
}
