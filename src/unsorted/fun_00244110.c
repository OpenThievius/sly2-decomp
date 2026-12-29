// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
extern int g_idSemaMcCallback;
extern void iSignalSema(int, int);
struct SignalCopy {
    int countA;
    int countB;
    unsigned destA;
    unsigned destB;
    unsigned char bytesA[0x40];
    unsigned char bytesB[0x40];
};
void func_00244110(unsigned arg0) {
    struct SignalCopy *copy = (struct SignalCopy *)EE_UNCACHED(arg0);
    unsigned char *target;
    unsigned char *targetUncached;
    int index = 0;
    if (copy->countA != 0) {
        index = 0;
        target = (unsigned char *)copy->destA;
        targetUncached = (unsigned char *)(copy->destA | 0x20000000);
        if (copy->countA > 0) {
            do {
                unsigned char value = copy->bytesA[index];
                index++;
                *target = value;
                *targetUncached = value;
                target++;
                targetUncached++;
            } while (index < copy->countA);
        }
    }
    if (copy->countB != 0) {
        index = 0;
        target = (unsigned char *)copy->destB;
        targetUncached = (unsigned char *)(copy->destB | 0x20000000);
        if (copy->countB > 0) {
            do {
                unsigned char value = copy->bytesB[index];
                index++;
                *target = value;
                *targetUncached = value;
                target++;
                targetUncached++;
            } while (index < copy->countB);
        }
    }
    iSignalSema(g_idSemaMcCallback, index);
}
