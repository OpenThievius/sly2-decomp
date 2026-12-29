#include "types.h"
typedef struct McClient {
    int pad00[9];
    int server;
    int pad28[7];
} McClient;

typedef struct McWriteRequest {
    int fd;
    int pad04[2];
    int tailSize;
    int pad10;
    int headLength;
    sptr tailPointer;
    int pad1C;
    unsigned char data[0x10];
} McWriteRequest;

extern McClient g_clientdataMc;
extern McWriteRequest g_abMcRequest;
extern int g_abMcReply[];
extern int g_mcFunctionCurrent;
extern int g_idSemaMc;

extern int PollSema(int semaphoreId);
extern int SignalSema(int semaphoreId);
extern void FlushCache(int mode);
extern void SignalMemcardEnd(void *);
extern int sceSifCallRpc(void *client, int rpcNumber, int callMode, void *sendBuffer, int sendSize,
                         void *recvBuffer, int recvSize, void *endFunction, void *endParam);

int sceMcWrite(int fd, unsigned char *buffer, int size)
{
    unsigned int index;
    int result;
    unsigned char *alignedEnd;
    unsigned char *headBase;
    int offset;

    if (g_clientdataMc.server == 0)
        return -0x64;
    if (PollSema(g_idSemaMc) < 0)
        return -0xC8;
    g_abMcRequest.fd = fd;
    if (size < 0x11) {
        g_abMcRequest.headLength = size;
        g_abMcRequest.tailSize = 0;
        g_abMcRequest.tailPointer = 0;
    } else {
        alignedEnd = (unsigned char *)(((uptr)buffer - 1) & 0xFFFFFFF0);
        headBase = buffer - 0x10;
        offset = (int)(alignedEnd - headBase);
        g_abMcRequest.tailSize = size - offset;
        g_abMcRequest.headLength = offset;
        g_abMcRequest.tailPointer = (sptr)(buffer + offset);
    }
    for (index = 0; index < (unsigned int)g_abMcRequest.headLength; index++)
        g_abMcRequest.data[index] = buffer[index];
    FlushCache(0);
    result = sceSifCallRpc(&g_clientdataMc, 6, 1, &g_abMcRequest, 0x30, g_abMcReply, 4, (void *)SignalMemcardEnd, 0);
    if (result != 0) {
        SignalSema(g_idSemaMc);
        return -0x5B;
    }
    g_mcFunctionCurrent = 6;
    return 0;
}
