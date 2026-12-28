// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "emitter.h"
struct BufferedStream;
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void InitSpawnRecord(EMITB *record);
struct XFM;
extern "C" void LoadXfmFromBrx(XFM *pxfm, void *pbis);
extern "C" void ReadSpawnMesh(EMITMESH *, BufferedStream *);
extern "C" void LoadEmitblipColors(EMITTER *, BufferedStream *);

extern "C" void LoadExploFromBrx(EMITTER *pemitter, BufferedStream *pbis)
{
    ALLOCREQ allocreq;
    allocreq.cb = sizeof(EMITB);
    allocreq.cbAlign = 0x10;
    EMITB *pemitbNew = (EMITB *)PvAllocSwImpl__Fi(&allocreq);
    pemitter->pemitb = pemitbNew;
    InitSpawnRecord(pemitbNew);
    LoadXfmFromBrx(pemitter, pbis);
    EMITB *pemitb = pemitter->pemitb;
    if (pemitb->emitok == EMITOK_MESH)
        ReadSpawnMesh(pemitb->pemitmesh, pbis);
    LoadEmitblipColors(pemitter, pbis);
}
