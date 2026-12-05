#include "recon.h"

extern "C" void HideReconLinks(BINOCRECON *precon) {
    for (int itarget = 0; itarget < precon->ctarget; itarget++) {
        LO *plink = precon->aptarget[itarget]->plink;
        if (plink != 0) {
            plink->Remove();
        }
    }
}
