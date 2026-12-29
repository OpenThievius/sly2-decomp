extern "C" {
int snd_SendIOPCommandAndWait(int, int, char *);
int func_002322A0(int a0, int a1) {
    int buf[4];
    buf[0] = a0;
    buf[1] = a1;
    return snd_SendIOPCommandAndWait(0x1A, 8, (char *)buf);
}
}
