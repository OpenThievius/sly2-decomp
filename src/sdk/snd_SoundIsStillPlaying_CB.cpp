#include "types.h"
void snd_SendIOPCommandNoWait(int command, int size, char *data, void (*callback)(int, u64), u64 value);
extern "C" {
typedef void (*SndCommandCallback)(int, u64);

void snd_SoundIsStillPlaying_CB(int arg0, SndCommandCallback callback, u64 callbackArgument) {
    int buf[4];
    buf[0] = arg0;
    snd_SendIOPCommandNoWait(0x19, 4, (char *)buf, callback, callbackArgument);
}
}
