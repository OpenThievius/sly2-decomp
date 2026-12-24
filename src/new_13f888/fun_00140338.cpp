#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "cm.h"
extern "C" SW B_003DD490;
extern "C" CM B_002DDF40;
int IEpisodeCurrent();
void ShowCoinBlot(SW *);
void ShowClueBlot(SW *);
int CploFindSwObjectsByClass(SW *, int, int, int, int, int);
void *NewEmitter(int);
void SetEmitterUnpositioned(void *, int);
void func_00140338(JT *pjt)
{
    if (IEpisodeCurrent() != 0) {
        ShowCoinBlot(&B_003DD490);
        if (CploFindSwObjectsByClass(&B_003DD490, 0x605, 0x5F, 0, 0, 0) != 0)
            ShowClueBlot(&B_003DD490);
        SetEmitterUnpositioned(NewEmitter(0x32), 0);
        B_003DD490.tL3 = g_2dded0.t;
        B_002DDF40.cplook.cActivate = B_002DDF40.cplook.cActivate + 1;
    }
}
