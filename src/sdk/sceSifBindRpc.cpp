#include "types.h"
#include "sema.h"
#include "sifremote.h"
extern "C" {
int CreateSema(SEMAPARAM *);
void DeleteSema(int);
void WaitSema(int);
SifRpcPacket *func_00236C28(void *);
void func_00236CD0(SifRpcPacket *);
int func_0023AFA8(unsigned int, SifRpcPacket *, int, int, int, int);
extern char B_0044A600[];
int sceSifBindRpc(SifRpcClient *client, int serverId, int mode) {
    SEMAPARAM param;
    SifRpcPacket *packet;
    client->field_0x10 = 0;
    client->field_0x24 = 0;
    packet = func_00236C28(B_0044A600);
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
            func_00236CD0(packet);
            return -3;
        }
        if (func_0023AFA8(0x80000009, packet, 0x40, 0, 0, 0) == 0) {
            func_00236CD0(packet);
            DeleteSema(client->semaphore);
            return -2;
        }
        WaitSema(client->semaphore);
        DeleteSema(client->semaphore);
        return 0;
    }
    client->semaphore = -1;
    if (func_0023AFA8(0x80000009, packet, 0x40, 0, 0, 0) == 0) {
        func_00236CD0(packet);
        return -2;
    }
    return 0;
}
}
