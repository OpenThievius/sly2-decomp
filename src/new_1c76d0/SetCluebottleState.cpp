#include "dprize.h"
#include "clue.h"
#include "sw.h"
struct AMB;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
struct AMB;
AMB *NewEmitter(s32 sfxid);
struct AMB;
struct LO;
struct LO;
s128 PosLoWorld(LO *plo);
void *SpawnSwHitFx(void *, int, QW, void *);
CLUE *PpoolFromLoClone(DPRIZE *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void SetClueFound(int, int);
void ShowClueBlot(SW *psw);
void SetDprizeDprizes(DPRIZE *, int);
extern char g_sw[];
}
extern "C" void SetCluebottleState(DPRIZE *pbottle, int state)
{
    if (state == pbottle->dprizes)
        return;
    if (state == 1) {
        MSGSINK *owner = (MSGSINK *)pbottle->aoidploB[1].plo;
        if (owner != 0) {
            SINKMSG notice;
            notice.aw[0] = state;
            notice.words.psource = pbottle;
            owner->Notify(notice.aw);
        } else {
            SetEmitterUnpositioned(NewEmitter(0x29), 0);
        }
        state = 2;
        char *sw = g_sw;
        QW pos = PosLoWorld(pbottle);
        SpawnSwHitFx(sw, 0, pos, pbottle);
        pbottle->HandleSpliceEvent(5, 0, 0, 0, 0);
        CLUE *pclueClone = PpoolFromLoClone(pbottle);
        if (pclueClone != 0 && FIsBasicDerivedFrom(pclueClone, 7) != 0) {
            CLUE *pclue = PpoolFromLoClone(pbottle);
            SetClueFound(pclue->idClue, 1);
            pclue->Remove();
            ShowClueBlot((SW *)sw);
        }
    }
    SetDprizeDprizes(pbottle, state);
}
