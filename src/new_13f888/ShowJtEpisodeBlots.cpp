#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "cm.h"
extern "C" SW g_sw;
extern "C" CM g_cm;
extern "C" int IEpisodeCurrent();
extern "C" void ShowCoinBlot(SW *);
extern "C" void ShowClueBlot(SW *);
struct LO;
extern "C" int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
struct AMB;
extern "C" AMB *NewEmitter(s32 sfxid);
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" void ShowJtEpisodeBlots(JT *pjt)
{
    if (IEpisodeCurrent() != 0) {
        ShowCoinBlot(&g_sw);
        if (CploFindSwObjectsByClass(&g_sw, 0x605, 0x5F, 0, 0, 0) != 0)
            ShowClueBlot(&g_sw);
        SetEmitterUnpositioned(NewEmitter(0x32), 0);
        g_sw.tL3 = g_2dded0.t;
        g_cm.cplook.cActivate += 1;
    }
}
