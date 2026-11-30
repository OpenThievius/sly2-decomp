// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "dancer.h"
union VU_SCALE { QW q; VECTOR v; };
/* DANCER slot 35 (Slot35), seen through its vtable pointer: the virtual call is kept by hand because the typed form (dancer->Slot35)
   scores 17: it loads the vtable after the stores, retail loads it right after func_00204E38 returns */
struct VT { u8 unknown_0x0[0x118]; short delta; short index; void (*fn)(char *, QW); };
struct DANCERVTVIEW { u8 unknown_0x0[0xC]; VT *vt; };

/* message 9 (an animation event): who sent it (an ASEGA), a float argument and the event id */
struct DANCEREVENTMSG {
    /* 0x0 */ ASEGA *sender;
    /* 0x4 */ f32 arg;
    /* 0x8 */ s32 event;
};
extern "C" {
void HandlePoMessage(DANCER *, int, DANCEREVENTMSG *);
QW func_00204E38(DANCER *, ASEGA *, float);
}
extern "C" void HandleDancerMessage(DANCER *dancer, int message, DANCEREVENTMSG *data)
{
    HandlePoMessage(dancer, message, data);
    if (message == 9) {
        ASEGA *sender = data->sender;
        if (sender->paloRoot == dancer) {
            switch (data->event) {
            case 0x27:
                dancer->fMove = 1;
                break;
            case 0x28:
                dancer->fMove = 0;
                break;
            case 0x15E: {
                QW vel = func_00204E38(dancer, sender, data->arg);
                VT *vtable = ((DANCERVTVIEW *)dancer)->vt;
                VU_SCALE scale;
                scale.q = VectorFromFloat(-1.0f);
                dancer->velGoal = VectorScaleX(vel, scale.q);
                QW *rows = (QW *)&dancer->matHeading;
                QW row0 = rows[0];
                QW row1 = rows[1];
                QW row2 = rows[2];
                char *self = (char *)dancer + vtable->delta;
                void (*fn)(char *, QW) = vtable->fn;
                QW world = TransformVector(vel, row0, row1, row2);
                fn(self, world);
                break;
            }
            }
        }
    }
}
