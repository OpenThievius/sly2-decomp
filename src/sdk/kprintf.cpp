#include "interrupts.h"
#ifndef __mips__
#include <stdarg.h> /* host: the arguments after format go on to _vformat as a va_list; retail points at the first unnamed slot with __builtin_next_arg */
#endif
extern "C" {
#ifdef __mips__
int _vformat(void *, char *, unsigned int, char *, char *);
#else
int _vformat(void *, char *, unsigned int, char *, va_list);
#endif
int _PutcSerial();
}
void snd_FormatVarargs(char *format, ...) {
#ifdef __mips__
    char *args;
#else
    va_list args;
#endif
    int buf[4];
    buf[0] = 0;
    int wasFlagged = DIntr();
#ifdef __mips__
    args = (char *)__builtin_next_arg(format) - 56;
    _vformat((void *)_PutcSerial, (char *)buf, 0xFFFFFFFF, format, args);
#else
    va_start(args, format);
    _vformat((void *)_PutcSerial, (char *)buf, 0xFFFFFFFF, format, args);
    va_end(args);
#endif
    if (wasFlagged) {
        EIntr();
    }
}
