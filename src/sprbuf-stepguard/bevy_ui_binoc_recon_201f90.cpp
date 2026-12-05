#include "recon.h"
extern char B_003DD490[];
extern "C" int CploFindSwObjectsByClass(void *, unsigned, int, LO *, int, LO **);
extern "C" int func_00227C90(LO *, QW);
extern "C" void bevy_ui_binoc_recon_201f90(BINOCRECON *precon)
{
    LO *aplo[16];
    precon->fInVolume = 0;
    int count = CploFindSwObjectsByClass(B_003DD490, 0x505, 0x19, 0, 0x10, aplo);
    LO **pplo = aplo;
    for (int index = 0; index < count; pplo++, index++) {
        if (func_00227C90(*pplo, precon->posEye) != 0) {
            precon->fInVolume = 1;
            break;
        }
    }
}
