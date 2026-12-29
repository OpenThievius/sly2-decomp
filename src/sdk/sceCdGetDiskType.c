#include "types.h"
#include "ee.h"
extern int g_idSemaCdScmd;
extern int D_002C7940;
extern int g_clientdataCdScmd;

extern int PrepareCdSCommand(int mode);
extern int sceSifCallRpc(int *client, int rpcNumber, int callMode, int *sendBuffer, int sendSize,
                         int *recvBuffer, int recvSize, void *endFunction, void *endParam);
extern void SignalSema(int semaphoreId);

int sceCdGetDiskType(void)
{
    int result;

    if (PrepareCdSCommand(1) == 0)
        return -1;
    result = sceSifCallRpc(&g_clientdataCdScmd, 3, 0, 0, 0, &D_002C7940, 4, 0, 0);
    if (result < 0) {
        SignalSema(g_idSemaCdScmd);
        return -1;
    }
    result = *(int *)EE_UNCACHED(&D_002C7940);
    SignalSema(g_idSemaCdScmd);
    return result;
}
