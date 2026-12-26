#include "sly2.h"
#include "alloc.h"
#include "emitter.h"
struct EMITMESH;
struct BufferedStream;
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void InitSpawnRecord(void *);
extern "C" void LoadXfmFromBrx(EMITTER *, BufferedStream *);
void ReadSpawnMesh(EMITMESH *, BufferedStream *);
extern "C" void LoadEmitblipColors(EMITTER *, BufferedStream *);

extern "C" void LoadExploFromBrx(EMITTER *pemitter, BufferedStream *pbis)
{
    ALLOCREQ allocreq;
    allocreq.cb = 0x100;
    allocreq.cbAlign = 0x10;
    void *pvEmitb = PvAllocSwImpl__Fi(&allocreq);
    pemitter->pemitb = (EMITB *)pvEmitb;
    InitSpawnRecord(pvEmitb);
    LoadXfmFromBrx(pemitter, pbis);
    EMITB *pemitb = pemitter->pemitb;
    if (pemitb->emitok == 3)
        ReadSpawnMesh((EMITMESH *)pemitb->field_0x30, pbis);
    LoadEmitblipColors(pemitter, pbis);
}
