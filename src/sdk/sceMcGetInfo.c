#include "types.h"

extern s32 g_clientdataMc[];
extern sptr g_abMcRequest[];
extern s32 g_abMcInfoReply[];
extern s32 g_abMcReply[];
#ifdef __mips__
extern s32 g_pmcType;
#else
#define g_pmcType g_clientdataMc[10]
#endif
#ifdef __mips__
extern s32 g_pmcFree;
#else
#define g_pmcFree g_clientdataMc[11]
#endif
#ifdef __mips__
extern s32 g_pmcFormat;
#else
#define g_pmcFormat g_clientdataMc[12]
#endif
extern s32 g_mcFunctionCurrent;
extern s32 g_idSemaMc;

s32 PollSema(s32);
void SignalSema(s32);
void func_0023B170(void *, s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
void func_00244518(void);

s32 sceMcGetInfo(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 rpcResult;

    if (g_clientdataMc[9] == 0) {
        return -100;
    }
    if (PollSema(g_idSemaMc) < 0) {
        return -200;
    }
    g_abMcRequest[1] = arg0;
    g_abMcRequest[2] = arg1;
    g_abMcRequest[7] = (sptr)g_abMcInfoReply;
    if (arg2 != 0) {
        g_abMcRequest[5] = 1;
    } else {
        g_abMcRequest[5] = 0;
    }
    if (arg3 != 0) {
        g_abMcRequest[4] = 1;
    } else {
        g_abMcRequest[4] = 0;
    }
    if (arg4 != 0) {
        g_abMcRequest[3] = 1;
    } else {
        g_abMcRequest[3] = 0;
    }
    g_pmcType = arg2;
    g_pmcFree = arg3;
    g_pmcFormat = arg4;
    func_0023B170(g_abMcInfoReply, 0xC0);
    rpcResult = sceSifCallRpc(g_clientdataMc, 1, 1, g_abMcRequest, 0x30, g_abMcReply, 4,
                              (void *)func_00244518, g_abMcInfoReply);
    if (rpcResult != 0) {
        SignalSema(g_idSemaMc);
        return -0x5B;
    }
    g_mcFunctionCurrent = 1;
    return 0;
}
