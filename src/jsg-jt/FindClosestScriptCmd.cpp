/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "script.h"
#include "sw.h"
#include "swfind.h"
#include "crv.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct ScriptCommand : PCMD {
    QW *position;
    u8 unknown_0xC[0xC];
    ScriptCommand *next;
};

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

void FindClosestScriptCmd(SCRIPT *script, QW from, ClosestCommand *result) {
    LO *object = (LO *)script;
    int skipped = 0;
    ScriptCommand *command = (ScriptCommand *)script->slPcmd.pvFirst;
    float distance = D_002A52B0[0];
    float arc;
    QW position;
    ClosestCommand best;
    while (command) {
        switch (command->type) {
        case 11:
            skipped = 1;
            break;
        case 12:
            skipped = 0;
            break;
        case 3:
        case 7:
            if (!skipped) {
                if (command->oid != -1) {
                    LO *target = PloFindSwObject_thunk(&B_003DD490, 4, command->oid, object);
                    GetScriptPose(script, from, target, &position, 0);
                } else if (command->position) {
                    position = *command->position;
                }
                float d = LaneX(SqrtX(SquaredLength(VectorSub(from, position))));
                if (d < distance) {
                    distance = d;
                    best.command = command;
                    best.object = object;
                }
            }
            break;
        case 6:
            if (!skipped) {
                CRV *curve = (CRV *)PloFindSwObject_thunk(&B_003DD490, 4, command->oid, object);
                if (result && result->command == command)
                    FindCrvClosestPointFromS(curve, from, result->arc, 0, &position, 0, 0, &arc);
                else
                    FindCrvClosestPointAll(curve, from, 0, &position, 0, 0, &arc);
                float d = LaneX(SqrtX(SquaredLength(VectorSub(from, position))));
                if (d < distance) {
                    distance = d;
                    best.command = command;
                    best.object = object;
                    best.arc = arc;
                }
            }
            break;
        case 0: {
            // retail picks the search kind before it loads the world's address
            int grffso = object != 0 ? 4 : 5;
            object = PloFindSwObject_thunk(&B_003DD490, grffso, command->oid, object);
            break;
        }
        }
        command = command->next;
    }
    if (result)
        *result = best;
}
}
