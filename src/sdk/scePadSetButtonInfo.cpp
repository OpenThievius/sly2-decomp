extern "C" {
extern char g_clientdataPad[];
extern int g_abPadRpc[];
int scePadSetReqState(int, int, int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
int scePadSetButtonInfo(int port, int slot, int mode) {
    g_abPadRpc[0] = 10;
    g_abPadRpc[3] = mode;
    g_abPadRpc[1] = port;
    g_abPadRpc[2] = slot;
    if (sceSifCallRpc(g_clientdataPad, 1, 0, g_abPadRpc, 0x80, g_abPadRpc, 0x80, 0, 0) < 0) return 0;
    if (g_abPadRpc[4] == 1) scePadSetReqState(port, slot, 2);
    return g_abPadRpc[4];
}
}
