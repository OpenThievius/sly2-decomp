#ifndef __mips__
#include <stdarg.h> /* host: the arguments after the last named one go on to func_00235B08 as a va_list; retail points at the first unnamed slot with __builtin_next_arg */
#endif
#include "types.h"

#ifdef __mips__
s32 func_00235B08(void *, void *, s32, s32, void *);
#else
s32 func_00235B08(void *, void *, s32, s32, va_list);
#endif
s32 func_00236820(void);

struct PRINTCONTEXT { s32 target; };

s32 func_00236918(s32 arg0, s32 arg1, s32 arg2, ...)
{
    struct PRINTCONTEXT context;
#ifdef __mips__
    void *args;
#else
    va_list args;
#endif

    context.target = arg0;
#ifdef __mips__
    args = (char *)__builtin_next_arg(arg2) - 0x28;
    return func_00235B08(func_00236820, &context, arg1, arg2, args);
#else
    va_start(args, arg2);
    s32 result = func_00235B08(func_00236820, &context, arg1, arg2, args);
    va_end(args);
    return result;
#endif
}
