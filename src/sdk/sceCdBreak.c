#include "types.h"
#include "ee.h"
extern volatile int g_cdFuncCurrent;  // volatile-ok: CD library busy flag, set to 8 around the RPC here and written by the interrupt callback func_002418C8 (it calls iSignalSema)
extern volatile int g_idSemaCdScmd;  // volatile-ok: the CD library semaphore id (a library semaphore id shared between threads), signalled on every exit
extern char g_clientdataCdScmd[];
extern int B_002C7940[];
extern int PrepareCdSCommand(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern int SignalSema(int);
// Choices: (1) the RPC buffer is g_clientdataCdScmd (0x2C82C0); (2) the reply is read uncached through the
// 0x20000000 alias of B_002C7940; (3) SignalSema runs on both paths; (4) g_cdFuncCurrent and g_idSemaCdScmd are volatile (see the volatile-ok
// lines).
int sceCdBreak(void)
{
    int result;
    if (PrepareCdSCommand(0x1e) == 0)
        return 0;
    g_cdFuncCurrent = 8;
    if (sceSifCallRpc(g_clientdataCdScmd, 0x16, 0, 0, 0, B_002C7940, 4, 0, 0) < 0) {
        SignalSema(g_idSemaCdScmd);
        g_cdFuncCurrent = 0;
        return 0;
    }
    g_cdFuncCurrent = 0;
    result = *(int *)EE_UNCACHED(B_002C7940);
    SignalSema(g_idSemaCdScmd);
    return result;
}
