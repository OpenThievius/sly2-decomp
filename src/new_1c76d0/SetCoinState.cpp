// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "coin.h"
#include "new_1d7780_api.h"
extern "C" {
float GRandInRange(float, float);
extern "C" CRef SetSaveValueByName(const CRef &value, const char *first, ...);
int sprintf(char *, const char *, ...);
void SetDprizeDprizes(DPRIZE *, int);
extern const char RO_002A7768[];
extern const char RO_002A7770[];
extern const char RO_002A7778[];
}

extern "C" void SetCoinState(COIN *coin, int state)
{
    if (coin->dprizes == state) return;
    switch (state) {
    case DPRIZES_IDLE:
        coin->wait = GRandInRange(coin->waitMin, coin->waitMax);
        break;
    case DPRIZES_COLLECTED: {
        CRef ref;
        char name[0x10];
        ref.m_tagk = TAGK_Nil;
        sprintf(name, RO_002A7768, coin->cur->lootkc);
        ref = GetSaveValueByName(RO_002A7770, RO_002A7778, name, 0);
        SetSaveValueByName(CRef(ref.m_tag.m_n + 1, TAGK_S32), RO_002A7770, RO_002A7778, name, 0);
        MSGSINK *psink = (MSGSINK *)coin->aoidploB[1].plo;
        if (psink) {
            SINKMSG notice;
            notice.aw[0] = state;
            notice.words.psource = coin;
            psink->Notify(notice.aw);
        }
        state = DPRIZES_HIDDEN;
        coin->HandleSpliceEvent(5, 0, 0, 0, 0);
        break;
    }
    }
    SetDprizeDprizes(coin, state);
}
