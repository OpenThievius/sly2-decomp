#include "pausemenu.h"

struct LO;
struct SW;
extern "C" {
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern struct SW B_003DD490;

void func_001AE928(PAUSEMENU *pmenu) {
    pmenu->pblot = (BLOT *)PloFindSwObject_thunk(&B_003DD490, 0x405, 0x370, 0);
    pmenu->depthNext = -1;
    pmenu->state = PAUSESTATE_Hidden;
}
}
