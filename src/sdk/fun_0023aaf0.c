/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ee.h"
#include "interrupts.h"
#include "sifcommand.h"
typedef struct SifPacket {
    char pad0[0xC];
    int field0C;
    void *buffer;
} SifPacket;
int AddDmacHandler(int channel, int (*handler)(int), int next);
void FlushCache(int);
int func_00235248(int);
int sceSifSendCmd(unsigned int, void *, int, int, int, int);
int sceSifGetReg(unsigned int);
void sceSifSetDChain();
int sceSifSetReg(unsigned int, int);
extern char B_0044ED00[];
extern char B_0044ED80[];
extern SifPacket B_0044EDC0;
extern int B_0044EDD4;
extern SifCommandState g_sifcmddata;
extern SifCommandHandler g_asifcmdSystemHandler[32];
extern u32 g_asifSoftwareRegister[32];
extern int g_fSifCmdInitialized;
void _set_sreg();
void func_0023AAB8();
int HandleSifDmaInterrupt(int channel);

void func_0023AAF0(void)
{
    int index;
    int registerValue;
    int value;
    DIntr();
    if (g_fSifCmdInitialized != 0) {
        EIntr();
        return;
    }
    g_fSifCmdInitialized = 1;
    g_sifcmddata.receiveBuffer = (void *)EE_UNCACHED(B_0044ED00);
    g_sifcmddata.sendBuffer = (void *)EE_UNCACHED(B_0044ED80);
    g_sifcmddata.registerValue = 0;
    g_sifcmddata.systemHandlers = g_asifcmdSystemHandler;
    g_sifcmddata.systemHandlerCount = 0x20;
    g_sifcmddata.userHandlers = 0;
    g_sifcmddata.userHandlerCount = 0;
    g_sifcmddata.softwareRegisters = g_asifSoftwareRegister;
    for (index = 0; index < 32; index++) {
        g_asifcmdSystemHandler[index].function = 0;
        g_asifcmdSystemHandler[index].argument = 0;
    }
    for (index = 0; index < 32; index++) {
        g_asifSoftwareRegister[index] = 0;
    }
    g_asifcmdSystemHandler[0].function = func_0023AAB8;
    g_asifcmdSystemHandler[1].function = _set_sreg;
    g_asifcmdSystemHandler[0].argument = &g_sifcmddata;
    g_asifcmdSystemHandler[1].argument = &g_sifcmddata;
    EIntr();
    FlushCache(0);
    if (EE_REGISTER(volatile u32, 0x1000E010) & 0x20)
        EE_REGISTER(volatile u32, 0x1000E010) = 0x20;
    if (!(EE_REGISTER(volatile u32, 0x1000C000) & 0x100))
        sceSifSetDChain();
    B_0044EDD4 = AddDmacHandler(5, HandleSifDmaInterrupt, 0);
    func_00235248(5);
    registerValue = sceSifGetReg(0x80000000);
    g_sifcmddata.registerValue = registerValue;
    if (registerValue != 0) {
        B_0044EDC0.buffer = B_0044ED00;
        sceSifSendCmd(0x80000000, &B_0044EDC0, 0x14, 0, 0, 0);
        return;
    }
    while (!(sceSifGetReg(4) & 0x20000)) {
    }
    value = sceSifGetReg(2);
    g_sifcmddata.registerValue = value;
    sceSifSetReg(0x80000000, value);
    sceSifSetReg(0x80000001, (int)&g_sifcmddata);
    B_0044EDC0.field0C = 0;
    B_0044EDC0.buffer = B_0044ED00;
    sceSifSendCmd(0x80000002, &B_0044EDC0, 0x14, 0, 0, 0);
}
