#include "types.h"
#include "cm.h"
#include "sw.h"
extern "C" {
s128 PosLoWorld(LO *plo);
struct PO;
PO *PpoSwFocusBase(SW *psw);
extern CM B_002DDF40;
extern SW B_003DD490;

s128 PosSpawnerFocus(struct GUARDSPAWNER *pspawner) {
    if (PpoSwFocusBase(&B_003DD490))
        return PosLoWorld((LO *)PpoSwFocusBase(&B_003DD490));
    return B_002DDF40.mat.row[3];
}
}
