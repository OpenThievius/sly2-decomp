#include "sly2.h"
#include "alloc.h"
#include "emitter.h"
struct BufferedStream;
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void InitSpawnRecord(EMITB *record);
struct XFM;
extern "C" void LoadXfmFromBrx(XFM *pxfm, void *pbis);
extern "C" void ReadSpawnMesh(EMITMESH *, BufferedStream *);
extern "C" void LoadEmitblipColorsFromBrx(EMITTER *, BufferedStream *);

/* Gives the emitter a new emit block and reads it from the stream. */
extern "C" void LoadEmitterFromBrx(EMITTER *pemitter, BufferedStream *pbis)
{
    ALLOCREQ allocreq;
    allocreq.cb = sizeof(EMITB);
    allocreq.cbAlign = 0x10;
    void *pvEmitb = PvAllocSwImpl__Fi(&allocreq);
    pemitter->pemitb = (EMITB *)pvEmitb;
    InitSpawnRecord((EMITB *)pvEmitb);
    LoadXfmFromBrx(pemitter, pbis);
    EMITB *pemitb = pemitter->pemitb;
    if (pemitb->emitok == EMITOK_MESH)
        ReadSpawnMesh(pemitb->pemitmesh, pbis);
    LoadEmitblipColorsFromBrx(pemitter, pbis);
}
