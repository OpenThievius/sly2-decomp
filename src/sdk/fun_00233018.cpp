extern "C" {
int snd_SendIOPCommandAndWait(int, int, int);
int func_00233018() {
    return snd_SendIOPCommandAndWait(0x5B, 0, 0);
}
}
