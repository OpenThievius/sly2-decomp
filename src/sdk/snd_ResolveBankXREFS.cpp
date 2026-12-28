#include "types.h"
void snd_SendIOPCommandNoWait(int command, int size, char *data, void (*callback)(int, u64), u64 value);
extern "C" {

void snd_ResolveBankXREFS(void) {
    snd_SendIOPCommandNoWait(8, 0, 0, 0, 0);
}
}
