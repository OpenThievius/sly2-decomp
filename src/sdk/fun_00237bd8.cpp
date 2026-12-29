// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "interrupts.h"
#include "fileslot.h"
#include "sifremote.h"

/* a word the RPC reply holds at any alignment */
struct UnalignedWord { s32 value __attribute__((packed)); };

extern "C" {
/* the callback record of SIF command 0x80000013: its handler func_00237B90 calls function(argument) when function is set */
struct StdioCallback { void (*function)(void *); void *argument; };
struct TwoPointers { char *first; char *second; };
void sceSifInitRpc(int mode);
void func_0023ADA8(u32 id, void *function, void *argument);
void func_00237740(int *packet);
void func_00237B90(void *packet, struct StdioCallback *record);
int sceSifBindRpc(SifRpcClient *client, int serverId, int mode);
void func_002374E0();
int WaitSema(int id);
int SignalSema(int id);
int func_002375E0(SifRpcClient *client, int a1, int a2, TwoPointers *a3, int a4, char *a5, int a6, int a7, int a8, int a9);
extern StdioCallback B_0044BE00;
extern char B_0044BDC0[];
extern SifRpcClient g_clientdataFs;
extern FILESLOT g_afileslot[0x20];
extern char B_0044B300[];
extern char g_abFsReply[];
extern TwoPointers B_0044A640;
extern UnalignedWord B_0044BDA8;
extern int D_002C4A88;
extern int g_fSceFsInitialized;
extern int D_002C4A80;

/* Starts the stdio file service: installs the two SIF command handlers, binds the IOP's file server (0x80000001), clears the 32 file entries under
   the entry semaphore and sends the server the reply buffers. Returns 0, -0x16 when the bind fails, 0xFFFEFFFF when the call does */
int func_00237BD8()
{
    SifRpcClient *client;
    StdioCallback *callback = &B_0044BE00;
    sceSifInitRpc(0);
    B_0044BE00.function = 0;
    callback->argument = 0;
    int interruptsEnabled = DIntr();
    func_0023ADA8(0x80000011, (void *)func_00237740, B_0044BDC0);
    func_0023ADA8(0x80000013, (void *)func_00237B90, callback);
    if (interruptsEnabled != 0) {
        EIntr();
    }
    for (;;) {
        client = &g_clientdataFs;
        if (sceSifBindRpc(client, 0x80000001, 0) < 0) {
            return -0x16;
        }
        if (client->field_0x24 != 0) {
            break;
        }
        for (int count = 0x100000; count != -1; count--) {
        }
    }
    func_002374E0();
    WaitSema(D_002C4A88);
    for (FILESLOT *entry = g_afileslot; entry < g_afileslot + 0x20; entry++) {
        entry->state = 0;
    }
    SignalSema(D_002C4A88);
    B_0044A640.first = B_0044B300;
    B_0044A640.second = B_0044B300 + 0x440;
    if (func_002375E0(&g_clientdataFs, 0xFF, 0, &B_0044A640, 8, g_abFsReply, 8, 0, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    B_0044BDA8 = *(UnalignedWord *)((u32)g_abFsReply | 0x20000000);
    UnalignedWord word = *(UnalignedWord *)(((u32)g_abFsReply + 4) | 0x20000000);
    D_002C4A80 = word.value == 2;
    g_fSceFsInitialized = 1;
    return 0;
}
}
