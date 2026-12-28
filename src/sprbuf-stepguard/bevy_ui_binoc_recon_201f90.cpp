#include "recon.h"
struct SW;
extern SW g_sw;
extern "C" int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
struct VOLUME;
extern "C" int FVolumeContainsPoint(VOLUME *, QW);
extern "C" void bevy_ui_binoc_recon_201f90(BINOCRECON *pbinocrecon)
{
    LO *aplo[16];
    pbinocrecon->fInVolume = 0;
    int cplo = CploFindSwObjectsByClass(&g_sw, 0x505, 0x19, 0, 0x10, aplo);
    for (int iplo = 0; iplo < cplo; iplo++) {
        if (FVolumeContainsPoint((VOLUME *)aplo[iplo], pbinocrecon->posEye) != 0) {
            pbinocrecon->fInVolume = 1;
            break;
        }
    }
}
