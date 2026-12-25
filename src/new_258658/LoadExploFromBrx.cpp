#include "sly2.h"
#include "alloc.h"
struct EMITMESH;
struct BufferedStream;
struct EMITB { u8 unknown_0x0[0x10]; int emitok; u8 unknown_0x14[0x1C]; EMITMESH *pemitmesh; };
struct EMITTER { u8 unknown_0x0[0xE4]; EMITB *pemitb; };
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void InitEmitb(void *);
extern "C" void LoadXfmFromBrx(EMITTER *, BufferedStream *);
void LoadEmitmeshFromBrx__FP8EMITMESHP14BufferedStream(EMITMESH *, BufferedStream *);
extern "C" void LoadEmitblipColors(EMITTER *, BufferedStream *);

extern "C" void LoadExploFromBrx(EMITTER *pemitter, BufferedStream *pbis)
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
    LoadEmitblipColors(pemitter, pbis);
}
