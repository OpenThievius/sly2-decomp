extern "C" {
int snd_SendIOPCommandAndWait(int, int, int *);
int snd_StreamSafeCheckCDIdle(int value) {
    return snd_SendIOPCommandAndWait(0x36, 4, &value);
}
}
