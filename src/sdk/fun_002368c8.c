#ifndef __mips__
#include <stdarg.h> /* host: the arguments after the last named one go on to func_00235B08 as a va_list; retail points at the first unnamed slot with __builtin_next_arg */
#endif
#include "types.h"

#ifdef __mips__
s32 func_00235B08(s32, s32, s32, s32, void *);
#else
s32 func_00235B08(s32, s32, s32, s32, va_list);
#endif

s32 func_002368C8(s32 arg0, s32 arg1, s32 *arg2, s32 arg3, ...) {
#ifdef __mips__
    void *args;
#else
    va_list args;
#endif
    s32 result;

#ifdef __mips__
    args = (char *)__builtin_next_arg(arg3) - 0x20;
#else
    va_start(args, arg3);
#endif
    result = func_00235B08(arg0, arg1, *arg2, arg3, args);
#ifndef __mips__
    va_end(args);
#endif
    *arg2 -= result;
    return result;
}
