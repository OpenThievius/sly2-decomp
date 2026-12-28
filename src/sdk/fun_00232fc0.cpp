extern "C" {
int snd_SendIOPCommandAndWait(int, int, int);
int func_00232FC0() {
    return snd_SendIOPCommandAndWait(0x40, 0, 0);
}
}
