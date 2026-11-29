extern "C" {
typedef void (*SndCommandCallback)(int, unsigned long);
int snd_SendIOPCommandNoWait__FiiPcPFiUl_vUl(int, int, char *, SndCommandCallback, unsigned long);
void snd_SoundIsStillPlaying_CB(int arg0, SndCommandCallback callback, unsigned long callbackArgument) {
    int buf[4];
    buf[0] = arg0;
    snd_SendIOPCommandNoWait__FiiPcPFiUl_vUl(0x19, 4, (char *)buf, callback, callbackArgument);
}
}
