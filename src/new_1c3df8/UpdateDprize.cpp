// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "dprize.h"
#include "clock.h"
#include "ps2inline.h"

extern "C" {
void UpdateSo(DPRIZE *, float);
void func_001C6308(DPRIZE *);
void CheckDprizeBounce(DPRIZE *);
void CheckDprizeCollect(DPRIZE *);
extern float D_002C0D50;
}

extern "C" void UpdateDprize(DPRIZE *pdprize, float dt)
{
    UpdateSo(pdprize, dt);
    func_001C6308(pdprize);
    switch (pdprize->dprizes) {
    case DPRIZES_IDLE:
        if (LaneX(SquaredLength(*(QW *)&pdprize->velocity)) > 10000.0f)
            CheckDprizeBounce(pdprize);
    case DPRIZES_EXPIRING:
        CheckDprizeCollect(pdprize);
        return;
    case DPRIZES_LAUNCHED:
        if (pdprize->velocity.z < 0.0f)
            pdprize->SetDprizes(DPRIZES_FALLING);
        return;
    case DPRIZES_FALLING:
        if (pdprize->landing != 0 && pdprize->velocity.z < 25.0f) {
            pdprize->landing = 0;
            pdprize->SetDprizes(DPRIZES_IDLE);
        } else if (D_002C0D50 < g_2dded0.t - pdprize->tDprizes) {
            pdprize->SetDprizes(DPRIZES_HIDDEN);
        } else {
            CheckDprizeBounce(pdprize);
            CheckDprizeCollect(pdprize);
        }
        return;
    case DPRIZES_COLLECTED:
    case DPRIZES_HIDDEN:
    case 6:
    default:
        return;
    }
}
