extern "C" {
int sceMcOpen(int port, int slot, const char *name, int flags);
extern int g_mcFunctionCurrent;
int sceMcMkdir(int port, int slot, const char *name) {
    int result = sceMcOpen(port, slot, name, 0x40);
    if (result == 0) {
        g_mcFunctionCurrent = 0xB;
    }
    return result;
}
}
