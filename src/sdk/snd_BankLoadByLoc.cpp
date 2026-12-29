#include "sdk_api.h"
#include "text_api.h"

extern "C" {
void FlushCache(int);
void func_00234F48(unsigned int *, unsigned int *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
int sceSifCheckStatRpc(void *);
int snd_FlushSoundCommands(void);
extern char g_clientdataSndLoader[];
extern unsigned int g_idSndBankLoad;
extern int g_anSndBankLoadArgs[2];
extern int D_002C4648;
extern int D_002C4688;
extern int D_002C46B8;
extern char RO_002AA1C8[];
int snd_BankLoadByLoc(int arg0, int arg1) {
    D_002C4648 = 0;
    if (D_002C4688 != 0) {
        if (D_002C46B8 == 0)
            printf("snd_BankLoadByLoc: Load already in progress!\n");
        return 0;
    }
    if (snd_StreamSafeCdSync(1) == 1) {
        if (D_002C46B8 == 0)
            printf("snd_BankLoadByLoc: CD BUSY!\n");
        return 0;
    }
    g_idSndBankLoad = 0xFFFFFFFF;
    func_00234F48(&g_idSndBankLoad, &g_idSndBankLoad + 1);
    g_anSndBankLoadArgs[0] = arg0;
    g_anSndBankLoadArgs[1] = arg1;
    while (sceSifCheckStatRpc(g_clientdataSndLoader) != 0) {
        if (D_002C46B8 == 0) {
            printf(RO_002AA1C8);
        }
        snd_FlushSoundCommands();
        FlushCache(0);
    }
    if (sceSifCallRpc(g_clientdataSndLoader, 3, 1, g_anSndBankLoadArgs, 8, &g_idSndBankLoad, 4, 0, 0) < 0) {
        if (D_002C46B8 == 0) {
            printf("989snd.c: RPC call has failed inside snd_BankLoadByLoc\n");
        }
        D_002C4648 = 0x106;
        return 0;
    }
    if (g_idSndBankLoad == 0xFFFFFFFF) {
        do {
            FlushCache(0);
        } while (g_idSndBankLoad == 0xFFFFFFFF);
    }
    return g_idSndBankLoad;
}
}
