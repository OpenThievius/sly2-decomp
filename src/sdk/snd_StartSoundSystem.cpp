// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sifremote.h"
#include "sndcall.h"
#include "text_api.h"
extern "C" {
struct SndReturnBuffer {
    volatile int field0; // volatile-ok: IOP-side 989snd writes this return word over SIF DMA
    u8 unknown_0x4[0xC];
    volatile int field10; // volatile-ok: IOP-side 989snd writes this return word over SIF DMA
    u8 unknown_0x14[0x2C];
};
struct SndStartCommand {
    SndReturnBuffer *returns;
    unsigned int flags;
};
int snd_SendIOPCommandAndWait(int command, int size, void *payload);
int sceSifBindRpc(SifRpcClient *client, int serverId, int mode);
void sceSifInitRpc(int mode);
extern SifRpcClient g_clientdataSnd;
extern int g_abSndCommands0[];
extern int g_abSndCommands1[];
extern SndCall g_asndcall0[];
extern SndCall g_asndcall1[];
extern int g_anSndReturns0[];
extern int g_anSndReturns1[];
extern SndReturnBuffer B_00448400;
extern SifRpcClient g_clientdataSndLoader;
extern unsigned int g_idSndBankLoad;
extern int *g_apSndCommandBuffer[];
extern int g_acbSndCommandFree[];
extern SndCall *g_apSndCallTable[];
extern int *g_apSndReturnBuffer[];
extern int D_002C4688;
extern SndCall g_sndcallPending;
extern int D_002C46B8;

void snd_StartSoundSystem(unsigned int flags) {
    SndStartCommand command;
    g_apSndCommandBuffer[0] = g_abSndCommands0;
    g_apSndCommandBuffer[1] = g_abSndCommands1;
    g_apSndReturnBuffer[0] = g_anSndReturns0;
    g_apSndReturnBuffer[1] = g_anSndReturns1;
    g_apSndCallTable[0] = g_asndcall0;
    g_apSndCallTable[1] = g_asndcall1;
    if (flags & 2) {
        D_002C46B8 = 1;
    } else {
        D_002C46B8 = 0;
    }
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&g_clientdataSnd, 0x123456, 0) < 0) {
            printf("error: sceSifBindRpc in %s, at line %d\n", "c:\\vss\\p3/989snd.cpp", 181);
            for (;;) {
            }
        }
        for (int delay = 0x270F; delay != -1; delay--) {
        }
        if (g_clientdataSnd.field_0x24 != 0) {
            break;
        }
    }
    D_002C4688 = 0;
    g_sndcallPending.function = 0;
    g_sndcallPending.argument = 0;
    g_idSndBankLoad = 0;
    for (;;) {
        if (sceSifBindRpc(&g_clientdataSndLoader, 0x123457, 0) < 0) {
            printf("error: sceSifBindRpc in %s, at line %d\n", "c:\\vss\\p3/989snd.cpp", 202);
            for (;;) {
            }
        }
        for (int delay = 0x270F; delay != -1; delay--) {
        }
        if (g_clientdataSndLoader.field_0x24 != 0) {
            break;
        }
    }
    B_00448400.field0 = 0;
    B_00448400.field10 = 0;
    g_acbSndCommandFree[0] = 0xFFC;
    g_acbSndCommandFree[1] = 0xFFC;
    g_abSndCommands0[0] = 0;
    g_abSndCommands1[0] = 0;
    command.returns = &B_00448400;
    command.flags = flags;
    snd_SendIOPCommandAndWait(0, 8, &command);
}
}
