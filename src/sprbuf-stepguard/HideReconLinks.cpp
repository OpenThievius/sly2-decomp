#include "recon.h"

extern "C" void HideReconLinks(BINOCRECON *pbinocrecon) {
    for (int itarget = 0; itarget < pbinocrecon->ctarget; itarget++) {
        LO *plink = pbinocrecon->aptarget[itarget]->plink;
        if (plink != 0) {
            plink->Remove();
        }
    }
}
