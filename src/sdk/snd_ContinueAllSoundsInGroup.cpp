#include "types.h"
void snd_SendIOPCommandNoWait(int command, int size, char *data, void (*callback)(int, u64), u64 value);
extern "C" {

void snd_ContinueAllSoundsInGroup(int a0) {
    int buf[4];
    buf[0] = a0;
    snd_SendIOPCommandNoWait(0x17, 4, (char *)buf, 0, 0);
}
}
