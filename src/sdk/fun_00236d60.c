#include "types.h"
#include "ps2inline.h"

struct SifRpcClient {
    void *packet;
    int field4;
    int semaphore;
    u8 unknown_0xC[0x8];
    int field14;
    u32 globalPointer;
    void (*callback)(int);
    int callbackArgument;
    int field24;
};

struct SifRpcPacket {
    u8 unknown_0x0[0x1C];
    struct SifRpcClient *client;
    u32 command;
    int field24;
    int field28;
};

extern void iSignalSema(int);
extern void func_00236CD0(struct SifRpcClient *);

void func_00236D60(struct SifRpcPacket *packet)
{
    u32 savedGlobalPointer;
    struct SifRpcClient *client;

    switch (packet->command) {
    case 0x8000000A:
        client = packet->client;
        if (client->callback != 0) {
            savedGlobalPointer = SwapGlobalPointerFromRegisterClobber(client->globalPointer);
            client->callback(client->callbackArgument);
            ReadGlobalPointerClobber();
            WriteGlobalPointerClobber(savedGlobalPointer);
            client = packet->client;
        }
        break;
    case 0x80000009:
        client = packet->client;
        client->field24 = packet->field24;
        client->field14 = packet->field28;
        break;
    case 0x8000000C:
    default:
        client = packet->client;
        break;
    }
    if (client->semaphore >= 0) {
        iSignalSema(client->semaphore);
    }
    func_00236CD0(client->packet);
    client->packet = 0;
}
