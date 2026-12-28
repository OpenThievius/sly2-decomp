// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "matrix3q.h"
#include "pzo_hide.h"
#include "sma.h"
#include "asegmsg.h"

extern "C" {
struct PO;
void HandlePoMessage(PO *ppo, int msgid, void *pv);
MATRIX3Q LoadRotateMatrixRad(QW, float);
QW VelLoFromAsega(float t, void *plo, ASEGA *asega);
}
extern QW g_2a2dc0;

extern "C" void Chaser_HandleMessage(CHASER *chaser, int message, ASEGMSG *data)
{
    HandlePoMessage(chaser, message, data);
    if (message == 9) {
        ASEGA *sender = data->pasega;
        if (sender == (ASEGA *)chaser->hAsega || (chaser->hSma != 0 && sender == ((SMA *)chaser->hSma)->pasega)) {
            switch (data->event) {
            case 0x15E: {
                MATRIX3Q rot;
                MATRIX3Q mat = LoadRotateMatrixRad(g_2a2dc0, chaser->radYaw);
                rot = mat;
                QW vel = VelLoFromAsega(data->arg, chaser, data->pasega);
                QW world = TransformVector(vel, rot.row[0], rot.row[1], rot.row[2]);
                chaser->vecVelocity = world;
                chaser->Slot35(world);
                break;
            }
            case 0x25:
                chaser->field_0x1C8 = 1;
                break;
            case 0x26:
                chaser->field_0x1C8 = 0;
                break;
            case 0x27:
                chaser->field_0x1CC = 1;
                break;
            case 0x28:
                chaser->field_0x1CC = 0;
                break;
            }
        }
    }
}
