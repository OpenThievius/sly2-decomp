#include "mcclient.h"
extern "C" {
int PollSema(int);
int SignalSema(int);
void SignalMemcardEnd(void *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern MCCLIENT g_clientdataMc;
extern int g_abMcRequest[];
extern int g_abMcReply[];
extern int g_mcFunctionCurrent;
extern int g_idSemaMc;
int sceMcClose(int fd) {
    if (g_clientdataMc.server == 0) {
        return -0x64;
    }
    if (PollSema(g_idSemaMc) < 0) {
        return -0xC8;
    }
    g_abMcRequest[0] = fd;
    if (sceSifCallRpc(&g_clientdataMc, 3, 1, g_abMcRequest, 0x30, g_abMcReply, 4, (void *)SignalMemcardEnd, 0) != 0) {
        SignalSema(g_idSemaMc);
        return -0x5B;
    }
    g_mcFunctionCurrent = 3;
    return 0;
}
}
