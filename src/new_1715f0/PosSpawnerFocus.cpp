#include "types.h"
#include "cm.h"
#include "sw.h"
extern "C" {
s128 PosLoWorld(LO *plo);
struct PO;
PO *PpoSwFocusBase(SW *psw);
extern CM g_cm;
extern SW g_sw;

s128 PosSpawnerFocus(struct GUARDSPAWNER *pspawner) {
    if (PpoSwFocusBase(&g_sw))
        return PosLoWorld((LO *)PpoSwFocusBase(&g_sw));
    return g_cm.mat.row[3];
}
}
