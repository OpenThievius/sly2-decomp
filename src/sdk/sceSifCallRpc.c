#include "types.h"
#include "ps2inline.h"
#include "sema.h"
#include "sifremote.h"

extern int CreateSema(struct SEMAPARAM *);
extern void DeleteSema(int);
extern void WaitSema(int);
extern struct SifRpcPacket *_sceRpcGetPacket(void *);
extern void _sceRpcFreePacket(struct SifRpcPacket *);
extern void func_0023B170(void *, int);
extern int sceSifSendCmd(u32, struct SifRpcPacket *, int, void *, int, int);
extern char g_sifrpcdata[];

int sceSifCallRpc(struct SifRpcClient *client, int rpcNumber, int mode, void *sendBuffer, int sendSize,
                  void *receiveBuffer, int receiveSize, void (*endFunction)(void *), void *endData)
{
    struct SEMAPARAM param;
    struct SifRpcPacket *packet;

    packet = _sceRpcGetPacket(g_sifrpcdata);
    if (packet == 0) {
        return -1;
    }
    client->endData = endData;
    client->field_0x4 = packet->field_0x18;
    client->packet = packet;
    client->endFunction = endFunction;
    client->globalPointer = ReadGlobalPointer();
    packet->rpcNumber = rpcNumber;
    packet->sendSize = sendSize;
    packet->receiveBuffer = (int)receiveBuffer;
    packet->receiveSize = receiveSize;
    packet->self = packet;
    packet->client = client;
    packet->field_0x34 = client->field_0x24;
    if ((mode & 2) == 0) {
        if (sendBuffer == receiveBuffer) {
            func_0023B170(sendBuffer, sendSize < receiveSize ? receiveSize : sendSize);
        } else {
            if (sendSize > 0) {
                func_0023B170(sendBuffer, sendSize);
            }
            if (receiveSize > 0) {
                func_0023B170(receiveBuffer, receiveSize);
            }
        }
    }
    if ((mode & 1) != 0) {
        if (endFunction == 0) {
            packet->waitFlag = 0;
        } else {
            packet->waitFlag = 1;
        }
        client->semaphore = -1;
        if (sceSifSendCmd(0x8000000A, packet, 0x40, sendBuffer, client->field_0x14, sendSize) != 0) {
            return 0;
        }
        _sceRpcFreePacket(packet);
        return -2;
    }
    param.initCount = 0;
    param.option = "SceSifrpcCall";
    param.maxCount = 1;
    client->semaphore = CreateSema(&param);
    if (client->semaphore < 0) {
        _sceRpcFreePacket(packet);
        return -3;
    }
    packet->waitFlag = 1;
    if (sceSifSendCmd(0x8000000A, packet, 0x40, sendBuffer, client->field_0x14, sendSize) == 0) {
        DeleteSema(client->semaphore);
        _sceRpcFreePacket(packet);
        return -2;
    }
    WaitSema(client->semaphore);
    DeleteSema(client->semaphore);
    return 0;
}
