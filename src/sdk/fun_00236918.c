#ifndef __mips__
#include <stdarg.h> /* host: the arguments after the last named one go on to _vformat as a va_list; retail points at the first unnamed slot with __builtin_next_arg */
#endif
#include "types.h"

#ifdef __mips__
s32 _vformat(void *, void *, s32, s32, void *);
#else
s32 _vformat(void *, void *, s32, s32, va_list);
#endif
s32 _PutcStringBuffer(void);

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
    return _vformat(_PutcStringBuffer, &context, arg1, arg2, args);
#else
    va_start(args, arg2);
    s32 result = _vformat(_PutcStringBuffer, &context, arg1, arg2, args);
    va_end(args);
    return result;
#endif
}
