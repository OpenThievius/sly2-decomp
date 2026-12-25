#include "sly2.h"
#include "alloc.h"
#include "emitter.h"
struct BufferedStream;
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void InitEmitb(void *);
extern "C" void LoadXfmFromBrx(EMITTER *, BufferedStream *);
void LoadEmitmeshFromBrx__FP8EMITMESHP14BufferedStream(EMITMESH *, BufferedStream *);
extern "C" void LoadEmitblipColorsFromBrx(EMITTER *, BufferedStream *);

extern "C" void LoadEmitterFromBrx(EMITTER *pemitter, BufferedStream *pbis)
{
    ALLOCREQ allocreq;
    allocreq.cb = 0x100;
    allocreq.cbAlign = 0x10;
    void *pvEmitb = PvAllocSwImpl__Fi(&allocreq);
    pemitter->pemitb = (EMITB *)pvEmitb;
    InitEmitb(pvEmitb);
    LoadXfmFromBrx(pemitter, pbis);
    EMITB *pemitb = pemitter->pemitb;
    if (pemitb->emitok == 3)
        LoadEmitmeshFromBrx__FP8EMITMESHP14BufferedStream(pemitb->pemitmesh, pbis);
    LoadEmitblipColorsFromBrx(pemitter, pbis);
}
