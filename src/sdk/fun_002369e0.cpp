#ifndef __mips__
#include <stdarg.h> /* host: the arguments after format go on to func_00235B08 as a va_list; retail points at the first unnamed slot with __builtin_next_arg */
#endif
extern "C" {
int func_00239450(void);
void func_002394A0(void);
#ifdef __mips__
int func_00235B08(void *, char *, unsigned int, char *, char *);
#else
int func_00235B08(void *, char *, unsigned int, char *, va_list);
#endif
int func_002368A0();
}
void snd_FormatVarargs(char *format, ...) {
#ifdef __mips__
    char *args;
#else
    va_list args;
#endif
    int buf[4];
    int wasFlagged;
    buf[0] = 0;
    wasFlagged = func_00239450();
#ifdef __mips__
    args = (char *)__builtin_next_arg(format) - 56;
    func_00235B08((void *)func_002368A0, (char *)buf, 0xFFFFFFFF, format, args);
#else
    va_start(args, format);
    func_00235B08((void *)func_002368A0, (char *)buf, 0xFFFFFFFF, format, args);
    va_end(args);
#endif
    if (wasFlagged) {
        func_002394A0();
    }
}
