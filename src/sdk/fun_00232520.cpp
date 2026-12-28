#include "types.h"
void snd_SendIOPCommandNoWait(int command, int size, char *data, void (*callback)(int, u64), u64 value);
extern "C" {
typedef void (*SndCommandCallback)(int, u64);

void snd_SendIOPCommand21(int a0, int a1, int a2, int a3, int a4, int a5, SndCommandCallback callback, u64 callbackArgument) {
    int buf[6];
    buf[0] = a0;
    buf[1] = a1;
    buf[2] = a2;
    buf[3] = a3;
    buf[4] = a4;
    buf[5] = a5;
    snd_SendIOPCommandNoWait(0x21, 0x18, (char *)buf, callback, callbackArgument);
}
}
