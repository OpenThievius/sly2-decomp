/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "alarm.h"
extern "C" {
extern AlarmSlot *D_002C5A48;
AlarmSlot *RemoveTimerAlarm(AlarmSlot *node) {
    AlarmSlot *next = node->next;
    AlarmSlot **link = node->link;
    if (link != 0) {
        *link = next;
    } else {
        D_002C5A48 = next;
    }
    if (next != 0) {
        next->link = node->link;
    }
    node->link = 0;
    return next;
}
}
