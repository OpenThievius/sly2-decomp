#include "fileslot.h"
extern "C" {
extern int D_002C4A88;
extern struct FILESLOT g_afileslot[32];
void func_002374E0(void);
int WaitSema(int);
int SignalSema(int);
struct FILESLOT *get_iob(unsigned int index) {
    func_002374E0();
    WaitSema(D_002C4A88);
    if (index >= 0x20) {
        SignalSema(D_002C4A88);
        return 0;
    }
    struct FILESLOT *slot = &g_afileslot[index];
    SignalSema(D_002C4A88);
    return slot;
}
}
