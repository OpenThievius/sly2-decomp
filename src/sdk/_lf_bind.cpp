#include "sifremote.h"

extern "C" {
extern struct SifRpcClient g_clientdataLoadFile;
extern char g_abLoadFileBuffer[];
extern char B_0044C268[];
extern int g_fLoadFileBound;
int sceSifBindRpc(SifRpcClient *client, int serverId, int mode);
int sceSifCallRpc(struct SifRpcClient *client, int rpcNumber, int mode, void *sendBuffer, int sendSize,
                  void *receiveBuffer, int receiveSize, void *endFunction, void *endParameter);
void *memcpy(void *destination, const void *source, unsigned int count);

int _lf_bind(void) {
    int bindResult;
    int callResult;
    int spinCount;

    if (g_fLoadFileBound < 0) {
        for (;;) {
            bindResult = sceSifBindRpc(&g_clientdataLoadFile, 0x80000006, 0);
            if (bindResult < 0) {
                return -1;
            }
            if (g_clientdataLoadFile.field_0x24 != 0) {
                g_fLoadFileBound = 0;
                callResult = sceSifCallRpc(&g_clientdataLoadFile, 0xFF, 0, 0, 0, g_abLoadFileBuffer, 4, 0, 0);
                if (callResult < 0) {
                    return 0xFFFEFFFF;
                }
                memcpy(B_0044C268, g_abLoadFileBuffer, 4);
                return 0;
            }
            spinCount = 0x100000;
            do {
                spinCount--;
            } while (spinCount != -1);
        }
    }
    return 0;
}
}
