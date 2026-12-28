// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "dancer.h"
#include "vectorquad.h"
#include "asegmsg.h"
#define MESSAGE_ANIMATION_EVENT 9
/* the events of a dancer's animations */
#define EVENT_MOVE_STARTED 0x27
#define EVENT_MOVE_ENDED 0x28
#define EVENT_TAKE_VELOCITY 0x15E

/* DANCER::Slot35 is called by hand through the virtual table, whose pointer is read before velGoal is stored. */
struct DANCERVTABLE { u8 unknown_0x0[0x118]; short delta; short index; void (*fn)(char *, QW); };
struct DANCERVTVIEW { u8 unknown_0x0[0xC]; DANCERVTABLE *vt; };

extern "C" {
struct PO;
void HandlePoMessage(PO *ppo, int msgid, void *pv);
QW VelLoFromAsega(float t, void *plo, ASEGA *asega);
}
extern "C" void HandleDancerMessage(DANCER *dancer, int message, ASEGMSG *event)
{
    HandlePoMessage(dancer, message, event);
    if (message == MESSAGE_ANIMATION_EVENT) {
        ASEGA *sender = event->pasega;
        if (sender->paloRoot == dancer) {
            switch (event->event) {
            case EVENT_MOVE_STARTED:
                dancer->fMove = 1;
                break;
            case EVENT_MOVE_ENDED:
                dancer->fMove = 0;
                break;
            case EVENT_TAKE_VELOCITY: {
                QW velocity = VelLoFromAsega(event->arg, dancer, sender);
                DANCERVTABLE *vtable = ((DANCERVTVIEW *)dancer)->vt;
                VECTORQUAD scale;
                scale.q = VectorFromFloat(-1.0f);
                dancer->velGoal = VectorScaleX(velocity, scale.q);
                QW *rows = (QW *)&dancer->matHeading;
                QW row0 = rows[0];
                QW row1 = rows[1];
                QW row2 = rows[2];
                char *self = (char *)dancer + vtable->delta;
                void (*fn)(char *, QW) = vtable->fn;
                QW velocityWorld = TransformVector(velocity, row0, row1, row2);
                fn(self, velocityWorld);
                break;
            }
            }
        }
    }
}
