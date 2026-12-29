// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
extern "C" int GoalBrain_FCmdEqual(GOALCMD *pcmdA, GOALCMD *pcmdB)
{
    int type = pcmdA->type;
    if (type != pcmdB->type)
        return 0;
    switch (type) {
    case GOALCMDK_HitA1:
    case GOALCMDK_HitA2:
    case GOALCMDK_HitA3:
        return pcmdA->args.grfHit == pcmdB->args.grfHit;
    case GOALCMDK_Notice:
        return pcmdA->args.arg == pcmdB->args.arg;
    case GOALCMDK_Script:
        return pcmdA->args.arg == pcmdB->args.arg;
    case GOALCMDK_Anim:
        return pcmdA->args.arg == pcmdB->args.arg;
    case GOALCMDK_AnimB4:
        return pcmdA->args.arg == pcmdB->args.arg;
    case GOALCMDK_Search:
        return pcmdA->args.arg == pcmdB->args.arg;
    case GOALCMDK_AnimB6:
        return pcmdA->args.arg == pcmdB->args.arg;
    case GOALCMDK_Flee:
        return pcmdA->args.arg == pcmdB->args.arg;
    case GOALCMDK_B0:
        return pcmdA->args.arg == pcmdB->args.arg;
    default:
        return 1;
    }
}
