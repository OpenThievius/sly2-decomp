#include "mcclient.h"
extern "C" {
int PollSema(int);
int SignalSema(int);
char *func_00233638(char *, const char *, int);
void SignalMemcardEnd(void *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern MCCLIENT g_clientdataMc;
extern MCCOMMAND g_mcnamerequest;
extern int g_abMcReply[];
extern int g_mcFunctionCurrent;
extern int g_idSemaMc;
int sceMcDelete(int port, int slot, const char *name) {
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
    func_00233638(g_mcnamerequest.name, name, 0x3FF);
    g_mcnamerequest.port = port;
    g_mcnamerequest.slot = slot;
    g_mcnamerequest.name[0x3FF] = 0;
    g_mcnamerequest.flags = 0;
    if (sceSifCallRpc(&g_clientdataMc, 0xF, 1, &g_mcnamerequest, 0x414, g_abMcReply, 4, (void *)SignalMemcardEnd, 0) != 0) {
        SignalSema(g_idSemaMc);
        return -0x5B;
    }
    g_mcFunctionCurrent = 0xF;
    return 0;
}
}
