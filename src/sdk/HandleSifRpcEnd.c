#include "types.h"
#include "ps2inline.h"
#include "sifremote.h"

struct SifRpcAnswer {
    u8 unknown_0x0[0x1C];
    struct SifRpcClient *client;
    u32 command;
    int field24;
    int field28;
};

extern void iSignalSema(int);
extern void _sceRpcFreePacket(struct SifRpcPacket *);

void HandleSifRpcEnd(struct SifRpcAnswer *packet)
{
    u32 savedGlobalPointer;
    struct SifRpcClient *client;

    switch (packet->command) {
    case 0x8000000A:
        client = packet->client;
        if (client->endFunction != 0) {
            savedGlobalPointer = SwapGlobalPointerFromRegisterClobber(client->globalPointer);
            client->endFunction(client->endData);
            ReadGlobalPointerClobber();
            WriteGlobalPointerClobber(savedGlobalPointer);
            client = packet->client;
        }
        break;
    case 0x80000009:
        client = packet->client;
        client->field_0x24 = packet->field24;
        client->field_0x14 = packet->field28;
        break;
    case 0x8000000C:
    default:
        client = packet->client;
        break;
    }
    if (client->semaphore >= 0) {
        iSignalSema(client->semaphore);
    }
    _sceRpcFreePacket(client->packet);
    client->packet = 0;
}
