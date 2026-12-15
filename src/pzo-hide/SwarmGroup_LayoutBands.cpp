// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
#include "sly2.h"
#include "lm.h"
extern "C" float SMaxCrv(CRV *);
extern "C" void SwarmGroup_LayoutBands(SWARM *, SWARMGROUP *group)
{
    float length = SMaxCrv(group->pcrv);
    int alive = group->alive;
#ifdef __mips__
    float gap = ((length * 0.5f) / (float)alive) <? group->gap;
    int riders = alive <? group->field_0x8;
#else
    float gap = (length * 0.5f) / (float)alive;
    if (group->gap < gap)
        gap = group->gap;
    int riders = alive < group->field_0x8 ? alive : group->field_0x8;
#endif
    float ridersF = (float)riders;
    float countF = (float)(alive - riders + 1);
    float lastF = (float)(riders - 1);
    float bandEnd = ((ridersF + ridersF) - 1.0f) * gap;
    float outerSpan = ridersF * gap;
    float perBand = (length - ((float)alive + (float)alive) * gap) / countF;
    float step = perBand + (gap + gap);
    float shift = step * lastF;
    float bandMin = bandEnd - shift;
    float bandMax = (bandEnd + ridersF * perBand) - shift;
    float outerMin = bandMin - outerSpan;
    float outerMax = bandMax + outerSpan;
    LM band;
    LM outer;
    band.gMin = bandMin;
    band.gMax = bandMax;
    outer.gMin = outerMin;
    outer.gMax = outerMax;

    for (SWARMRIDER *rider = (SWARMRIDER *)group->dl.head; rider != 0; rider = (SWARMRIDER *)rider->dle.next) {
        *(BYTES8 *)&rider->field_0x2C = *(BYTES8 *)&band;
        *(BYTES8 *)&rider->field_0x34 = *(BYTES8 *)&outer;
        band.gMin += step;
        band.gMax += step;
        outer.gMin += step;
        outer.gMax += step;
    }
}
