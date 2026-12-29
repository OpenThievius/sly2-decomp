// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
#include "clock.h"
#define SENSOR_STATE_NOT_SENSED 0
#define SENSOR_STATE_SENSED 1
#define CLASS_ID_STEP 0x33
#define SPLICE_EVENT_SENSOR_STATE 0x1C
#define EVENT_TARGET_SEEN 0x13

/* what the splice event of a changed entry is given: the entry, its state and the new one */
struct SENSOREVENT { SENSORENTRY *entry; s32 *state; s32 *stateNew; };
extern "C" {
extern char g_jobmgr;
struct JOBMGR;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);

/* Changes the state of an object the sensor watches: tells the script first, then the game when a character's sensor sees it. */
void SetSensorEntryState(SENSOR *sensor, SENSORENTRY *entry, int stateNew)
{
    if (entry == 0 || stateNew == entry->state)
        return;
    if (entry->state == SENSOR_STATE_NOT_SENSED)
        entry->tFirst = g_2dded0.t;
    SENSOREVENT event;
    event.entry = entry;
    event.state = &entry->state;
    event.stateNew = &stateNew;
    sensor->HandleSpliceEvent(SPLICE_EVENT_SENSOR_STATE, 0, 3, (sptr)&event, 0);
    entry->state = stateNew;
    entry->tState = g_2dded0.t;
    if (stateNew == SENSOR_STATE_SENSED) {
        SO *watcher = sensor->psoParent;
        if (watcher != 0 && FIsBasicDerivedFrom((BASIC *)watcher, CLASS_ID_STEP) != 0)
            bevy_camera_follow_activity((JOBMGR *)&g_jobmgr, EVENT_TARGET_SEEN, watcher);
    }
}
}
