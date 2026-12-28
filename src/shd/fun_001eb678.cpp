#include "sly2.h"
#include "alloc.h"
#include "shd.h"
#include "shdframes.h"
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" u64 func_001EA6C8(TEX *ptex, int iframe, int ipalette);

extern "C" void func_001EB678(SHD *pshd, SHDFRAMES *pframes)
{
    ALLOCREQ allocreq;
    pframes->oid = pshd->oid;
    pframes->field_0x6 = pshd->field_0x6;
    pframes->grf = pshd->grf;
    pframes->rgba8 = pshd->rgba8;
    TEX *atex = pshd->atex;
    int cframe = atex->cbmp;
    allocreq.cb = cframe * sizeof(s64);
    allocreq.cbAlign = 0x10;
    pframes->cframe = cframe;
    pframes->aframe = (s64 *)AllocateZeroedFrontMemory(&allocreq);
    for (int iframe = 0; iframe < pframes->cframe; iframe++)
    {
        s64 *pframe = (s64 *)(iframe * sizeof(s64) + (sptr)pframes->aframe);
        *pframe = func_001EA6C8(atex, iframe, 0);
    }
}
