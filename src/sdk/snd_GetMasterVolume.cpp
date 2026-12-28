extern "C" {
int snd_SendIOPCommandAndWait(int, int, int *);
int snd_GetMasterVolume(int value) {
    return snd_SendIOPCommandAndWait(0xA, 4, &value);
}
}
