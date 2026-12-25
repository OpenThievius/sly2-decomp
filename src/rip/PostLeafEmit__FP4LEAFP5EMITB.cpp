// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"

extern "C" {
void func_001CE9B8();
float GRandInRange(float, float);
MATRIX3Q LoadLookAtMatrix(QW);
}

/* a tumbling effect: a RIP (rip.h), of which only the rotation is written here */
struct LEAF { u8 unknown_0x0[0x40]; MATRIX3Q rotation; };
struct EMITB;

/* Turns a tumbling effect to face a random direction above the horizon. */
void PostLeafEmit(LEAF *effect, EMITB *record)
{
    func_001CE9B8();
    VECTOR direction;
    float x = GRandInRange(-1.0f, 1.0f);
    float y = GRandInRange(-1.0f, 1.0f);
    float z = GRandInRange(0.1f, 0.9f) + 0.1f;
    direction.x = x;
    direction.y = y;
    direction.z = z;
    MATRIX3Q facing = LoadLookAtMatrix(*(QW *)&direction);
    effect->rotation.row[0] = facing.row[0];
    effect->rotation.row[1] = facing.row[1];
    effect->rotation.row[2] = facing.row[2];
}
