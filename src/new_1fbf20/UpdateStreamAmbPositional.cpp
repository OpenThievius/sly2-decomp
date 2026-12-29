#include "types.h"
#include "sly2.h"
#include "lo.h"
#include "streamamb.h"
extern "C" {
int FFloatsNear(float a, float b, float tolerance);
}
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void UpdateAmbPositional(AMB *);
extern "C" void CalculateVolPan(AMB *, QW, void *, float *, int *);
extern "C" void SetAmbSlotPan(STREAMAMB *amb, unsigned slot, int degrees);
extern "C" void SetAmbSlotVolume(STREAMAMB *amb, unsigned slot, float vol);
extern QW g_2a2dd0;
#include "ps2inline.h"

static inline int Near(float a, float b) { return FFloatsNear(a, b, 0.0001f); }

static inline int FNearPos(QW pos, QW posOther)
{
    int fNear = 0;
    if (Near(LaneX(posOther), LaneX(pos))) {
        float yOther = LaneYInGeneralRegister(posOther);
        float y = LaneYInGeneralRegister(pos);
        if (Near(yOther, y))
            fNear = Near(LaneZInGeneralRegister(posOther), LaneZInGeneralRegister(pos)) != 0;
    }
    return fNear;
}

extern "C" void UpdateStreamAmbPositional(STREAMAMB *pamb)
{
    /* without an object, a position equal to g_2a2dd0 is not converted or updated */
    if (pamb->palo != 0 || !FNearPos(pamb->pos, g_2a2dd0))
        UpdateAmbPositional(pamb);
    for (int islot = 0; islot < 6; islot++) {
        int cent = pamb->count[islot];
        if (cent == 0)
            continue;
        float vol = 0.0f;
        int deg = 0;
        int *pdeg = &deg;
        int cactive = 0;
        for (int ient = 0; ient < cent; ient++) {
            AMBSLOTSOURCE *pent = &pamb->src[islot][ient];
            LO *palo = pent->palo;
            if (palo == 0 || ((palo->grfo >> 60) & 1) == 0)
                continue;
            cactive++;
            float falloff;
            CalculateVolPan(pamb, PosLoWorld(palo), &pent->lmMin, &falloff, pdeg);
            pdeg = 0;
            float volSource = falloff * pent->vol;
            vol = vol > volSource ? vol : volSource;
        }
        SetAmbSlotPan(pamb, islot, cactive != 1 ? 0 : deg);
        SetAmbSlotVolume(pamb, islot, vol);
    }
}
