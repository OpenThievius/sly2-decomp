#include "sw.h"
struct LO;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" void func_00210940(SW *psw)
{
    psw->ppool = PloFindSwObject_thunk(psw, 5, 0x620, 0);
}
