// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "ripkinds.h"

extern "C" {
struct EMITB;
void func_001CE9B8(struct RIP *effect, struct EMITB *record);
float GRandInRange(float, float);
MATRIX3Q LoadLookAtMatrix(QW);
}

struct EMITB;

/* Turns a tumbling effect to face a random direction above the horizon. */
void PostLeafEmit(LEAF *effect, EMITB *record)
{
    func_001CE9B8(effect, record);
    VECTOR direction;
    float x = GRandInRange(-1.0f, 1.0f);
    float y = GRandInRange(-1.0f, 1.0f);
    float z = GRandInRange(0.1f, 0.9f) + 0.1f;
    direction.x = x;
    direction.y = y;
    direction.z = z;
    MATRIX3Q facing = LoadLookAtMatrix(*(QW *)&direction);
    effect->rotation = facing;
}
