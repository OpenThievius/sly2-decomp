#include "types.h"
void snd_SendIOPCommandNoWait(int command, int size, char *data, void (*callback)(int, u64), u64 value);
extern "C" {

void snd_SetMasterVolume(int a0, int a1) {
    int buf[4];
    buf[0] = a0;
    buf[1] = a1;
    snd_SendIOPCommandNoWait(9, 8, (char *)buf, 0, 0);
}
}
