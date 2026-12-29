#include "mcclient.h"
struct McReadCommand_450900 { int fd; int pad4; int pad8; int size; int pad10; int pad14; void *buffer; void *table; int pad20[4]; };
extern "C" {
int PollSema(int);
int SignalSema(int);
void func_0023B170(void *, int);
void func_00244110(unsigned arg0);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern MCCLIENT g_clientdataMc;
extern McReadCommand_450900 g_abMcRequest;
extern char g_abMcInfoReply[];
extern int g_abMcReply[];
extern int g_mcFunctionCurrent;
extern int g_idSemaMc;
int sceMcRead(int fd, void *buffer, int size) {
    if (g_clientdataMc.server == 0) {
        return -0x64;
    }
    if (PollSema(g_idSemaMc) < 0) {
        return -0xC8;
    }
    g_abMcRequest.fd = fd;
    g_abMcRequest.buffer = buffer;
    g_abMcRequest.size = size;
    g_abMcRequest.table = g_abMcInfoReply;
    func_0023B170(buffer, size);
    func_0023B170(g_abMcInfoReply, 0xC0);
    if (sceSifCallRpc(&g_clientdataMc, 5, 1, &g_abMcRequest, 0x30, g_abMcReply, 4, (void *)func_00244110, g_abMcInfoReply) != 0) {
        SignalSema(g_idSemaMc);
        return -0x5B;
    }
    g_mcFunctionCurrent = 5;
    return 0;
}
}
