#include "types.h"
#include "sema.h"
#include "sifremote.h"
extern "C" {
int CreateSema(SEMAPARAM *);
void DeleteSema(int);
void WaitSema(int);
SifRpcPacket *_sceRpcGetPacket(void *);
void _sceRpcFreePacket(SifRpcPacket *);
int sceSifSendCmd(unsigned int, SifRpcPacket *, int, int, int, int);
extern char g_sifrpcdata[];
int sceSifBindRpc(SifRpcClient *client, int serverId, int mode) {
    SEMAPARAM param;
    client->field_0x10 = 0;
    client->field_0x24 = 0;
    SifRpcPacket *packet = _sceRpcGetPacket(g_sifrpcdata);
    if (packet == 0) {
        return -1;
    }
    client->packet = packet;
    client->field_0x4 = packet->field_0x18;
    packet->rpcNumber = serverId;
    packet->self = packet;
    packet->client = client;
    if ((mode & 1) == 0) {
        param.maxCount = 1;
        param.option = "SceSifrpcBind";
        param.initCount = 0;
        client->semaphore = CreateSema(&param);
        if (client->semaphore < 0) {
            _sceRpcFreePacket(packet);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, packet, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(packet);
            DeleteSema(client->semaphore);
            return -2;
        }
        WaitSema(client->semaphore);
        DeleteSema(client->semaphore);
        return 0;
    }
    client->semaphore = -1;
    if (sceSifSendCmd(0x80000009, packet, 0x40, 0, 0, 0) == 0) {
        _sceRpcFreePacket(packet);
        return -2;
    }
    return 0;
}
}
