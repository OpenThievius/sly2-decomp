// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
int GoalBrain_FCmdEqual(GOALCMD *a, GOALCMD *b)
{
    int type = a->type;
    if (type != b->type)
        return 0;
    switch (type) {
    case 9:
    case 10:
    case 11:
        return a->args.grfHit == b->args.grfHit;
    case 4:
        return a->args.arg == b->args.arg;
    case 5:
        return a->args.arg == b->args.arg;
    case 3:
        return a->args.arg == b->args.arg;
    case 13:
        return a->args.arg == b->args.arg;
    case 2:
        return a->args.arg == b->args.arg;
    case 14:
        return a->args.arg == b->args.arg;
    case 18:
        return a->args.arg == b->args.arg;
    case 6:
        return a->args.arg == b->args.arg;
    default:
        return 1;
    }
}
