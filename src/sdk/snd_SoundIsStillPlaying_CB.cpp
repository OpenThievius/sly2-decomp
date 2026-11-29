#include "types.h"
extern "C" {
typedef void (*SndCommandCallback)(int, u64);
int snd_SendIOPCommandNoWait__FiiPcPFiUl_vUl(int, int, char *, SndCommandCallback, u64);
void snd_SoundIsStillPlaying_CB(int arg0, SndCommandCallback callback, u64 callbackArgument) {
    int buf[4];
    buf[0] = arg0;
    snd_SendIOPCommandNoWait__FiiPcPFiUl_vUl(0x19, 4, (char *)buf, callback, callbackArgument);
}
}
