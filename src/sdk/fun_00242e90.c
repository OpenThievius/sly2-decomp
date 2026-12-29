#include "interrupts.h"
typedef struct SlotEntry {
    int fourth;
    int fifth;
    int sixth;
    int seventh;
    int first;
    int second;
    int third;
} SlotEntry;
extern char g_clientdataPad[];
extern SlotEntry g_apadport[];
extern int g_abPadRpc[];
extern void func_0023ADA8(int, void (*)(void), int);
extern void func_00242E48(void);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
int func_00242E90(int unused)
{
    int index;
    int state;
    for (index = 0; index < 4; index++) {
        g_apadport[index].first = 0;
        g_apadport[index].third = 0;
        g_apadport[index].second = 0;
        g_apadport[index + 4].first = 0;
        g_apadport[index + 4].third = 0;
        g_apadport[index + 4].second = 0;
    }
    g_abPadRpc[0] = 0x10;
    g_abPadRpc[4] = 0;
    if (sceSifCallRpc(g_clientdataPad, 1, 0, g_abPadRpc, 0x80, g_abPadRpc, 0x80, 0, 0) < 0)
        return 0;
    state = DIntr();
    func_0023ADA8(0x80000019, func_00242E48, 0);
    if (state == 1)
        EIntr();
    return g_abPadRpc[3];
}
