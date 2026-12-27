#include "so.h"
#include "rip.h"

void InitDl(DL *, int);
extern "C" {
void InitSo(SO *);
void func_001A6CA8(SO *, int);
void EnsureSoOxa(SO *);
void SetSoNoXpsAll(SO *, int);
}
extern "C" void Pripg_InitSo(RIPG *pripg)
{
    InitSo(pripg);
    InitDl(&pripg->rips, 0xC);
    func_001A6CA8(pripg, 1);
    unsigned grf = pripg->grfSw;
    if (!(grf & 1)) {
        pripg->pgrfentry->grf = (pripg->pgrfentry->grf & 1) | 0xE;
    } else {
        pripg->grfSw = (grf & 1) | 0xE;
    }
    pripg->grfso &= ~0x800000000UL;
    if (pripg->kind == 1) {
        EnsureSoOxa(pripg);
        SetSoNoXpsAll(pripg, 1);
    }
}
