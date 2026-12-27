/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "script.h"
#include "sw.h"
#include "swfind.h"
#include "crv.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct ClosestCommand {
    PCMD *command;
    LO *object;
    float arc;
};

struct CONSTR;

extern SW B_003DD490;
extern const float D_002A52B0[4];
extern "C" {
void GetScriptPose(void *, QW, LO *, QW *, float *);
void FindCrvClosestPointAll(CRV *, QW, CONSTR *, QW *, QW *, float *, float *);
void FindCrvClosestPointFromS(CRV *, QW, float, CONSTR *, QW *, QW *, float *, float *);

/* the teleport, goto or run command of the script whose place is closest to from; with the previous answer in result, the curve of the
   same run command is searched from where it was */
void FindClosestScriptCmd(SCRIPT *script, QW from, ClosestCommand *result) {
    LO *object = (LO *)script;
    int skipped = 0;
    PCMDNODE *command = (PCMDNODE *)script->slPcmd.pvFirst;
    float distance = D_002A52B0[0];
    float arc;
    QW position;
    ClosestCommand best;
    while (command) {
        switch (command->pcmd.type) {
        case 11:
            skipped = 1;
            break;
        case 12:
            skipped = 0;
            break;
        case PCMDK_Teleport:
        case PCMDK_Goto:
            if (!skipped) {
                if (command->pcmd.oid != -1) {
                    LO *target = PloFindSwObject_thunk(&B_003DD490, 4, command->pcmd.oid, object);
                    GetScriptPose(script, from, target, &position, 0);
                } else if (((PCMDGOTO *)command)->ppos) {
                    position = *((PCMDGOTO *)command)->ppos;
                }
                float d = LaneX(SqrtX(SquaredLength(VectorSub(from, position))));
                if (d < distance) {
                    distance = d;
                    best.command = &command->pcmd;
                    best.object = object;
                }
            }
            break;
        case PCMDK_Run:
            if (!skipped) {
                CRV *curve = (CRV *)PloFindSwObject_thunk(&B_003DD490, 4, command->pcmd.oid, object);
                if (result && result->command == &command->pcmd)
                    FindCrvClosestPointFromS(curve, from, result->arc, 0, &position, 0, 0, &arc);
                else
                    FindCrvClosestPointAll(curve, from, 0, &position, 0, 0, &arc);
                float d = LaneX(SqrtX(SquaredLength(VectorSub(from, position))));
                if (d < distance) {
                    distance = d;
                    best.command = &command->pcmd;
                    best.object = object;
                    best.arc = arc;
                }
            }
            break;
        case PCMDK_Context: {
            int grffso = object != 0 ? 4 : 5;
            object = PloFindSwObject_thunk(&B_003DD490, grffso, command->pcmd.oid, object);
            break;
        }
        }
        command = command->pcmdNext;
    }
    if (result)
        *result = best;
}
}
