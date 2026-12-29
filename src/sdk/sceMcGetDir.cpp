#include "mcclient.h"
extern "C" {
int PollSema(int);
int SignalSema(int);
char *func_00233638(char *, const char *, int);
void func_0023B170(void *, int);
void SignalMemcardEnd(void *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern MCCLIENT g_clientdataMc;
extern MCCOMMAND g_mcgetdirrequest;
extern int g_abMcReply[];
extern int g_mcFunctionCurrent;
extern int g_idSemaMc;
int sceMcGetDir(int port, int slot, const char *name, int offset, int maxEntries, void *table) {
    if (g_clientdataMc.server == 0) {
        return -0x64;
    }
    if (PollSema(g_idSemaMc) < 0) {
        return -0xC8;
    }
    if (name == 0 || *name == 0) {
        SignalSema(g_idSemaMc);
        return -0xD2;
    }
    g_mcgetdirrequest.port = port;
    g_mcgetdirrequest.slot = slot;
    g_mcgetdirrequest.offset = offset;
    g_mcgetdirrequest.maxEntries = maxEntries;
    g_mcgetdirrequest.table = table;
    func_00233638(g_mcgetdirrequest.name, name, 0x3FF);
    g_mcgetdirrequest.name[0x3FF] = 0;
    if (maxEntries >= 0) {
        func_0023B170(table, maxEntries << 6);
    }
    if (sceSifCallRpc(&g_clientdataMc, 0xD, 1, &g_mcgetdirrequest, 0x414, g_abMcReply, 4, (void *)SignalMemcardEnd, 0) != 0) {
        SignalSema(g_idSemaMc);
        return -0x5B;
    }
    g_mcFunctionCurrent = 0xD;
    return 0;
}
}
