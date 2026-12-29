extern "C" {
extern char g_clientdataPad[];
extern int g_abPadRpc[];
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
int scePadGetModVersion(void) {
    g_abPadRpc[0] = 0x12;
    int status = sceSifCallRpc(g_clientdataPad, 1, 0, g_abPadRpc, 0x80, g_abPadRpc, 0x80, 0, 0);
    if (status < 0) return 0;
    return g_abPadRpc[3];
}
}
