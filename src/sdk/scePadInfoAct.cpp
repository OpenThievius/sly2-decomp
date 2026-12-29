#include "pad.h"
extern "C" {
extern PADPORT g_apadport[];
PADFRAME *func_00243270(int port, int slot);
int scePadInfoAct(int port, int slot, int actuator, int term) {
    PADFRAME *report;
    if (g_apadport[port].slot[slot].opened == 0) {
        return 0;
    }
    report = func_00243270(port, slot);
    if (report->field_0x72 != 1) {
        return 0;
    }
    if (report->modeId < 2) {
        return 0;
    }
    if (actuator >= report->actuatorCount) {
        return 0;
    }
    if (actuator == -1) {
        return report->actuatorCount;
    }
    switch (term) {
    case 1:
        return report->actuators[actuator][0];
    case 2:
        return report->actuators[actuator][1];
    case 3:
        return report->actuators[actuator][2];
    case 4:
        return report->actuators[actuator][3];
    }
    return 0;
}
}
