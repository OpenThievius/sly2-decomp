// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct Mat3 { QW row[3]; };
struct VT { u8 unknown_0x0[0x118]; short delta; short index; void (*fn)(char *, QW); };
struct CHASERSUB { u8 unknown_0x0[0x30]; s32 id; };
struct CHASERVIEW {
    u8 unknown_0x0[0xC];
    VT *vt;
    u8 unknown_0x10[0x194 - 0x10];
    s32 owner;
    CHASERSUB *psub;
    u8 unknown_0x19C[0x1C8 - 0x19C];
    s32 flagA;
    s32 flagB;
    u8 unknown_0x1D0[0x204 - 0x1D0];
    f32 angle;
    u8 unknown_0x208[0x210 - 0x208];
    QW world;
};
struct CHASERMSG { s32 sender; f32 value; s32 kind; };

extern "C" {
void HandlePoMessage(CHASERVIEW *, int, CHASERMSG *);
void LoadRotateMatrixRad(Mat3 *, QW, float);
QW func_00204E38(CHASERVIEW *, int, float);
}
extern QW g_2a2dc0;

extern "C" void Chaser_HandleMessage(CHASERVIEW *chaser, int message, CHASERMSG *data)
{
    HandlePoMessage(chaser, message, data);
    if (message == 9) {
        s32 sender = data->sender;
        if (sender == chaser->owner || (chaser->psub != 0 && sender == chaser->psub->id)) {
            switch (data->kind) {
            case 0x15E: {
                Mat3 rot;
                Mat3 mat;
                LoadRotateMatrixRad(&mat, g_2a2dc0, chaser->angle);
                rot = mat;
                QW vel = func_00204E38(chaser, data->sender, data->value);
                QW world = TransformVector(vel, rot.row[0], rot.row[1], rot.row[2]);
                chaser->world = world;
                VT *vt = chaser->vt;
                vt->fn((char *)chaser + vt->delta, world);
                break;
            }
            case 0x25:
                chaser->flagA = 1;
                break;
            case 0x26:
                chaser->flagA = 0;
                break;
            case 0x27:
                chaser->flagB = 1;
                break;
            case 0x28:
                chaser->flagB = 0;
                break;
            }
        }
    }
}
