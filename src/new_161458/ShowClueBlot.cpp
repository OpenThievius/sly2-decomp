#include "sw.h"
#include "blot.h"
extern "C" void ShowClueBlot(SW *psw)
{
    BLOT *pblot = (BLOT *)psw->ahudblot[2].plo;
    if (pblot != 0) {
        pblot->Select(-1);
        func_00212A30(pblot);
    }
}
